#include "Psy.h"

namespace Sima {

static const Payload& EmptyPayload()
{
	static Payload empty;
	return empty;
}

void Payload::Set(const Payload& o)
{
	ids.Clear();
	labels.Clear();
	values.Clear();
	extra.Clear();
	for(int i = 0; i < o.GetCount(); i++) {
		ids.Add(o.ids[i]);
		labels.Add(o.labels[i]);
		values.Add(o.values[i]);
		extra.Add(o.extra[i]);
	}
}

void Payload::Add(int id, const String& label, double value, double e)
{
	ids.Add(id);
	labels.Add(label);
	values.Add(value);
	extra.Add(e);
}

const Payload& Module::In(const String& iface) const
{
	int i = inbox.Find(iface);
	return i < 0 ? EmptyPayload() : inbox[i];
}

void Module::Out(Processor& p, const String& iface, const Payload& pl)
{
	p.Send(id, iface, pl);
}

Module& Processor::Add(const String& id, const String& name, Module::Fn fn)
{
	index.Add(id, modules.GetCount());
	modules.Add(MakeOne<Module>(id, name, fn));
	return *modules.Top();
}

Module* Processor::Find(const String& id)
{
	int i = index.Find(id);
	return i < 0 ? nullptr : modules[index[i]].Get();
}

const Module* Processor::Find(const String& id) const
{
	int i = index.Find(id);
	return i < 0 ? nullptr : modules[index[i]].Get();
}

void Processor::Connect(const String& from, const String& iface, const String& to)
{
	Route& r = routes.Add();
	r.from = from;
	r.iface = iface;
	r.to = to;
}

void Processor::Inject(const String& iface, const Payload& pl)
{
	bool found = false;
	for(const Route& r : routes) {
		if(r.from != "WORLD" || r.iface != iface) continue;
		found = true;
		if(Module* m = Find(r.to)) m->pending.GetAdd(iface) = pl;
	}
	if(!found) {
		String e = "no route from WORLD on " + iface;
		if(IndexOfValue(errors, e) < 0) errors.Add(e);
	}
}

const Payload& Processor::BodyOutput(const String& iface) const
{
	int i = bodyOut.Find(iface);
	return i < 0 ? EmptyPayload() : bodyOut[i];
}

void Processor::Send(const String& from, const String& iface, const Payload& pl)
{
	bool found = false;
	for(const Route& r : routes) {
		if(r.from != from || r.iface != iface) continue;
		found = true;
		if(r.to == "WORLD") {
			bodyOut.GetAdd(iface) = pl;
			continue;
		}
		if(Module* m = Find(r.to)) m->pending.GetAdd(iface) = pl;
	}
	if(!found) {
		String e = "no route " + from + " " + iface;
		if(IndexOfValue(errors, e) < 0) errors.Add(e);
	}
}

void Processor::Cycle()
{
	bodyOut.Clear();
	ctx.pleasure = 0;
	for(int i = 0; i < modules.GetCount(); i++) {
		Module& m = *modules[i];
		m.activations++;
		m.fn(m, *this, ctx);
	}
	for(int i = 0; i < modules.GetCount(); i++) {
		Module& m = *modules[i];
		Swap(m.inbox, m.pending);
		m.pending.Clear();
	}
	ctx.dt1.EndCycle();
	ctx.dt3.EndCycle();
	ctx.dt1.Redistribute();
	ctx.dt3.Redistribute();
	ctx.cycle++;
}

}

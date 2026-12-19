#ifndef _Sima_Psy_Psy_h_
#define _Sima_Psy_Psy_h_

#include <Core/Core.h>
#include <Sima/Data/Data.h>
#include <Sima/Memory/Memory.h>
#include <Sima/Props/Props.h>

// Sima::Psy — psychic apparatus: module base, interfaces, registry, processor.
// Spec: docs/reference/04-module-catalogue.md (table, edges), 05 (stores),
// 06 (theory). Module names are the documented F-numbers; interface names are
// the documented I<a>.<b>. Behaviour the docs leave open is written in the
// module comments as "design" and in docs/reference/12-v38-design.md.
//
// Timing: a message sent in cycle t is readable in cycle t+1 (double-buffered
// inboxes). Every module activates exactly once per cycle, in registration order.

namespace Sima {

using namespace Upp;

// Rows carried on one interface during one cycle. The four vectors always have
// the same length; a row is one data structure, goal, plan step or value.
// ids: long-term store ids (-1 if none); labels: names or plan strings;
// values: the main quantity (QoA, distance, score); extra: a second quantity.
struct Payload : Moveable<Payload> {
	Vector<int> ids;
	Vector<String> labels;
	Vector<double> values;
	Vector<double> extra;

	Payload() {}
	Payload(const Payload& o) { Set(o); }
	Payload& operator=(const Payload& o) { Set(o); return *this; }
	void Set(const Payload& o);

	int GetCount() const { return values.GetCount(); }
	bool IsEmpty() const { return values.IsEmpty(); }
	void Add(int id, const String& label, double value, double extra = 0);
	void Clear() { ids.Clear(); labels.Clear(); values.Clear(); extra.Clear(); }
};

// Position of x in v, or -1. (Vector has no Find in this U++ version.)
template <class T>
int IndexOfValue(const Vector<T>& v, const T& x)
{
	for(int i = 0; i < v.GetCount(); i++)
		if(v[i] == x) return i;
	return -1;
}

// A repressed content in DT2 (docs 05 section 3.1: a temporary container, not an
// energy store). origin is the writing module (F06 drives, F19 perception).
struct Repressed : Moveable<Repressed> {
	int id = -1;
	double qoa = 0;
	String origin;
};

// State shared by the modules of one agent.
struct PsyContext {
	LongTermMemory ltm;
	ShortTermMemory stm;
	EnvironmentalImage env;
	CyclicStore dt1{"DT1"};            // libido buffer
	CyclicStore dt3{"DT3"};            // psychic intensity (neutralized energy)
	Vector<Repressed> dt2;             // repressed content
	PersonalityParameters par;

	BasicEmotion emotion;              // set by F20 each cycle
	double pleasure = 0;               // pleasure generated in the current cycle
	VectorMap<int, double> prevQoa;    // F04: drive tension of the previous cycle

	Vector<String> commands;           // ActionCommands for the body (F32)
	String completedCommand;           // body: the command that finished this step (empty if none)
	Vector<String> plan;               // F30: steps of the plan in progress
	String planLabel;                  // F30: label of that plan
	int cycle = 0;
	// Consumed object types and the cycle until which they are not perceived or planned
	// (set when the body reports an EAT; covers the in-flight messages of the pipeline).
	VectorMap<String, int> consumedUntil;
	bool IsConsumed(const String& text) const
	{
		for(int i = 0; i < consumedUntil.GetCount(); i++)
			if(cycle < consumedUntil[i] && text.Find(consumedUntil.GetKey(i)) >= 0) return true;
		return false;
	}

	double Param(const char* module, const char* name, double def) const
		{ return par.GetDouble(module, name, def); }
};

class Processor;

// One psychic module. Its activation function reads m.In() (inputs of the previous
// cycle) and must call m.Out() for every declared output, even with an empty payload.
class Module {
public:
	typedef Function<void(Module&, Processor&, PsyContext&)> Fn;

	Module(const String& id, const String& name, Fn fn) : id(id), name(name), fn(fn) {}

	const String& GetId() const { return id; }
	const String& GetName() const { return name; }
	int GetActivations() const { return activations; }

	// Input on one interface, read in the current cycle. Empty if nothing arrived.
	const Payload& In(const String& iface) const;
	bool Has(const String& iface) const { return inbox.Find(iface) >= 0; }

	// Sends to every module connected to (this, iface). Declared in the registry.
	void Out(Processor& p, const String& iface, const Payload& pl);

private:
	friend class Processor;
	String id, name;
	Fn fn;
	int activations = 0;
	VectorMap<String, Payload> inbox;      // readable this cycle
	VectorMap<String, Payload> pending;    // written this cycle, readable next cycle
};

class Processor {
public:
	struct Route : Moveable<Route> {
		String from, iface, to;            // to = module id, or "WORLD" for the body
	};

	// Registers a module. Activation order is registration order.
	Module& Add(const String& id, const String& name, Module::Fn fn);
	Module* Find(const String& id);
	const Module* Find(const String& id) const;
	int GetModuleCount() const { return modules.GetCount(); }
	Module& At(int i) { return *modules[i]; }

	// Declares that module from sends iface to module to ("WORLD" for the body).
	void Connect(const String& from, const String& iface, const String& to);
	const Vector<Route>& GetRoutes() const { return routes; }

	// Body -> module (sensor interfaces I0.x). Delivered to the next cycle.
	void Inject(const String& iface, const Payload& pl);
	// Module -> body (I0.6). Contents of the last cycle.
	const Payload& BodyOutput(const String& iface) const;

	// Routes a message. Used by Module::Out. Messages with no route are logged.
	void Send(const String& from, const String& iface, const Payload& pl);

	// One cycle: activate all modules in order, then make pending inputs readable.
	void Cycle();

	const Vector<String>& GetErrors() const { return errors; }
	PsyContext ctx;

private:
	Vector<One<Module>> modules;
	VectorMap<String, int> index;          // module id -> position in modules
	Vector<Route> routes;
	VectorMap<String, Payload> bodyOut;
	Vector<String> errors;
};

// Registers the 42 v38 modules and their interface edges (docs 04 section 1 and
// diagrams/overview-functional-model-v38.puml). Returns the number of modules.
int BuildV38(Processor& p);

// Default personality parameter values (design). Keys follow docs 07 section 5.2.
String DefaultDecisionUnitParameters();

}

#endif

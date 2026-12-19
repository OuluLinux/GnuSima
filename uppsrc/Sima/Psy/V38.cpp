#include "Psy.h"

// The v38 module set (docs 04 section 1, 42 modules) with its interface edges
// (diagrams/overview-functional-model-v38.puml). Each module is a lambda over the
// shared PsyContext. Behaviour follows the documented function; anything the docs
// leave open is a "design" choice stated in the comment above the module and
// repeated in docs/reference/12-v38-design.md.

namespace Sima {

namespace {

const double NeutralizationCost = 0.01;   // DT3 use per processed row (design)

// Drive mesh of a component, partial drive and organ in the long-term store.
// Creates it with QoA 0 when absent. A drive source has one DM per component
// (docs 05 section 1.1).
int FindOrCreateDM(LongTermMemory& ltm, DComponent comp, Organ organ, PartialDrive partial)
{
	DataStructureStore& st = ltm.Store();
	for(int id : st.Ids()) {
		const DataStructure* d = st.Find(id);
		if(d->type == DataType::DriveMesh && d->component == comp && d->organ == organ && d->partial == partial)
			return id;
	}
	DataStructure ds;
	ds.type = DataType::DriveMesh;
	ds.component = comp;
	ds.organ = organ;
	ds.partial = partial;
	ds.qoa = 0;
	return st.Add(pick(ds));
}

int FindOrCreateTPM(LongTermMemory& ltm, const String& name)
{
	Vector<int> ids = ltm.FindByContent(DataType::ThingPresentationMesh, name);
	if(!ids.IsEmpty()) return ids[0];
	DataStructure ds;
	ds.type = DataType::ThingPresentationMesh;
	ds.content = name;
	return ltm.Store().Add(pick(ds));
}

const DataStructure* Get(const LongTermMemory& ltm, int id)
{
	return id < 0 ? nullptr : ltm.Store().Find(id);
}

// Objects that satisfy a drive: thing-presentation meshes with a SATISFIES
// association to the drive mesh (design; the seed links SCHNITZEL to the stomach drive).
Vector<int> DriveObjects(const LongTermMemory& ltm, int dm)
{
	Vector<int> r;
	for(int id : ltm.Store().Ids()) {
		const DataStructure* d = ltm.Store().Find(id);
		if(d->type != DataType::ThingPresentationMesh) continue;
		for(const Association& a : d->associations)
			if(a.target == dm && a.type == "SATISFIES") {
				r.Add(id);
				break;
			}
	}
	return r;
}

bool IsSexual(const LongTermMemory& ltm, int dm)
{
	const DataStructure* d = Get(ltm, dm);
	return d && d->organ == Organ::Libido;
}

String ComponentOf(const LongTermMemory& ltm, int dm)
{
	const DataStructure* d = Get(ltm, dm);
	return d ? String(DComponentName(d->component)) : String();
}

String NameOf(const LongTermMemory& ltm, int id)
{
	const DataStructure* d = Get(ltm, id);
	return d ? d->content : String();
}

double Clamp01(double v) { return v < 0 ? 0 : (v > 1 ? 1 : v); }

// Plan steps are "VERB NAME" strings joined by ';' (design: ActionCommands as text).
void SplitStep(const String& step, String& verb, String& arg)
{
	int sp = step.Find(' ');
	verb = sp < 0 ? step : step.Left(sp);
	arg = sp < 0 ? String() : step.Mid(sp + 1);
}

bool InEnv(const PsyContext& c, const LongTermMemory& ltm, const String& name)
{
	for(int id : c.env.Get())
		if(NameOf(ltm, id) == name) return true;
	return false;
}

// Input rows as an index list sorted by value, highest first.
Vector<int> ByValueDesc(const Payload& in)
{
	Vector<int> idx;
	for(int i = 0; i < in.GetCount(); i++) idx.Add(i);
	Sort(idx, [&](int a, int b) { return in.values[a] > in.values[b]; });
	return idx;
}

// Passes every row from one interface to another unchanged.
void Pass(Module& m, Processor& p, const char* in, const char* out)
{
	m.Out(p, out, m.In(in));
}

// Records one DT3 use per row (design: no energy gating, consumption only).
void UseDT3(PsyContext& c, const char* module, int rows)
{
	c.dt3.Use(module, NeutralizationCost * rows);
}

}

// ---------------------------------------------------------------------------
// Payload-independent helpers used by the registry below
// ---------------------------------------------------------------------------

int BuildV38(Processor& P)
{
	// Registration order is the activation order (body sensors first, actuators last).

	// Self-preservation and sexual drive sensing (Body / Sensors)
	P.Add("F01", "Sensors metabolism", [](Module& m, Processor& p, PsyContext&) {
		Pass(m, p, "I0.3", "I1.2");
	});
	P.Add("F10", "Sensors environment", [](Module& m, Processor& p, PsyContext&) {
		Pass(m, p, "I0.4", "I1.3");
	});
	P.Add("F12", "Sensors body", [](Module& m, Processor& p, PsyContext&) {
		Pass(m, p, "I0.5", "I1.4");
	});
	P.Add("F39", "Seeking system (Libido source)", [](Module& m, Processor& p, PsyContext& c) {
		// Design: the body produces a constant libido stream scaled by IMPACT_FACTOR
		// (docs 07 section 5.2, DP1). Erogenous-zone input (I0.2) multiplies it.
		double erogenous = 0;
		for(double v : m.In("I0.2").values) erogenous += v;
		double libido = c.Param("F39", "IMPACT_FACTOR", 0.05) * (1 + erogenous);
		Payload out;
		out.Add(-1, "LIBIDO", libido);
		m.Out(p, "I1.1", out);
	});
	P.Add("F40", "Neurosymbolization of libido", [](Module& m, Processor& p, PsyContext&) {
		Pass(m, p, "I1.1", "I2.1");
	});
	P.Add("F02", "Neurosymbolization of needs", [](Module& m, Processor& p, PsyContext&) {
		Pass(m, p, "I1.2", "I2.2");
	});
	P.Add("F11", "Neurosymbolization environment", [](Module& m, Processor& p, PsyContext&) {
		Pass(m, p, "I1.3", "I2.3");
	});
	P.Add("F13", "Neurosymbolization body", [](Module& m, Processor& p, PsyContext&) {
		Pass(m, p, "I1.4", "I2.4");
	});
	P.Add("F41", "Libidostasis", [](Module& m, Processor& p, PsyContext&) {
		Pass(m, p, "I2.1", "I3.1");
	});

	// Drive track
	P.Add("F43", "Separation into partial sexual drives", [](Module& m, Processor& p, PsyContext& c) {
		// Design: the libido is split over oral, anal, genital and phallic drive meshes
		// with the F64 split factors (docs 07 section 5.2; v38 uses DP06 without names).
		// Half of the libido is deposited for libido discharge (F45) and half for
		// neutralization (F56) (docs 05 section 3.1, DT1 libido buffer).
		const Payload& in = m.In("I3.1");
		double libido = 0;
		for(double v : in.values) libido += v;
		Payload out;
		if(libido > 0) {
			struct Part { PartialDrive p; const char* key; };
			static const Part parts[] = {
				{ PartialDrive::Oral, "ORAL" }, { PartialDrive::Anal, "ANAL" },
				{ PartialDrive::Genital, "GENITAL" }, { PartialDrive::Phallic, "PHALLIC" } };
			for(const Part& part : parts) {
				int dm = FindOrCreateDM(c.ltm, DComponent::Libidinous, Organ::Libido, part.p);
				double share = c.par.GetDouble("F64", String("SPLITFACTOR_") + part.key, 0.25);
				DataStructure* d = c.ltm.Store().Find(dm);
				d->qoa = Clamp01(d->qoa + libido * share);
				out.Add(dm, DComponentName(DComponent::Libidinous), d->qoa);
			}
			c.dt1.Deposit("F45", libido * 0.5);
			c.dt1.Deposit("F56", libido * 0.5);
		}
		m.Out(p, "I3.3", out);
	});
	P.Add("F03", "Generation of self-preservation drives", [](Module& m, Processor& p, PsyContext& c) {
		// Design: homeostatic input (hunger, I2.2) fills the stomach drive tank each
		// cycle: inflow = HOMEOSTASIS_STOMACH * hunger, split between the aggressive and
		// libidinous meshes by SPLITFACTOR_STOMACH (docs 07 DP7/F48; > 0.5 = aggressive).
		double hunger = 0;
		const Payload& in = m.In("I2.2");
		for(int i = 0; i < in.GetCount(); i++)
			if(in.labels[i] == "STOMACH") hunger += in.values[i];
		double inflow = c.Param("F03", "HOMEOSTASIS_STOMACH", 0.2) * hunger;
		double share = c.Param("F48", "SPLITFACTOR_STOMACH", 0.5);
		int aggr = FindOrCreateDM(c.ltm, DComponent::Aggressive, Organ::Stomach, PartialDrive::Undefined);
		int lib = FindOrCreateDM(c.ltm, DComponent::Libidinous, Organ::Stomach, PartialDrive::Undefined);
		DataStructure* a = c.ltm.Store().Find(aggr);
		DataStructure* l = c.ltm.Store().Find(lib);
		a->qoa = Clamp01(a->qoa + inflow * share);
		l->qoa = Clamp01(l->qoa + inflow * (1 - share));
		Payload out;
		out.Add(aggr, DComponentName(DComponent::Aggressive), a->qoa);
		out.Add(lib, DComponentName(DComponent::Libidinous), l->qoa);
		m.Out(p, "I3.2", out);
	});
	P.Add("F04", "Fusion of self-preservation drives", [](Module& m, Processor& p, PsyContext& c) {
		// A fall in drive tension against the previous cycle is pleasure (docs 06 §4).
		const Payload& in = m.In("I3.2");
		for(int i = 0; i < in.GetCount(); i++) {
			int dm = in.ids[i];
			double now = in.values[i];
			double before = c.prevQoa.Get(dm, now);
			if(before > now) c.pleasure += before - now;
			c.prevQoa.GetAdd(dm) = now;
		}
		Pass(m, p, "I3.2", "I3.4");
	});
	P.Add("F48", "Accumulation of affects for drives", [](Module& m, Processor& p, PsyContext& c) {
		// Merges the sexual and self-preservation drive candidates, highest QoA first.
		Payload merged;
		for(const char* k : { "I3.3", "I3.4" }) {
			const Payload& in = m.In(k);
			for(int i = 0; i < in.GetCount(); i++) merged.Add(in.ids[i], in.labels[i], 0);
		}
		Payload out;
		for(int i = 0; i < merged.GetCount(); i++) {
			const DataStructure* d = Get(c.ltm, merged.ids[i]);
			if(d && d->qoa > 0) out.Add(merged.ids[i], merged.labels[i], d->qoa);
		}
		Payload sorted;
		for(int i : ByValueDesc(out)) sorted.Add(out.ids[i], out.labels[i], out.values[i]);
		m.Out(p, "I4.1", sorted);
	});
	P.Add("F62", "Drive objects and actions", [](Module& m, Processor& p, PsyContext& c) {
		// Row: id = object thing presentation, value = drive mesh id (design: the
		// object list is carried in the same payload as the drive it satisfies).
		const Payload& in = m.In("I4.1");
		Payload out;
		for(int dm : in.ids)
			for(int obj : DriveObjects(c.ltm, dm))
				out.Add(obj, NameOf(c.ltm, obj), dm);
		m.Out(p, "I5.20", out);
	});
	P.Add("F57", "Memory traces for drives", [](Module& m, Processor& p, PsyContext& c) {
		// One row per drive representative: id = drive mesh, value = its QoA,
		// extra = share of its objects currently perceived (docs 04: remembered aims).
		const Payload& objs = m.In("I5.20");
		const Payload& seen = m.In("I5.6");
		Vector<int> dms;
		for(int dm : objs.values) {
			int id = (int)dm;
			if(IndexOfValue(dms, id) < 0) dms.Add(id);
		}
		Payload out;
		for(int dm : dms) {
			int total = 0, perceived = 0;
			for(int i = 0; i < objs.GetCount(); i++) {
				if((int)objs.values[i] != dm) continue;
				total++;
				if(IndexOfValue(seen.ids, objs.ids[i]) >= 0) perceived++;
			}
			const DataStructure* d = Get(c.ltm, dm);
			out.Add(dm, ComponentOf(c.ltm, dm), d ? d->qoa : 0, total ? double(perceived) / total : 0);
		}
		m.Out(p, "I5.1", out);
	});
	P.Add("F49", "Primal repression for drives", [](Module& m, Processor& p, PsyContext&) {
		// Primal repression marks are not exercised by UC1 (docs 04 lists DP07 only).
		Pass(m, p, "I5.1", "I5.2");
	});
	P.Add("F54", "Emersion of blocked drive content", [](Module& m, Processor& p, PsyContext& c) {
		// Repressed drive content (DT2, origin F06) returns to its drive mesh when the
		// drive is present again: the detached QoA is added back (docs 04 F54/F06).
		const Payload& in = m.In("I5.2");
		Payload out;
		for(int i = 0; i < in.GetCount(); i++) {
			int dm = in.ids[i];
			for(int j = 0; j < c.dt2.GetCount(); j++) {
				if(c.dt2[j].origin == "F06" && c.dt2[j].id == dm) {
					DataStructure* d = c.ltm.Store().Find(dm);
					if(d) d->qoa = Clamp01(d->qoa + c.dt2[j].qoa);
					c.dt2.Remove(j);
					break;
				}
			}
			const DataStructure* d = Get(c.ltm, dm);
			out.Add(dm, in.labels[i], d ? d->qoa : in.values[i]);
		}
		m.Out(p, "I5.3", out);
	});
	P.Add("F56", "Desexualization/Neutralization", [](Module& m, Processor& p, PsyContext& c) {
		// Docs 05 section 5. Steps: (1) reduce each drive QoA by its rate (sexual or
		// self-preservation) and free that intensity; (2) divide the free intensity
		// over the DT3 consumers by priority = strength x demand, where demand is the
		// mean use of the last five cycles (design: the exact formula is [U]);
		// (3) generate pleasure from the intensity the consumers used last (design).
		const Payload& in = m.In("I5.3");
		double freeIntensity = 0;
		Payload out;
		for(int i = 0; i < in.GetCount(); i++) {
			int dm = in.ids[i];
			DataStructure* d = c.ltm.Store().Find(dm);
			if(!d) continue;
			double rate = IsSexual(c.ltm, dm)
				? c.Param("F56", "ENERGY_REDUCTION_RATE_SEXUAL", 0.3)
				: c.Param("F56", "ENERGY_REDUCTION_RATE_SELF_PRESERV", 0.3);
			double reduction = d->qoa * rate;
			d->qoa -= reduction;
			freeIntensity += reduction;
			out.Add(dm, DComponentName(d->component), d->qoa);
		}
		static const char* consumers[] = { "F07", "F08", "F20", "F21", "F23", "F26", "F29",
			"F30", "F51", "F52", "F53", "F55", "F61" };
		Vector<double> prio;
		double sum = 0;
		for(const char* name : consumers) {
			double strength = String(name) == "F07" ? c.Param("F07", "PSYCHIC_ENERGY_PRIORITY", 1.0) : 1.0;
			double w = strength * c.dt3.Demand(name, 1.0);
			prio.Add(w);
			sum += w;
		}
		if(sum > 0 && freeIntensity > 0)
			for(int i = 0; i < prio.GetCount(); i++)
				c.dt3.Deposit(consumers[i], freeIntensity * prio[i] / sum);
		double used = 0;
		for(const char* name : consumers) used += c.dt3.Demand(name, 0.0);
		double gen = c.Param("F56", "LIBIDO_GENERATION_RATE", 0.1) * used;
		c.pleasure += gen;
		c.dt1.Deposit("F45", gen);
		m.Out(p, "I5.4", out);
	});
	P.Add("F55", "Super-Ego proactive", [](Module& m, Processor& p, PsyContext& c) {
		// Design: a rule forbids aggressive drive QoA above RULE_THRESHOLD. Violations
		// go to the reactive Super-Ego (I5.12); the others go to defense (I5.5). A
		// violation is also announced to perception defense as a rule label (I5.14).
		double threshold = c.Param("F55", "RULE_THRESHOLD", 0.7);
		const Payload& in = m.In("I5.4");
		Payload ok, violations, rules;
		for(int i = 0; i < in.GetCount(); i++) {
			int dm = in.ids[i];
			const DataStructure* d = Get(c.ltm, dm);
			double qoa = d ? d->qoa : in.values[i];
			String comp = ComponentOf(c.ltm, dm);
			if(comp == "AGGRESSIVE" && qoa > threshold)
				violations.Add(dm, comp, qoa - threshold);
			else
				ok.Add(dm, comp, qoa);
		}
		if(!violations.IsEmpty()) rules.Add(-1, "AGGRESSION_RULE", violations.GetCount());
		UseDT3(c, "F55", in.GetCount());
		m.Out(p, "I5.5", ok);
		m.Out(p, "I5.12", violations);
		m.Out(p, "I5.14", rules);
	});
	P.Add("F07", "Super-Ego reactive", [](Module& m, Processor& p, PsyContext& c) {
		// Conflict strength = violation (or perception QoA) x SUPER_EGO_STRENGTH.
		// The neutralized energy (DT3) discharges part of it if at least
		// PSYCHIC_ENERGY_THRESHOLD is available; the rest is unpleasure (design).
		double strength = c.Param("F07", "SUPER_EGO_STRENGTH", 0.5);
		double threshold = c.Param("F07", "PSYCHIC_ENERGY_THRESHOLD", 0.05);
		auto resolve = [&](const Payload& in, Payload& out) {
			for(int i = 0; i < in.GetCount(); i++) {
				double need = in.values[i] * strength;
				double got = c.dt3.Available("F07") >= threshold ? c.dt3.Use("F07", need) : 0;
				out.Add(in.ids[i], in.labels[i], need - got);
			}
		};
		Payload drives, perceptions;
		resolve(m.In("I5.12"), drives);
		resolve(m.In("I5.10"), perceptions);
		UseDT3(c, "F07", drives.GetCount() + perceptions.GetCount());
		m.Out(p, "I5.13", drives);
		m.Out(p, "I5.11", perceptions);
	});
	P.Add("F06", "Defense mechanisms for drives", [](Module& m, Processor& p, PsyContext& c) {
		// Unpleasure above REPRESSION_THRESHOLD is repressed: the QoA is detached from
		// the drive mesh and kept in DT2 (origin F06) for F54 (docs 04 F06). The
		// other drives are conversion candidates for F08. Only repression is
		// implemented; the other defenses listed in the docs are [U] (not in UC1).
		double threshold = c.Param("F06", "REPRESSION_THRESHOLD", 0.1);
		Payload toSP, detached;
		const Payload& ok = m.In("I5.5");
		for(int i = 0; i < ok.GetCount(); i++) {
			int dm = ok.ids[i];
			const DataStructure* d = Get(c.ltm, dm);
			toSP.Add(dm, ComponentOf(c.ltm, dm), d ? d->qoa : ok.values[i]);
		}
		const Payload& conflicts = m.In("I5.13");
		for(int i = 0; i < conflicts.GetCount(); i++) {
			int dm = conflicts.ids[i];
			DataStructure* d = c.ltm.Store().Find(dm);
			if(!d) continue;
			if(conflicts.values[i] > threshold) {
				Repressed* r = nullptr;
				for(Repressed& e : c.dt2)
					if(e.origin == "F06" && e.id == dm) r = &e;
				if(!r) {
					r = &c.dt2.Add();
					r->id = dm;
					r->origin = "F06";
				}
				r->qoa = d->qoa;
				detached.Add(dm, DComponentName(d->component), d->qoa);
				d->qoa = 0;
			} else
				toSP.Add(dm, DComponentName(d->component), d->qoa);
		}
		m.Out(p, "I5.18", toSP);
		m.Out(p, "I5.17", detached);
	});
	P.Add("F08", "Conversion to secondary process for drive-wishes", [](Module& m, Processor& p, PsyContext& c) {
		// One goal per drive representative, sorted by QoA (docs 05 section 1.3).
		// I6.5 carries the affects of the same drives to inner perception.
		const Payload& in = m.In("I5.18");
		Payload goals, affects;
		for(int i : ByValueDesc(in)) {
			int dm = in.ids[i];
			const DataStructure* d = Get(c.ltm, dm);
			String goal = "GOAL:" + (d ? String(OrganName(d->organ)) : String("?")) + ":" + in.labels[i];
			goals.Add(dm, goal, in.values[i]);
			affects.Add(dm, in.labels[i], in.values[i]);
		}
		UseDT3(c, "F08", in.GetCount());
		m.Out(p, "I6.3", goals);
		m.Out(p, "I6.5", affects);
	});

	// Perception track
	P.Add("F14", "External perception", [](Module& m, Processor& p, PsyContext& c) {
		// Raw thing presentations: a visible object is matched by content, or a new
		// thing presentation is created (design: matching by exact content only).
		// Value = closeness 1/(1+distance). Body state (I2.4) is perceived the same way.
		Payload out;
		const Payload& ext = m.In("I2.3");
		for(int i = 0; i < ext.GetCount(); i++) {
			if(c.IsConsumed(ext.labels[i])) continue;   // eaten: no new trace of it yet
			out.Add(FindOrCreateTPM(c.ltm, ext.labels[i]), ext.labels[i], 1.0 / (1.0 + ext.values[i]));
		}
		const Payload& body = m.In("I2.4");
		for(int i = 0; i < body.GetCount(); i++)
			out.Add(FindOrCreateTPM(c.ltm, body.labels[i]), body.labels[i], body.values[i]);
		UseDT3(c, "F14", out.GetCount());
		m.Out(p, "I2.6", out);
	});
	P.Add("F46", "Fusion with memory traces", [](Module& m, Processor& p, PsyContext& c) {
		// Perceived objects are fused with memory traces by spread activation from
		// each object (docs 05 section 4). Phantasized plan steps (I5.19) are fused
		// only with a perceived object of the same name. I5.20 is not used (design).
		double threshold = c.Param("F46", "MATCH_THRESHOLD", 0.2);
		const Payload& perceived = m.In("I2.6");
		Payload out;
		for(int i = 0; i < perceived.GetCount(); i++) {
			int seed = perceived.ids[i];
			if(seed < 0) continue;
			out.Add(seed, perceived.labels[i], perceived.values[i]);
			VectorMap<int, double> act = c.ltm.SpreadActivation(seed, 1.0);
			for(int k = 0; k < act.GetCount(); k++) {
				int id = act.GetKey(k);
				const DataStructure* d = Get(c.ltm, id);
				if(id == seed || !d || d->type != DataType::ThingPresentationMesh) continue;
				if(act[k] >= threshold) out.Add(id, d->content, act[k]);
			}
		}
		const Payload& plans = m.In("I5.19");
		for(int i = 0; i < plans.GetCount(); i++) {
			String verb, arg;
			SplitStep(plans.labels[i], verb, arg);
			for(int j = 0; j < perceived.GetCount(); j++)
				if(perceived.labels[j] == arg)
					out.Add(perceived.ids[j], plans.labels[i], 1.0, 1.0);
		}
		UseDT3(c, "F46", out.GetCount());
		m.Out(p, "I5.6", out);
	});
	P.Add("F47", "Conversion to primary process", [](Module& m, Processor& p, PsyContext&) {
		// Removes the order of the planned steps: each distinct step becomes an
		// unordered thing presentation (docs 04 F47; docs 05 section 1.3).
		const Payload& in = m.In("I6.9");
		Payload out;
		for(int i = 0; i < in.GetCount(); i++) {
			Vector<String> steps = Split(in.labels[i], ';');
			for(const String& s : steps) {
				bool dup = false;
				for(int k = 0; k < out.GetCount(); k++)
					if(out.labels[k] == s) dup = true;
				if(!dup) out.Add(-1, s, in.values[i]);
			}
		}
		m.Out(p, "I5.19", out);
	});
	P.Add("F37", "Primal repression for perception", [](Module& m, Processor& p, PsyContext&) {
		// Primal repression is not exercised by UC1 (see F49). Pass-through.
		Pass(m, p, "I5.6", "I5.7");
	});
	P.Add("F35", "Emersion of blocked content", [](Module& m, Processor& p, PsyContext& c) {
		// Repressed perception (DT2, origin F19) returns when its object is perceived.
		const Payload& in = m.In("I5.7");
		Payload out;
		for(int i = 0; i < in.GetCount(); i++) {
			double qoa = in.values[i];
			for(int j = 0; j < c.dt2.GetCount(); j++) {
				if(c.dt2[j].origin == "F19" && c.dt2[j].id == in.ids[i]) {
					qoa += c.dt2[j].qoa;
					c.dt2.Remove(j);
					break;
				}
			}
			out.Add(in.ids[i], in.labels[i], qoa);
		}
		m.Out(p, "I5.8", out);
	});
	P.Add("F45", "Libido discharge", [](Module& m, Processor& p, PsyContext& c) {
		// A perceived object of a drive discharges part of that drive: at most
		// PERCEPTION_REDUCE_FACTOR x QoA, limited by the libido buffer (DT1). The
		// discharged amount is pleasure (docs 05 section 6). Design.
		double factor = c.Param("F45", "PERCEPTION_REDUCE_FACTOR", 0.05);
		const Payload& in = m.In("I5.8");
		for(int i = 0; i < in.GetCount(); i++) {
			for(int dm : c.ltm.Store().Ids()) {
				const DataStructure* d = c.ltm.Store().Find(dm);
				if(d->type != DataType::DriveMesh || d->qoa <= 0) continue;
				if(IndexOfValue(DriveObjects(c.ltm, dm), in.ids[i]) < 0) continue;
				double taken = c.dt1.Use("F45", min(c.dt1.Available("F45"), factor * d->qoa));
				DataStructure* w = c.ltm.Store().Find(dm);
				w->qoa = Clamp01(w->qoa - taken);
				c.pleasure += taken;
			}
		}
		Pass(m, p, "I5.8", "I5.9");
	});
	P.Add("F18", "Composition of affects for perception", [](Module& m, Processor& p, PsyContext&) {
		// Merges equivalent rows: the same thing presentation is summed, capped at 1.
		const Payload& in = m.In("I5.9");
		Payload out;
		for(int i = 0; i < in.GetCount(); i++) {
			int k = -1;
			for(int j = 0; j < out.GetCount(); j++)
				if(out.ids[j] == in.ids[i]) k = j;
			if(k < 0) out.Add(in.ids[i], in.labels[i], Clamp01(in.values[i]));
			else out.values[k] = Clamp01(out.values[k] + in.values[i]);
		}
		m.Out(p, "I5.10", out);
	});
	P.Add("F19", "Defense mechanisms for perception", [](Module& m, Processor& p, PsyContext& c) {
		// Perception with residual unpleasure above REPRESSION_THRESHOLD is repressed
		// into DT2 (origin F19); it re-emerges at F35. Rule labels from F55 (I5.14) are
		// not applied to perception (design: no perception-rule catalogue in the docs).
		double threshold = c.Param("F19", "REPRESSION_THRESHOLD", 0.1);
		const Payload& in = m.In("I5.11");
		Payload kept, detached;
		for(int i = 0; i < in.GetCount(); i++) {
			if(in.values[i] > threshold) {
				Repressed& r = c.dt2.Add();
				r.id = in.ids[i];
				r.qoa = in.values[i];
				r.origin = "F19";
				DataStructure* t = c.ltm.Store().Find(in.ids[i]);
				if(t) t->qoa = 0;
				detached.Add(in.ids[i], in.labels[i], in.values[i]);
			} else
				kept.Add(in.ids[i], in.labels[i], in.values[i]);
		}
		m.Out(p, "I5.15", kept);
		m.Out(p, "I5.16", detached);
	});
	P.Add("F21", "Conversion to secondary process for perception", [](Module& m, Processor& p, PsyContext& c) {
		// First secondary-process function: increments the short-term memory time by
		// one per cycle (docs 05 section 3.2). Word presentation = the NAME association.
		c.stm.Tick();
		const Payload& in = m.In("I5.15");
		Payload localize, affects;
		for(int i = 0; i < in.GetCount(); i++) {
			String name = NameOf(c.ltm, in.ids[i]);
			String word = name;
			if(const DataStructure* d = Get(c.ltm, in.ids[i]))
				for(const Association& a : d->associations)
					if(a.type == "NAME" && a.targetType == DataType::WordPresentation)
						if(const DataStructure* w = Get(c.ltm, a.target)) word = w->content;
			localize.Add(in.ids[i], name, in.values[i]);
			affects.Add(-1, word, in.values[i]);
		}
		UseDT3(c, "F21", in.GetCount());
		m.Out(p, "I6.1", localize);
		m.Out(p, "I6.4", affects);
	});
	P.Add("F20", "Inner perception (affects)", [](Module& m, Processor& p, PsyContext& c) {
		// Assembles the feeling: aggregated QoA of all inputs plus the current
		// pleasure. Feeling = PLEASURE if pleasure >= aggregate, else UNPLEASURE
		// (design; the docs list emotions and feelings without a rule).
		double agg = 0, lib = 0, aggr = 0;
		for(const char* k : { "I5.16", "I5.17", "I6.4", "I6.5" }) {
			const Payload& in = m.In(k);
			for(int i = 0; i < in.GetCount(); i++) {
				agg += in.values[i];
				if(in.labels[i] == "LIBIDINOUS") lib += in.values[i];
				if(in.labels[i] == "AGGRESSIVE") aggr += in.values[i];
			}
		}
		agg = Clamp01(agg);
		c.emotion.aggregateQoa = agg;
		c.emotion.pleasure = c.pleasure;
		c.emotion.libidinousQoa = lib;
		c.emotion.aggressiveQoa = aggr;
		String feeling = c.pleasure >= agg ? "PLEASURE" : "UNPLEASURE";
		UseDT3(c, "F20", 1);
		Payload out;
		out.Add(-1, feeling, agg, c.pleasure);
		m.Out(p, "I6.2", out);
	});
	P.Add("F61", "Localization", [](Module& m, Processor& p, PsyContext& c) {
		// Design: the environmental image is the set of objects perceived now. UC1
		// does not model the 360-degree memory of the paper (learning is not used).
		const Payload& in = m.In("I6.1");
		Vector<int> ids;
		Payload out;
		for(int i = 0; i < in.GetCount(); i++) {
			ids.Add(in.ids[i]);
			out.Add(in.ids[i], in.labels[i], in.values[i]);
		}
		c.env.Set(ids);
		UseDT3(c, "F61", in.GetCount());
		m.Out(p, "I6.12", out);
	});
	P.Add("F23", "External perception (focused)", [](Module& m, Processor& p, PsyContext& c) {
		// Focus of attention: goals sorted by QoA. A goal whose object is perceived
		// now is boosted by 1.5; the FOCUS_COUNT best are passed (design).
		double count = c.Param("F23", "FOCUS_COUNT", 3);
		const Payload& goals = m.In("I6.3");
		Payload scored;
		for(int i = 0; i < goals.GetCount(); i++) {
			double boost = 1.0;
			for(int obj : DriveObjects(c.ltm, goals.ids[i]))
				if(IndexOfValue(c.env.Get(), obj) >= 0) boost = 1.5;
			scored.Add(goals.ids[i], goals.labels[i], goals.values[i] * boost);
		}
		Payload out;
		for(int i : ByValueDesc(scored)) {
			if(out.GetCount() >= count) break;
			out.Add(scored.ids[i], scored.labels[i], scored.values[i]);
		}
		UseDT3(c, "F23", goals.GetCount());
		m.Out(p, "I6.6", out);
	});
	P.Add("F51", "Reality check wish fulfilment", [](Module& m, Processor& p, PsyContext& c) {
		// Feasibility of a goal from reality: 1 if an object is perceived now, 0.5 if
		// the object is known but not perceived, 0 if the drive has no object (design).
		const Payload& in = m.In("I6.6");
		Payload out;
		for(int i = 0; i < in.GetCount(); i++) {
			Vector<int> objs = DriveObjects(c.ltm, in.ids[i]);
			double feas = 0;
			for(int obj : objs)
				if(IndexOfValue(c.env.Get(), obj) >= 0) feas = 1;
			if(feas == 0 && !objs.IsEmpty()) feas = 0.5;
			out.Add(in.ids[i], in.labels[i], in.values[i], feas);
		}
		UseDT3(c, "F51", in.GetCount());
		m.Out(p, "I6.7", out);
	});
	P.Add("F26", "Decision making", [](Module& m, Processor& p, PsyContext& c) {
		// Demands are weighted: score = QoA x (0.25 + 0.75 x feasibility) (design).
		// The best NUMBER_OF_GOALS_TO_PASS above AFFECT_THRESHOLD are passed.
		double passCount = c.Param("F26", "NUMBER_OF_GOALS_TO_PASS", 3);
		double threshold = c.Param("F26", "AFFECT_THRESHOLD", 0.05);
		const Payload& in = m.In("I6.7");
		Payload scored;
		for(int i = 0; i < in.GetCount(); i++)
			scored.Add(in.ids[i], in.labels[i], in.values[i] * (0.25 + 0.75 * in.extra[i]));
		Payload out;
		for(int i : ByValueDesc(scored)) {
			if(out.GetCount() >= passCount) break;
			if(scored.values[i] < threshold) break;
			out.Add(scored.ids[i], scored.labels[i], scored.values[i]);
		}
		UseDT3(c, "F26", in.GetCount());
		m.Out(p, "I6.8", out);
	});
	P.Add("F52", "Generation of imaginary actions", [](Module& m, Processor& p, PsyContext& c) {
		// One plan per drive object: "MOVE_TO X;EAT X" when X is perceived, otherwise
		// "SEARCH_FOR X;MOVE_TO X;EAT X" (design; the docs give no plan catalogue).
		// I2.5 (feedback) and I6.11 (refinement) are received; their use is [U].
		const Payload& in = m.In("I6.8");
		Payload out;
		for(int i = 0; i < in.GetCount(); i++) {
			for(int obj : DriveObjects(c.ltm, in.ids[i])) {
				String name = NameOf(c.ltm, obj);
				bool seen = IndexOfValue(c.env.Get(), obj) >= 0;
				String plan = (seen ? String() : "SEARCH_FOR " + name + ";") +
					"MOVE_TO " + name + ";EAT " + name;
				out.Add(in.ids[i], plan, in.values[i]);
			}
		}
		UseDT3(c, "F52", in.GetCount());
		m.Out(p, "I6.9", out);
	});
	P.Add("F53", "Reality check action planning", [](Module& m, Processor& p, PsyContext& c) {
		// Feasibility of a plan = the lowest feasibility of its steps: a perceived
		// object 1, a known object not perceived 0.5, a search step 0.5, else 0 (design).
		const Payload& in = m.In("I6.9");
		Payload out;
		for(int i = 0; i < in.GetCount(); i++) {
			double feas = 1;
			for(const String& step : Split(in.labels[i], ';')) {
				String verb, arg;
				SplitStep(step, verb, arg);
				double f = 0.5;
				if(verb != "SEARCH_FOR") {
					if(InEnv(c, c.ltm, arg)) f = 1;
					else if(c.ltm.FindByContent(DataType::ThingPresentationMesh, arg).IsEmpty()) f = 0;
				}
				feas = min(feas, f);
			}
			out.Add(-1, in.labels[i], in.values[i], feas);
		}
		UseDT3(c, "F53", in.GetCount());
		m.Out(p, "I6.10", out);
	});
	P.Add("F29", "Evaluation of imaginary actions", [](Module& m, Processor& p, PsyContext& c) {
		// score = value x feasibility / (1 + 0.1 x steps) (design). Hysteresis: the
		// plan in progress is kept while it scores at least 90 % of the best. The mood
		// input (I6.2) is not weighted in this version (see docs 12).
		const Payload& plans = m.In("I6.9");
		const Payload& feas = m.In("I6.10");
		Payload out;
		double best = 0, current = 0;
		int bestIdx = -1;
		for(int i = 0; i < plans.GetCount(); i++) {
			double f = 0;
			for(int k = 0; k < feas.GetCount(); k++)
				if(feas.labels[k] == plans.labels[i]) f = feas.extra[k];
			double steps = Split(plans.labels[i], ';').GetCount();
			double score = plans.values[i] * f / (1 + 0.1 * steps);
			if(plans.labels[i] == c.planLabel) current = score;
			if(score > best) {
				best = score;
				bestIdx = i;
			}
		}
		if(bestIdx >= 0) {
			String chosen = plans.labels[bestIdx];
			double chosenScore = best;
			if(!c.planLabel.IsEmpty() && current >= 0.9 * best && current > 0) {
				chosen = c.planLabel;
				chosenScore = current;
			}
			out.Add(-1, chosen, chosenScore);
		}
		UseDT3(c, "F29", plans.GetCount());
		m.Out(p, "I6.11", out);
	});
	P.Add("F30", "Motility control", [](Module& m, Processor& p, PsyContext& c) {
		// Decomposes the chosen plan into steps and hands the head step to F31. The
		// step is popped when the body reports it complete (c.completedCommand).
		// The head step is popped only when the body reports that same command done.
		// Commands reach the body about three cycles late, so a stale completion of an
		// earlier step must not advance the plan.
		if(!c.completedCommand.IsEmpty() && !c.plan.IsEmpty() && c.completedCommand == c.plan[0])
			c.plan.Remove(0);
		c.completedCommand.Clear();
		const Payload& in = m.In("I6.11");
		String incoming = in.GetCount() > 0 ? in.labels[0] : String();
		if(c.IsConsumed(incoming)) incoming.Clear();   // plan built before the meal
		if(incoming.IsEmpty()) {
			c.plan.Clear();
			c.planLabel.Clear();
		} else if(incoming != c.planLabel || c.plan.IsEmpty()) {
			c.planLabel = incoming;
			c.plan = Split(incoming, ';');
		}
		Payload out;
		if(!c.plan.IsEmpty()) out.Add(-1, c.plan[0], c.plan.GetCount());
		UseDT3(c, "F30", 1);
		m.Out(p, "I2.5", out);
	});
	P.Add("F31", "Neuro-desymbolization action commands", [](Module& m, Processor& p, PsyContext&) {
		// Empty/dummy function in the docs; passes the command through.
		Pass(m, p, "I2.5", "I1.5");
	});
	P.Add("F32", "Actuators", [](Module& m, Processor& p, PsyContext& c) {
		// Driver for outputs: the commands of this cycle are handed to the body (I0.6).
		const Payload& in = m.In("I1.5");
		c.commands.Clear();
		for(const String& s : in.labels) c.commands.Add(s);
		m.Out(p, "I0.6", in);
	});

	// Interface edges: from, interface, to ("WORLD" = body). Same as the overview figure.
	struct Edge { const char* from; const char* iface; const char* to; };
	static const Edge edges[] = {
		{ "WORLD", "I0.1", "F39" }, { "WORLD", "I0.2", "F39" }, { "WORLD", "I0.3", "F01" },
		{ "WORLD", "I0.4", "F10" }, { "WORLD", "I0.5", "F12" },
		{ "F39", "I1.1", "F40" }, { "F40", "I2.1", "F41" }, { "F41", "I3.1", "F43" }, { "F43", "I3.3", "F48" },
		{ "F01", "I1.2", "F02" }, { "F02", "I2.2", "F03" }, { "F03", "I3.2", "F04" }, { "F04", "I3.4", "F48" },
		{ "F10", "I1.3", "F11" }, { "F11", "I2.3", "F14" }, { "F12", "I1.4", "F13" }, { "F13", "I2.4", "F14" },
		{ "F14", "I2.6", "F46" },
		{ "F48", "I4.1", "F62" }, { "F62", "I5.20", "F57" }, { "F62", "I5.20", "F46" }, { "F46", "I5.6", "F57" },
		{ "F46", "I5.6", "F37" }, { "F57", "I5.1", "F49" }, { "F49", "I5.2", "F54" }, { "F54", "I5.3", "F56" },
		{ "F56", "I5.4", "F55" },
		{ "F37", "I5.7", "F35" }, { "F35", "I5.8", "F45" }, { "F45", "I5.9", "F18" }, { "F18", "I5.10", "F07" },
		{ "F47", "I5.19", "F46" },
		{ "F55", "I5.5", "F06" }, { "F55", "I5.12", "F07" }, { "F55", "I5.14", "F19" }, { "F07", "I5.13", "F06" },
		{ "F07", "I5.11", "F19" }, { "F06", "I5.18", "F08" }, { "F06", "I5.17", "F20" }, { "F19", "I5.16", "F20" },
		{ "F19", "I5.15", "F21" },
		{ "F21", "I6.4", "F20" }, { "F08", "I6.5", "F20" }, { "F21", "I6.1", "F61" }, { "F08", "I6.3", "F23" },
		{ "F61", "I6.12", "F23" }, { "F20", "I6.2", "F26" }, { "F20", "I6.2", "F29" }, { "F23", "I6.6", "F51" },
		{ "F51", "I6.7", "F26" }, { "F26", "I6.8", "F52" }, { "F52", "I6.9", "F29" }, { "F52", "I6.9", "F53" },
		{ "F52", "I6.9", "F47" }, { "F53", "I6.10", "F29" }, { "F29", "I6.11", "F30" }, { "F29", "I6.11", "F52" },
		{ "F30", "I2.5", "F31" }, { "F30", "I2.5", "F52" }, { "F31", "I1.5", "F32" }, { "F32", "I0.6", "WORLD" },
	};
	for(const Edge& e : edges) P.Connect(e.from, e.iface, e.to);

	return P.GetModuleCount();
}

String DefaultDecisionUnitParameters()
{
	// Design defaults for the keys read by the modules above (docs 07 section 5.2).
	return
		"F03.HOMEOSTASIS_STOMACH.value=0.2\n"
		"F06.REPRESSION_THRESHOLD.value=0.1\n"
		"F07.SUPER_EGO_STRENGTH.value=0.5\n"
		"F07.PSYCHIC_ENERGY_THRESHOLD.value=0.05\n"
		"F07.PSYCHIC_ENERGY_PRIORITY.value=1.0\n"
		"F19.REPRESSION_THRESHOLD.value=0.1\n"
		"F23.FOCUS_COUNT.value=3\n"
		"F26.NUMBER_OF_GOALS_TO_PASS.value=3\n"
		"F26.AFFECT_THRESHOLD.value=0.05\n"
		"F39.IMPACT_FACTOR.value=0.05\n"
		"F45.PERCEPTION_REDUCE_FACTOR.value=0.05\n"
		"F46.MATCH_THRESHOLD.value=0.2\n"
		"F48.SPLITFACTOR_STOMACH.value=0.5\n"
		"F55.RULE_THRESHOLD.value=0.7\n"
		"F56.ENERGY_REDUCTION_RATE_SEXUAL.value=0.3\n"
		"F56.ENERGY_REDUCTION_RATE_SELF_PRESERV.value=0.3\n"
		"F56.LIBIDO_GENERATION_RATE.value=0.1\n"
		"F64.SPLITFACTOR_ORAL.value=0.25\n"
		"F64.SPLITFACTOR_ANAL.value=0.25\n"
		"F64.SPLITFACTOR_GENITAL.value=0.25\n"
		"F64.SPLITFACTOR_PHALLIC.value=0.25\n";
}

}

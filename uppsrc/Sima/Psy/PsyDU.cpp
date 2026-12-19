#include "PsyDU.h"

namespace Sima {

namespace {

const VisualObject* FindNearest(const Vector<VisualObject>& list, const String& type)
{
	const VisualObject* best = nullptr;
	for(const VisualObject& o : list)
		if(o.type == type && (!best || o.distance < best->distance)) best = &o;
	return best;
}

double StomachDrive(const PsyContext& c)
{
	double sum = 0;
	for(int id : c.ltm.Store().Ids()) {
		const DataStructure* d = c.ltm.Store().Find(id);
		if(d->type == DataType::DriveMesh && d->organ == Organ::Stomach) sum += d->qoa;
	}
	return sum;
}

}

PsyDecisionUnit::PsyDecisionUnit()
	: rng(7)
{
}

bool PsyDecisionUnit::Setup(const String& memoryFile, const String& parameterFile, String& error)
{
	BuildV38(du);
	if(!du.ctx.ltm.LoadFile(memoryFile)) {
		error = "cannot load memory: " + memoryFile;
		return false;
	}
	Properties props;
	if(parameterFile.IsEmpty()) {
		props.Load(DefaultDecisionUnitParameters());
	} else if(!props.LoadFile(parameterFile)) {
		error = "cannot load personality parameters: " + parameterFile;
		return false;
	}
	du.ctx.par = PersonalityParameters::FromProperties(props);
	ready = true;
	return true;
}

bool PsyDecisionUnit::Completed(const String& head, const SensorData& sd) const
{
	int sp = head.Find(' ');
	String verb = sp < 0 ? head : head.Left(sp);
	String arg = sp < 0 ? String() : head.Mid(sp + 1);
	if(verb == "MOVE_TO") {
		for(const VisualObject& e : sd.eatable)
			if(e.type == arg) return true;           // arrived
		return !FindNearest(sd.vision, arg);         // lost sight of it
	}
	if(verb == "SEARCH_FOR") return FindNearest(sd.vision, arg) != nullptr;
	if(verb == "EAT") {
		for(const Feedback& f : sd.feedback)
			if(f.success && f.action == "EAT") return true;
		return false;
	}
	return true;                                     // unknown verb: skip it
}

void PsyDecisionUnit::Process(const SensorData& sd, Vector<ActionCommand>& out)
{
	if(!ready) return;

	// Completion of the previous head command, decided before the cycle.
	du.ctx.completedCommand.Clear();
	bool flagged = !lastHead.IsEmpty() && Completed(lastHead, sd);
	if(flagged)
		du.ctx.completedCommand = lastHead;

	// Sensors into the apparatus (I0.x are written to the next cycle, docs 05 section 4).
	Payload hunger;
	hunger.Add(-1, "STOMACH", sd.hunger);
	du.Inject("I0.3", hunger);
	Payload state;
	state.Add(-1, "STOMACH", sd.stomach);
	du.Inject("I0.5", state);
	Payload vision;
	for(const VisualObject& v : sd.vision) vision.Add(-1, v.type, v.distance);
	du.Inject("I0.4", vision);

	du.Cycle();

	String line = "step=" + AsString(sd.step) + " hunger=" + FormatDoubleFix(sd.hunger, 4)
		+ " drive=" + FormatDoubleFix(StomachDrive(du.ctx), 4)
		+ " eatable=" + AsString(sd.eatable.GetCount()) + " vision=" + AsString(sd.vision.GetCount())
		+ " plan=" + Join(du.ctx.plan, ";");
	if(du.ctx.commands.IsEmpty()) {
		lastHead.Clear();
		trace.Add(line + " cmd=-");
		return;
	}

	String head = du.ctx.commands[0];
	lastHead = head;
	int sp = head.Find(' ');
	String verb = sp < 0 ? head : head.Left(sp);
	String arg = sp < 0 ? String() : head.Mid(sp + 1);
	String what = "idle";

	if(verb == "MOVE_TO") {
		const VisualObject* seen = FindNearest(sd.vision, arg);
		if(seen) {
			ActionCommand t;
			t.type = ActionType::Turn;
			t.value = seen->bearing;
			out.Add(pick(t));
			ActionCommand m;
			m.type = ActionType::Move;
			m.value = min(2.0, seen->distance);
			out.Add(pick(m));
			what = "approach";
		} else {
			what = "lost";
		}
	} else if(verb == "SEARCH_FOR") {
		if(FindNearest(sd.vision, arg)) {
			what = "found";
		} else {
			ActionCommand t;
			t.type = ActionType::Turn;
			t.value = rng.Uniform(-0.3, 0.3);
			out.Add(pick(t));
			ActionCommand m;
			m.type = ActionType::Move;
			m.value = 1.5;
			out.Add(pick(m));
			what = "search";
		}
	} else if(verb == "EAT") {
		const VisualObject* target = nullptr;
		for(const VisualObject& e : sd.eatable)
			if(!target && e.type == arg) target = &e;
		if(target) {
			ActionCommand c;
			c.type = ActionType::Eat;
			c.target = target->id;
			out.Add(pick(c));
			what = "eat";
		} else {
			what = "not-in-reach";
		}
	}
	trace.Add(line + " cmd=" + head + " action=" + what);
}

}

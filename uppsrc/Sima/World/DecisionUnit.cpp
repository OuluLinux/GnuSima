#include "DecisionUnit.h"

namespace Sima {

namespace {

ActionCommand Cmd(ActionType t, double value = 0, int target = -1)
{
	ActionCommand c;
	c.type = t;
	c.value = value;
	c.target = target;
	return c;
}

}

void DumbDecisionUnit::Process(const SensorData&, Vector<ActionCommand>& out)
{
	// Turn a little at random, then walk.
	out.Add(Cmd(ActionType::Turn, rng.Uniform(-0.3, 0.3)));
	out.Add(Cmd(ActionType::Move, 1.0));
	trace.Add("dumb step");
}

bool ReactiveDecisionUnit::IsFood(const String& type) const
{
	for(const String& f : food)
		if(f == type) return true;
	return false;
}

void ReactiveDecisionUnit::Process(const SensorData& sd, Vector<ActionCommand>& out)
{
	for(const VisualObject& o : sd.eatable) {
		if(IsFood(o.type)) {
			out.Add(Cmd(ActionType::Eat, 0, o.id));
			trace.Add("eat " + o.type);
			return;
		}
	}
	for(const VisualObject& o : sd.vision) {
		if(IsFood(o.type)) {
			out.Add(Cmd(ActionType::Turn, o.bearing));
			out.Add(Cmd(ActionType::Move, 2.0));
			trace.Add("approach " + o.type);
			return;
		}
	}
	out.Add(Cmd(ActionType::Turn, rng.Uniform(-0.5, 0.5)));
	out.Add(Cmd(ActionType::Move, 1.5));
	trace.Add("wander");
}

void RemoteDecisionUnit::Process(const SensorData&, Vector<ActionCommand>& out)
{
	if(queue.IsEmpty()) return;
	out.Add(queue[0]);
	queue.Remove(0);
}

}

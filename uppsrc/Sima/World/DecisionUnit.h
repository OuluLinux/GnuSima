#ifndef _Sima_World_DecisionUnit_h_
#define _Sima_World_DecisionUnit_h_

#include <Core/Core.h>
#include <Sima/World/World.h>

// Sima::World decision-unit interface (docs 02 and 07 section 4: the "temporal firewall").
// The sense phase copies what the body perceives into a SensorData. The decision unit
// sees only that copy and answers with ActionCommands; the execute phase carries them out.
// Spec: docs/reference/07-simulator-platform.md section 4, 02-architecture.md. The
// interface names SensorData and ActionCommands are from the docs; the fields are design.

namespace Sima {

using namespace Upp;

// One perceived object. bearing is relative to the agent's heading, in (-pi, pi].
struct VisualObject : Moveable<VisualObject> {
	int id = -1;
	String type;
	double distance = 0;
	double bearing = 0;
};

// Result of an action the body attempted in the previous step.
struct Feedback : Moveable<Feedback> {
	String action;     // EAT, BITE, MOVE, TURN, SLEEP
	String target;     // type of the target object, empty if none
	bool success = false;
};

// What the body reports in the sense phase. Internal values are in 0..1.
struct SensorData {
	int step = 0;
	Vector<VisualObject> vision;     // inside the vision sector
	Vector<VisualObject> eatable;    // within reach of EAT
	Vector<int> bump;               // ids in contact with the body
	Vector<Feedback> feedback;      // results of the previous step
	double energy = 0;
	double stomach = 0;             // fill level, 0..1 (STOMACHSYSTEM, docs 07 section 3.4)
	double hunger = 0;              // 1 - stomach
	double health = 0;
	double stamina = 0;
};

enum class ActionType : int { Turn, Move, Eat, Bite, Sleep };

// One action. Turn: value = relative angle. Move: value = distance forward.
// Eat, Bite: target = object id from SensorData (eatable list or vision list).
struct ActionCommand : Moveable<ActionCommand> {
	ActionType type = ActionType::Move;
	double value = 0;
	int target = -1;
};

class BaseDecisionUnit {
public:
	virtual ~BaseDecisionUnit() {}
	// Type key of the scenario file: PA, REMOTE, DUMB, REACTIVE (docs 07 section 2.4).
	virtual String GetTypeKey() const = 0;
	// Called once per step in the process phase. Appends to out.
	virtual void Process(const SensorData& sd, Vector<ActionCommand>& out) = 0;
	// Human-readable trace of the last steps, for logs and tests.
	const Vector<String>& GetTrace() const { return trace; }

protected:
	Vector<String> trace;
};

// Random walk with a seeded generator (docs 07 section 1 lists "dumb" behaviour only as a
// concept; the walk is design).
class DumbDecisionUnit : public BaseDecisionUnit {
public:
	explicit DumbDecisionUnit(uint64 seed = 1) : rng(seed) {}
	String GetTypeKey() const override { return "DUMB"; }
	void Process(const SensorData& sd, Vector<ActionCommand>& out) override;
private:
	SimRandom rng;
};

// Reactive: eat what is in reach, approach food in sight, otherwise wander (design).
class ReactiveDecisionUnit : public BaseDecisionUnit {
public:
	ReactiveDecisionUnit(const Vector<String>& foodTypes, uint64 seed = 1) : rng(seed)
	{
		for(const String& f : foodTypes) food.Add(f);
	}
	String GetTypeKey() const override { return "REACTIVE"; }
	void Process(const SensorData& sd, Vector<ActionCommand>& out) override;
private:
	bool IsFood(const String& type) const;
	Vector<String> food;
	SimRandom rng;
};

// Remote control: commands are queued from outside and carried out one per step.
class RemoteDecisionUnit : public BaseDecisionUnit {
public:
	String GetTypeKey() const override { return "REMOTE"; }
	void Push(const ActionCommand& c) { queue.Add(c); }
	int GetQueued() const { return queue.GetCount(); }
	void Process(const SensorData& sd, Vector<ActionCommand>& out) override;
private:
	Vector<ActionCommand> queue;
};

}

#endif

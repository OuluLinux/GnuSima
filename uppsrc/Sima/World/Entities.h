#ifndef _Sima_World_Entities_h_
#define _Sima_World_Entities_h_

#include <Core/Core.h>
#include <Sima/Props/Props.h>
#include <Sima/World/World.h>
#include <Sima/World/DecisionUnit.h>

// Sima::World entities: the animate agent with its body (docs 07 sections 2 and 3),
// food (Consumable, Plant) and stationary objects (Stone). Spec: docs/reference/07.
// Values marked design have no value in the docs; see docs/reference/15-world-design.md.

namespace Sima {

using namespace Upp;

// Body parameters (docs 07 section 3.4 names where given). Loaded from a properties
// file; keys are SUBSYSTEM.NAME (design: the docs give the names without a file syntax).
struct BodyParams {
	double startStomach = 3.5;        // units 0..7, STARTLEVEL_STOMACH [E]
	double digestSpeed = 0.014;       // units per step, DIGEST_SPEED [E]
	double energyFactor = 0.0005;     // energy per step, ENERGY_CONSUMPTION_FACTOR [E]
	double energyPerUnit = 0.25;      // energy from digested units (design)
	double visionRange = 60;          // design
	double halfVisionAngle = 1.0;     // radians, design (vision sector)
	double eatRange = 2;              // distance beyond the radii, design (eatable area)
	double maxSpeed = 3;              // design
	double maxTurn = 0.3;             // radians per step, design
	double biteDamage = 0.2;          // health per bite, design
	bool immortal = false;            // scenario override immortal=TRUE [E]

	void Load(const Properties& p);
};

// Food: a Consumable gives its nutrition once and disappears; a regrowing source
// (Plant, docs 07 section 1 "energy sources that regrow") keeps the entity.
class Consumable : public WorldEntity {
public:
	Consumable(const String& type, double nutrition, bool regrows = false, double maxNutrition = 0, double growth = 0);
	void Update(World&) override;
	// Returns the nutrition units taken. Removes the entity unless it regrows.
	double Consume();
	double GetNutrition() const { return nutrition; }
private:
	double nutrition, maxNutrition, growth;
	bool regrows;
};

// Stationary obstacle or landmark (STONE, docs 07 section 2.1).
class Stone : public WorldEntity {
public:
	Stone();
};

// The animate agent: a body and a decision unit (docs 07 section 2.2, clsAnimate).
// Phases: Update = digestion, consumption and health; Sense = SensorData copy;
// Process = decision unit; Execute = actions, with feedback to the next sense phase.
class Animate : public WorldEntity {
public:
	explicit Animate(const BodyParams& params);

	void SetDecisionUnit(One<BaseDecisionUnit> unit) { du = pick(unit); }
	BaseDecisionUnit* GetDecisionUnit() { return du.Get(); }
	BodyParams& Params() { return params; }
	const BodyParams& GetParams() const { return params; }

	void Update(World& w) override;
	void Sense(World& w) override;
	void Process(World& w) override;
	void Execute(World& w) override;

	const SensorData& GetSensors() const { return sd; }
	double GetStomachUnits() const { return stomach; }
	double GetStomachFill() const { return stomach / 7.0; }
	double GetEnergy() const { return energy; }
	double GetHealth() const { return health; }
	double GetStamina() const { return stamina; }
	int GetEatenCount() const { return eaten; }
	double GetNutritionEaten() const { return nutritionEaten; }

private:
	void DoAction(World& w, const ActionCommand& c, Vector<Feedback>& fb);
	WorldEntity* InReach(World& w, int id, double range);

	BodyParams params;
	One<BaseDecisionUnit> du;
	SensorData sd;
	Vector<Feedback> lastFeedback;
	Vector<ActionCommand> pending;
	double stomach, energy = 1, health = 1, stamina = 1;
	int eaten = 0;
	double nutritionEaten = 0;
};

// Builds one simple entity by type key: CAKE, SCHNITZEL, CAN (Consumable), PLANT
// (regrowing), STONE. Returns an empty pointer for other types (ARSIN and REMOTEBOT
// are built by the scenario factory, which needs a decision unit).
One<WorldEntity> MakeSimpleEntity(const String& type);

}

#endif

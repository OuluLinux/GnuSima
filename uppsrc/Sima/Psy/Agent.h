#ifndef _Sima_Psy_Agent_h_
#define _Sima_Psy_Agent_h_

#include <Sima/Psy/Psy.h>
#include <Sima/World/World.h>

// Sima::Psy agent: an ARSIN entity whose decision unit is the v38 apparatus.
// Phases (docs 07 section 4): Update = digestion; Sense = vision and body sensors
// injected into I0.4, I0.3, I0.5; Process = one cycle of the apparatus; Execute =
// the head command (F32 -> body) is carried out in the world.
//
// The body is minimal (design, for the UC1 acceptance run): a stomach fill level,
// vision within visualRange, and the commands MOVE_TO, SEARCH_FOR and EAT. The full
// body (docs 07 section 3, bodies and internal systems) is the world-phase task
// bodies-sensors.

namespace Sima {

class ArsinAgent : public WorldEntity {
public:
	ArsinAgent();

	void Update(World& w) override;
	void Sense(World& w) override;
	void Process(World& w) override;
	void Execute(World& w) override;

	Processor du;

	double GetStomachFill() const { return stomachFill; }
	double GetHunger() const { return 1 - stomachFill; }
	double StomachDrive() const;      // QoA sum of the stomach drive meshes
	double GetMealGain() const { return mealGain; }     // fill gained by the last meal
	int GetEaten() const { return eaten; }
	const Vector<String>& GetTrace() const { return trace; }

	double stomachFill = 0.5;          // 0..1, the start level (docs 07 STARTLEVEL_STOMACH, design)
	double digestPerStep = 0.002;      // fill lost per step (design)
	double nutritionPerMeal = 0.4;     // fill gained by one EAT (design)
	double visualRange = 60;           // vision radius (design)
	double contactRadius = 6;          // distance for EAT and MOVE_TO completion (design)
	double speed = 1.5;                // distance per step (design)

private:
	WorldEntity* Nearest(World& w, const String& type, bool onlyVisible);
	void MoveToward(World& w, const Vec2& target);

	int eaten = 0;
	double mealGain = 0;
	double heading = 0;
	Vector<String> trace;
};

// UC1 "Adam seeks Schnitzel" (docs 06 paper example, docs 05 section 6): one ARSIN
// at (40, 40) with the seed memory and default parameters, one SCHNITZEL at (150, 150).
// agent receives the ARSIN. Returns false and sets error if the seed cannot be loaded.
bool BuildUc1(World& w, ArsinAgent*& agent, const String& seedFile, String& error);

}

#endif

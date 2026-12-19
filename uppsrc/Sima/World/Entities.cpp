#include "Entities.h"

#include <cmath>

namespace Sima {

namespace {

const double StomachCapacity = 7.0;   // ingredients, docs 07 section 3.4 (STARTLEVEL_STOMACH 0..7)
const double StaminaRegain = 0.005;    // per step (design)
const double MoveStaminaCost = 0.01;   // per unit distance (design)
const double MoveEnergyCost = 0.002;   // per unit distance (design)
const double TurnEnergyCost = 0.0005;  // per radian (design)
const double BiteEnergyCost = 0.05;    // per bite (design)
const double SleepEnergyGain = 0.01;   // per step asleep (design)
const double StarvationDamage = 0.01;  // health per step with no energy (design)
const double HealthRegain = 0.002;     // health per step with energy (design)

}

void BodyParams::Load(const Properties& p)
{
	startStomach = p.GetDouble("STOMACHSYSTEM.STARTLEVEL_STOMACH", startStomach);
	digestSpeed = p.GetDouble("STOMACHSYSTEM.DIGEST_SPEED", digestSpeed);
	energyFactor = p.GetDouble("INTERNAL_SYSTEM.ENERGY_CONSUMPTION_FACTOR", energyFactor);
	visionRange = p.GetDouble("VISION.RANGE", visionRange);
	halfVisionAngle = p.GetDouble("VISION.HALF_ANGLE", halfVisionAngle);
	eatRange = p.GetDouble("EAT.RANGE", eatRange);
	maxSpeed = p.GetDouble("ACTUATORS.MAX_SPEED", maxSpeed);
	maxTurn = p.GetDouble("ACTUATORS.MAX_TURN", maxTurn);
	biteDamage = p.GetDouble("ACTUATORS.BITE_DAMAGE", biteDamage);
}

Consumable::Consumable(const String& type, double nutrition, bool regrows, double maxNutrition, double growth)
	: nutrition(nutrition), maxNutrition(maxNutrition), growth(growth), regrows(regrows)
{
	this->type = type;
}

void Consumable::Update(World&)
{
	if(regrows) nutrition = std::min(maxNutrition, nutrition + growth);
}

double Consumable::Consume()
{
	double taken = nutrition;
	nutrition = 0;
	if(!regrows) alive = false;
	return taken;
}

Stone::Stone()
{
	type = "STONE";
	radius = 6;
	weight = 100;
	stationary = true;
}

Animate::Animate(const BodyParams& p)
	: params(p), stomach(p.startStomach)
{
	type = "ARSIN";
	radius = 5;
	weight = 1;
}

void Animate::Update(World&)
{
	// Digestion turns stomach units into energy.
	double units = std::min(stomach, params.digestSpeed);
	stomach -= units;
	energy = std::min(1.0, energy + units * params.energyPerUnit);

	energy = std::max(0.0, energy - params.energyFactor);
	if(energy <= 0) health = std::max(0.0, health - StarvationDamage);
	else health = std::min(1.0, health + HealthRegain);
	stamina = std::min(1.0, stamina + StaminaRegain);

	if(!params.immortal && health <= 0) alive = false;
}

WorldEntity* Animate::InReach(World& w, int id, double range)
{
	WorldEntity* t = w.Find(id);
	if(!t || !t->alive || t == this) return nullptr;
	Vec2 d = w.Delta(position, t->position);
	double dist = std::sqrt(d.x * d.x + d.y * d.y);
	return dist - t->radius - radius <= range ? t : nullptr;
}

void Animate::Sense(World& w)
{
	SensorData fresh;
	sd = pick(fresh);
	sd.step = w.GetStep();
	sd.feedback = pick(lastFeedback);
	lastFeedback.Clear();
	for(int i = 0; i < w.GetCount(); i++) {
		WorldEntity& e = w.At(i);
		if(&e == this || !e.alive) continue;
		Vec2 d = w.Delta(position, e.position);
		double dist = std::sqrt(d.x * d.x + d.y * d.y);
		double bearing = NormalizeAngle(std::atan2(d.y, d.x) - angle);
		if(bearing > Pi2 / 2) bearing -= Pi2;
		// Each list gets its own object: pick() would move the first copy away.
		auto make = [&]() {
			VisualObject o;
			o.id = e.id;
			o.type = e.type;
			o.distance = dist;
			o.bearing = bearing;
			return o;
		};
		if(dist <= params.visionRange && std::fabs(bearing) <= params.halfVisionAngle)
			sd.vision.Add(pick(make()));
		if(dist - e.radius - radius <= params.eatRange)
			sd.eatable.Add(pick(make()));
	}
	for(int id : contacts) sd.bump.Add(id);
	sd.energy = energy;
	sd.stomach = GetStomachFill();
	sd.hunger = 1 - sd.stomach;
	sd.health = health;
	sd.stamina = stamina;
}

void Animate::Process(World&)
{
	pending.Clear();
	if(du) du->Process(sd, pending);
}

void Animate::Execute(World& w)
{
	Vector<Feedback> fb;
	for(const ActionCommand& c : pending) DoAction(w, c, fb);
	pending.Clear();
	lastFeedback = pick(fb);
}

void Animate::DoAction(World& w, const ActionCommand& c, Vector<Feedback>& fb)
{
	Feedback f;
	switch(c.type) {
	case ActionType::Turn: {
		double a = std::max(-params.maxTurn, std::min(params.maxTurn, c.value));
		angle = NormalizeAngle(angle + a);
		energy = std::max(0.0, energy - TurnEnergyCost * std::fabs(a));
		f.action = "TURN";
		f.success = true;
		break;
	}
	case ActionType::Move: {
		double dist = std::max(0.0, std::min(params.maxSpeed, c.value));
		f.action = "MOVE";
		if(energy <= 0 || dist <= 0) break;
		position = w.Confine(position + Vec2(std::cos(angle), std::sin(angle)) * dist);
		energy = std::max(0.0, energy - MoveEnergyCost * dist);
		stamina = std::max(0.0, stamina - MoveStaminaCost * dist);
		f.success = true;
		break;
	}
	case ActionType::Eat: {
		f.action = "EAT";
		WorldEntity* t = InReach(w, c.target, params.eatRange);
		if(!t) break;
		f.target = t->type;
		Consumable* food = dynamic_cast<Consumable*>(t);
		if(!food) break;
		double units = food->Consume();
		if(units <= 0) break;
		stomach = std::min(StomachCapacity, stomach + units);
		nutritionEaten += units;
		eaten++;
		f.success = true;
		break;
	}
	case ActionType::Bite: {
		f.action = "BITE";
		WorldEntity* t = InReach(w, c.target, params.eatRange);
		if(!t) break;
		f.target = t->type;
		Animate* other = dynamic_cast<Animate*>(t);
		if(!other) break;
		other->health = std::max(0.0, other->health - params.biteDamage);
		energy = std::max(0.0, energy - BiteEnergyCost);
		f.success = true;
		break;
	}
	case ActionType::Sleep:
		energy = std::min(1.0, energy + SleepEnergyGain);
		stamina = std::min(1.0, stamina + 5 * StaminaRegain);
		f.action = "SLEEP";
		f.success = true;
		break;
	}
	fb.Add(pick(f));
}

One<WorldEntity> MakeSimpleEntity(const String& type)
{
	if(type == "CAKE") return One<WorldEntity>(new Consumable("CAKE", 2.0));
	if(type == "SCHNITZEL") return One<WorldEntity>(new Consumable("SCHNITZEL", 2.8));
	if(type == "CAN") return One<WorldEntity>(new Consumable("CAN", 1.5));
	if(type == "PLANT") return One<WorldEntity>(new Consumable("PLANT", 1.0, true, 3.0, 0.02));
	if(type == "STONE") return One<WorldEntity>(new Stone);
	return One<WorldEntity>();
}

}

#include "Agent.h"

namespace Sima {

ArsinAgent::ArsinAgent()
{
	type = "ARSIN";
	radius = 5;
	weight = 1;
}

void ArsinAgent::Update(World&)
{
	stomachFill = max(0.0, stomachFill - digestPerStep);
}

void ArsinAgent::Sense(World& w)
{
	// Body sensors (docs 04: F01 hunger on I0.3, F12 body state on I0.5) and vision (I0.4).
	Payload hunger;
	hunger.Add(-1, "STOMACH", GetHunger());
	du.Inject("I0.3", hunger);

	Payload state;
	state.Add(-1, "STOMACH", stomachFill);
	du.Inject("I0.5", state);

	Payload vision;
	for(int i = 0; i < w.GetCount(); i++) {
		WorldEntity& e = w.At(i);
		if(&e == this || !e.alive) continue;
		Vec2 d = w.Delta(position, e.position);
		double dist = sqrt(d.x * d.x + d.y * d.y);
		if(dist <= visualRange) vision.Add(-1, e.type, dist);
	}
	du.Inject("I0.4", vision);
}

void ArsinAgent::Process(World&)
{
	du.Cycle();
}

WorldEntity* ArsinAgent::Nearest(World& w, const String& type, bool onlyVisible)
{
	WorldEntity* best = nullptr;
	double bestDist = 0;
	for(int i = 0; i < w.GetCount(); i++) {
		WorldEntity& e = w.At(i);
		if(&e == this || !e.alive || e.type != type) continue;
		Vec2 d = w.Delta(position, e.position);
		double dist = sqrt(d.x * d.x + d.y * d.y);
		if(onlyVisible && dist > visualRange) continue;
		if(!best || dist < bestDist) {
			best = &e;
			bestDist = dist;
		}
	}
	return best;
}

double ArsinAgent::StomachDrive() const
{
	// Sum of the stomach drive meshes (both components), the drive tension of UC1.
	double sum = 0;
	for(int id : du.ctx.ltm.Store().Ids()) {
		const DataStructure* d = du.ctx.ltm.Store().Find(id);
		if(d->type == DataType::DriveMesh && d->organ == Organ::Stomach) sum += d->qoa;
	}
	return sum;
}

void ArsinAgent::MoveToward(World& w, const Vec2& target)
{
	Vec2 d = w.Delta(position, target);
	heading = atan2(d.y, d.x);
	double dist = sqrt(d.x * d.x + d.y * d.y);
	double step = min(speed, dist);
	position = w.Confine(position + Vec2(cos(heading), sin(heading)) * step);
}

void ArsinAgent::Execute(World& w)
{
	du.ctx.completedCommand.Clear();
	String line = "step=" + AsString(w.GetStep()) + " hunger=" + FormatDoubleFix(GetHunger(), 4)
		+ " drive=" + FormatDoubleFix(StomachDrive(), 4);
	if(du.ctx.commands.IsEmpty()) {
		trace.Add(line + " cmd=-");
		return;
	}
	String cmd = du.ctx.commands[0];
	int sp = cmd.Find(' ');
	String verb = sp < 0 ? cmd : cmd.Left(sp);
	String arg = sp < 0 ? String() : cmd.Mid(sp + 1);
	bool done = false;

	if(verb == "MOVE_TO") {
		WorldEntity* t = Nearest(w, arg, false);
		if(!t) done = true;                               // target gone: nothing to reach
		else {
			MoveToward(w, t->position);
			Vec2 d = w.Delta(position, t->position);
			done = sqrt(d.x * d.x + d.y * d.y) <= contactRadius;
		}
	} else if(verb == "SEARCH_FOR") {
		if(Nearest(w, arg, true)) done = true;            // seen: search is over
		else {
			// Wander: turn now and then (seeded), then walk on.
			if(w.Rng().Uniform() < 0.05) heading = w.Rng().Uniform(0, Pi2);
			position = w.Confine(position + Vec2(cos(heading), sin(heading)) * speed);
		}
	} else if(verb == "EAT") {
		WorldEntity* t = Nearest(w, arg, false);
		if(!t) done = true;
		else {
			Vec2 d = w.Delta(position, t->position);
			if(sqrt(d.x * d.x + d.y * d.y) <= contactRadius + t->radius) {
				t->alive = false;
				double before = stomachFill;
				stomachFill = min(1.0, stomachFill + nutritionPerMeal);
				mealGain = stomachFill - before;
				eaten++;
				done = true;
			}
		}
	} else
		done = true;                                      // unknown command: skip it

	if(done) du.ctx.completedCommand = cmd;
	trace.Add(line + " cmd=" + cmd + " done=" + AsString((int)done) + " eaten=" + AsString(eaten));
}

bool BuildUc1(World& w, ArsinAgent*& agent, const String& seedFile, String& error)
{
	One<WorldEntity> a = MakeOne<ArsinAgent>();
	agent = dynamic_cast<ArsinAgent*>(a.Get());
	BuildV38(agent->du);
	if(!agent->du.ctx.ltm.LoadFile(seedFile)) {
		error = "cannot load memory seed: " + seedFile;
		return false;
	}
	Properties props;
	props.Load(DefaultDecisionUnitParameters());
	agent->du.ctx.par = PersonalityParameters::FromProperties(props);
	agent->position = Vec2(40, 40);
	w.Add(pick(a));

	One<WorldEntity> s = MakeOne<WorldEntity>();
	s->type = "SCHNITZEL";
	s->position = Vec2(150, 150);
	s->radius = 4;
	s->weight = 0.2;
	w.Add(pick(s));
	return true;
}

}

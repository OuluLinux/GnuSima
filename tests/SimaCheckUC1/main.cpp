#include <Sima/Psy/Agent.h>

using namespace Sima;

static int failures = 0;

#define TCHECK(cond) do { if(!(cond)) { failures++; Cerr() << "FAIL " << __LINE__ << ": " #cond "\n"; } } while(0)

static const int Steps = 400;

struct Run {
	Vector<String> trace;
	int eaten = 0;
	bool schnitzelPresent = false;          // a living Schnitzel is still in the world
	double mealGain = 0;
	Vector<String> errors;
	bool sawSearch = false, sawEat = false;
};

static bool RunOnce(const String& seed, Run& r)
{
	World w(200, 200, 1);
	ArsinAgent* agent = nullptr;
	String error;
	if(!BuildUc1(w, agent, seed, error)) {
		Cerr() << error << "\n";
		return false;
	}
	for(int i = 0; i < Steps; i++) w.Step();
	for(const String& l : agent->GetTrace()) r.trace.Add(l);
	r.eaten = agent->GetEaten();
	r.mealGain = agent->GetMealGain();
	for(const String& e : agent->du.GetErrors()) r.errors.Add(e);
	for(int i = 0; i < w.GetCount(); i++) {
		WorldEntity& e = w.At(i);
		if(e.type == "SCHNITZEL" && e.alive) r.schnitzelPresent = true;
	}
	for(const String& line : r.trace) {
		if(line.Find("cmd=SEARCH_FOR") >= 0) r.sawSearch = true;
		if(line.Find("cmd=EAT SCHNITZEL") >= 0) r.sawEat = true;
	}
	return true;
}

CONSOLE_APP_MAIN
{
	String seed = CommandLine().GetCount() > 0 ? String(CommandLine()[0]) : String("config/memories/uc1-seed.json");

	Run a, b;
	TCHECK(RunOnce(seed, a));
	TCHECK(RunOnce(seed, b));

	TCHECK(a.errors.IsEmpty());
	TCHECK(a.sawSearch || a.sawEat);        // the agent acted on its drive
	TCHECK(a.sawEat);                       // the agent reached the EAT step
	TCHECK(a.eaten == 1);                   // exactly one Schnitzel eaten
	TCHECK(!a.schnitzelPresent);            // the Schnitzel is gone
	TCHECK(a.mealGain > 0.39 && a.mealGain < 0.41); // one meal adds the nutrition (design: 0.4)
	TCHECK(a.trace.GetCount() == Steps);

	// Determinism: the same seed gives the same trace, line by line.
	TCHECK(a.trace.GetCount() == b.trace.GetCount());
	bool same = a.trace.GetCount() == b.trace.GetCount();
	for(int i = 0; same && i < a.trace.GetCount(); i++) same = a.trace[i] == b.trace[i];
	TCHECK(same);

	if(failures) {
		Cerr() << failures << " check(s) failed\n";
		for(const String& e : a.errors) Cerr() << "routing: " << e << "\n";
		SetExitCode(1);
		return;
	}
	Cout() << "SimaCheckUC1: all checks passed (eaten=" << a.eaten << ", searched=" << a.sawSearch
	       << ", eat-step=" << a.sawEat << ")\n";
}

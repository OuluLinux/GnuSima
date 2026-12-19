#include <Sima/Scenario/Scenario.h>
#include <Sima/World/Entities.h>

// UC1 acceptance: "Adam seeks Schnitzel" (docs 06, docs 05 section 6) run headless from
// config/scenarios/uc1.properties. Checks: no errors, the agent eats the Schnitzel exactly
// once, the Schnitzel is gone, and two runs with the same seed give identical traces.
// Run from the repository root (or pass it as the first argument).

using namespace Upp;
using namespace Sima;

static int failures = 0;
#define TCHECK(cond) do { if(!(cond)) { failures++; Cerr() << "FAIL line " << __LINE__ << ": " #cond "\n"; } } while(0)

static const int Steps = 400;

struct Run {
	String trace;
	int eaten = 0;
	bool schnitzelAlive = false;
	bool sawEat = false;
	String error;
	bool ok = false;
};

static Run RunUc1(const String& root, uint64 seed)
{
	Run r;
	BuildOptions options;
	options.root = root;
	Scenario scenario;
	if(!LoadScenarioFile("config/scenarios/uc1.properties", options, scenario, r.error)) return r;
	World world(scenario.fieldWidth, scenario.fieldHeight, seed);
	world.SetWalls(scenario.walls);
	Vector<String> warnings;
	if(!BuildScenario(scenario, world, options, warnings, r.error)) return r;
	for(int s = 0; s < Steps; s++) world.Step();

	for(int i = 0; i < world.GetCount(); i++) {
		WorldEntity& e = world.At(i);
		if(Animate* a = dynamic_cast<Animate*>(&e)) {
			r.eaten = a->GetEatenCount();
			if(BaseDecisionUnit* du = a->GetDecisionUnit())
				for(const String& line : du->GetTrace()) r.trace << line << "\n";
		} else if(e.type == "SCHNITZEL" && e.alive)
			r.schnitzelAlive = true;
	}
	r.sawEat = r.trace.Find("action=eat") >= 0;
	r.ok = true;
	return r;
}

CONSOLE_APP_MAIN
{
	String root = CommandLine().GetCount() > 0 ? CommandLine()[0] : String(".");
	Run a = RunUc1(root, 1);
	TCHECK(a.ok);
	if(!a.ok) Cerr() << a.error << "\n";
	TCHECK(a.eaten == 1);
	TCHECK(!a.schnitzelAlive);
	TCHECK(a.sawEat);

	Run b = RunUc1(root, 1);
	TCHECK(b.ok);
	TCHECK(a.trace == b.trace);

	if(failures) {
		Cerr() << failures << " check(s) failed\n";
		SetExitCode(1);
	} else
		Cout() << "UC1 checks passed (eaten=" << a.eaten << ", deterministic)\n";
}

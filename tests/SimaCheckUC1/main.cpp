#include <Sima/Scenario/Scenario.h>
#include <Sima/World/Entities.h>
#include <Sima/Psy/PsyDU.h>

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
	bool forgot = false;                    // memory forgot the eaten Schnitzel
	int schnitzelInMemory = -1;             // Schnitzel structures left in LTM after the run
	int memoryErrors = -1;                  // Validate() messages after the run
	int searchAfterMeal = -1;               // SEARCH_FOR / MOVE_TO lines after the meal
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
			if(BaseDecisionUnit* du = a->GetDecisionUnit()) {
				for(const String& line : du->GetTrace()) r.trace << line << "\n";
				if(PsyDecisionUnit* psy = dynamic_cast<PsyDecisionUnit*>(du)) {
					const LongTermMemory& ltm = psy->GetContext().ltm;
					r.schnitzelInMemory = ltm.FindByContent(DataType::ThingPresentationMesh, "SCHNITZEL").GetCount();
					// Dangling links are the failure the forget must not cause. Body-state TPMs
					// without associations are a known gap (docs 14), not counted here.
					r.memoryErrors = 0;
					for(const String& m : ltm.Store().Validate())
						if(m.Find("missing id") >= 0) r.memoryErrors++;
				}
			}
		} else if(e.type == "SCHNITZEL" && e.alive)
			r.schnitzelAlive = true;
	}
	r.sawEat = r.trace.Find("action=eat") >= 0;
	// Lines after the "forgot" line must not search or move: nothing is left to seek.
	int at = r.trace.Find("forgot SCHNITZEL");
	r.forgot = at >= 0;
	r.searchAfterMeal = 0;
	if(r.forgot) {
		String rest = r.trace.Mid(r.trace.Find('\n', at) + 1);
		Vector<String> lines = Split(rest, '\n');
		for(const String& l : lines)
			if(l.Find("SEARCH_FOR") >= 0 || l.Find("MOVE_TO") >= 0) r.searchAfterMeal++;
	}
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
	TCHECK(a.forgot);
	TCHECK(a.schnitzelInMemory == 0);
	TCHECK(a.memoryErrors == 0);
	TCHECK(a.searchAfterMeal == 0);

	Run b = RunUc1(root, 1);
	TCHECK(b.ok);
	TCHECK(a.trace == b.trace);

	if(failures) {
		Cerr() << failures << " check(s) failed\n";
		SetExitCode(1);
	} else
		Cout() << "UC1 checks passed (eaten=" << a.eaten << ", deterministic)\n";
}

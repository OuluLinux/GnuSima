#include <Sima/Scenario/Scenario.h>
#include <Sima/World/Entities.h>

// Scenario loader checks (docs 07 section 5.1). Run from the repository root.

using namespace Upp;
using namespace Sima;

static int failures = 0;
#define TCHECK(cond) do { if(!(cond)) { failures++; Cerr() << "FAIL line " << __LINE__ << ": " #cond "\n"; } } while(0)

static int CountType(World& w, const String& type)
{
	int n = 0;
	for(int i = 0; i < w.GetCount(); i++)
		if(w.At(i).type == type && w.At(i).alive) n++;
	return n;
}

static const char* Header =
	"loader_type=SIMPLE_PROPERTY_LOADER\n"
	"loader_version=3\n"
	"field_width=100\n"
	"field_height=100\n";

CONSOLE_APP_MAIN
{
	String root = CommandLine().GetCount() > 0 ? CommandLine()[0] : String(".");
	BuildOptions options;
	options.root = root;
	String error;

	// Tutorial file: one ARSIN, one CAKE, one STONE (REMOTEBOT and PLANT/CAN are 0).
	{
		Scenario s;
		TCHECK(LoadScenarioFile("config/scenarios/tutorial.properties", options, s, error));
		TCHECK(s.title == "Clemens' testscenario");
		TCHECK(s.walls);
		TCHECK(s.groups.GetCount() == 6);
		World w(s.fieldWidth, s.fieldHeight, 1);
		w.SetWalls(s.walls);
		Vector<String> warnings;
		TCHECK(BuildScenario(s, w, options, warnings, error));
		TCHECK(w.GetCount() == 3);
		TCHECK(CountType(w, "ARSIN") == 1);
		TCHECK(CountType(w, "CAKE") == 1);
		TCHECK(CountType(w, "STONE") == 1);
		TCHECK(warnings.GetCount() == 0);   // immortal is implemented
	}

	// Errors are reported, not silently ignored.
	{
		Scenario s;
		TCHECK(!ParseScenario("loader_type=OTHER\nloader_version=3\n", s, error));
		TCHECK(!ParseScenario("loader_type=SIMPLE_PROPERTY_LOADER\nloader_version=2\n", s, error));
		TCHECK(!ParseScenario(String(Header) + "field_width=0\n", s, error));
		TCHECK(!ParseScenario(String(Header) +
			"entitygroups.numentitygroups=1\nentitygroups.0.groupentitytype=CAKE\n"
			"entitygroups.0.numentities=1\nentitygroups.0.positions.positiontype=SIDEWAYS\n", s, error));
		TCHECK(!ParseScenario(String(Header) +
			"entitygroups.numentitygroups=1\nentitygroups.0.numentities=1\n", s, error));
	}
	{
		Scenario s;
		TCHECK(ParseScenario(String(Header) +
			"entitygroups.numentitygroups=1\nentitygroups.0.groupentitytype=UNICORN\n"
			"entitygroups.0.numentities=1\nentitygroups.0.positions.positiontype=RANDOM\n", s, error));
		World w(100, 100, 1);
		Vector<String> warnings;
		TCHECK(!BuildScenario(s, w, options, warnings, error));   // unknown entity type
		TCHECK(error.Find("UNICORN") >= 0);
	}
	{
		Scenario s;
		TCHECK(ParseScenario(String(Header) +
			"entitygroups.numentitygroups=1\nentitygroups.0.groupentitytype=CAKE\n"
			"entitygroups.0.numentities=2\nentitygroups.0.positions.positiontype=LIST\n"
			"entitygroups.0.positions.0.pos_x=10\nentitygroups.0.positions.0.pos_y=10\n", s, error));
		World w(100, 100, 1);
		Vector<String> warnings;
		TCHECK(!BuildScenario(s, w, options, warnings, error));   // two entities, one position
	}

	// RANDOM placement is fixed by the seed; a different seed gives different positions.
	{
		const char* text = "entitygroups.numentitygroups=1\nentitygroups.0.groupentitytype=CAKE\n"
			"entitygroups.0.numentities=3\nentitygroups.0.positions.positiontype=RANDOM\n";
		Scenario s1, s2;
		TCHECK(ParseScenario(String(Header) + text, s1, error));
		TCHECK(ParseScenario(String(Header) + text, s2, error));
		World a(100, 100, 42), b(100, 100, 42), c(100, 100, 43);
		Vector<String> warnings;
		TCHECK(BuildScenario(s1, a, options, warnings, error));
		TCHECK(BuildScenario(s2, b, options, warnings, error));
		TCHECK(BuildScenario(s2, c, options, warnings, error));
		bool same = true, differs = false;
		for(int i = 0; i < 3; i++) {
			same = same && a.At(i).position.x == b.At(i).position.x && a.At(i).position.y == b.At(i).position.y;
			differs = differs || a.At(i).position.x != c.At(i).position.x;
		}
		TCHECK(same);
		TCHECK(differs);
	}

	// Unimplemented overwrite keys are reported as warnings.
	{
		Scenario s;
		TCHECK(ParseScenario(String(Header) +
			"entitygroups.numentitygroups=1\nentitygroups.0.groupentitytype=CAKE\n"
			"entitygroups.0.numentities=1\nentitygroups.0.positions.positiontype=RANDOM\n"
			"entitygroups.0.overwriteentitydefaults.weight=5\n", s, error));
		World w(100, 100, 1);
		Vector<String> warnings;
		TCHECK(BuildScenario(s, w, options, warnings, error));
		TCHECK(warnings.GetCount() == 1);
	}

	// The selector's list: every scenario file, sorted; a bad file is listed with its error.
	{
		Vector<ScenarioEntry> list = ListScenarios(AppendFileName(root, "config/scenarios"));
		TCHECK(list.GetCount() >= 2);
		bool tutorial = false, uc1 = false;
		for(const ScenarioEntry& e : list) {
			TCHECK(e.ok);
			tutorial = tutorial || e.file.EndsWith("tutorial.properties");
			uc1 = uc1 || e.file.EndsWith("uc1.properties");
		}
		TCHECK(tutorial && uc1);
		for(int i = 1; i < list.GetCount(); i++)
			TCHECK(list[i - 1].file < list[i].file);

		String bad = AppendFileName(GetTempDirectory(), "claude-bad-scenario-dir");
		RealizeDirectory(bad);
		SaveFile(AppendFileName(bad, "broken.properties"), "loader_type=OTHER\n");
		Vector<ScenarioEntry> badList = ListScenarios(bad);
		TCHECK(badList.GetCount() == 1);
		TCHECK(badList.GetCount() == 1 && !badList[0].ok && badList[0].error.GetCount() > 0);
		DeleteFile(AppendFileName(bad, "broken.properties"));
		DeleteFolderDeep(bad);
	}

	if(failures) {
		Cerr() << failures << " check(s) failed\n";
		SetExitCode(1);
	} else
		Cout() << "scenario checks passed\n";
}

#include <Sima/Scenario/Scenario.h>
#include <Sima/World/Entities.h>

using namespace Upp;
using namespace Sima;

// Headless runner (docs 07 section 4: the simulation loop without the GUI).
//
//   GnuSimaCli [-config FILE] [-path DIR] [-steps N] [-seed N] [-du TYPE]
//              [-memory FILE] [-log FILE] [-dump] [-trace] [-autostart]
//
//   -config    scenario file (default config/scenarios/tutorial.properties)
//   -path      directory that relative paths are resolved against (default: current directory)
//   -steps     number of steps (default 400)
//   -seed      seed of the world generator; the same seed gives the same run (default 1)
//   -du        replace the decision unit of every animate entity (PA, REACTIVE, DUMB, REMOTE)
//   -memory    replace the memory file of the PA decision unit
//   -log       write one line per entity per step
//   -dump      print the final state of every entity
//   -trace     print the decision-unit trace
//   -autostart accepted for compatibility: a headless run always starts at once

namespace {

String Describe(WorldEntity& e)
{
	String s = e.type + " id=" + AsString(e.id) + " pos=(" + FormatDoubleFix(e.position.x, 2) + ","
		+ FormatDoubleFix(e.position.y, 2) + ")";
	if(Animate* a = dynamic_cast<Animate*>(&e)) {
		s << " alive=" << AsString((int)a->alive) << " energy=" << FormatDoubleFix(a->GetEnergy(), 3)
		  << " stomach=" << FormatDoubleFix(a->GetStomachFill(), 3) << " health=" << FormatDoubleFix(a->GetHealth(), 3)
		  << " eaten=" << AsString(a->GetEatenCount());
	} else
		s << " alive=" << AsString((int)e.alive);
	return s;
}

}

CONSOLE_APP_MAIN
{
	String config = "config/scenarios/tutorial.properties";
	String root;
	int steps = 400;
	uint64 seed = 1;
	BuildOptions options;
	String logFile;
	bool dump = false, trace = false;

	const Vector<String>& args = CommandLine();
	for(int i = 0; i < args.GetCount(); i++) {
		const String& a = args[i];
		bool hasValue = i + 1 < args.GetCount();
		if(a == "-config" && hasValue) config = args[++i];
		else if(a == "-path" && hasValue) root = args[++i];
		else if(a == "-steps" && hasValue) steps = ScanInt(args[++i]);
		else if(a == "-seed" && hasValue) seed = (uint64)ScanInt64(args[++i]);
		else if(a == "-du" && hasValue) options.duOverride = args[++i];
		else if(a == "-memory" && hasValue) options.memoryOverride = args[++i];
		else if(a == "-log" && hasValue) logFile = args[++i];
		else if(a == "-dump") dump = true;
		else if(a == "-trace") trace = true;
		else if(a == "-autostart") {}
		else {
			Cerr() << "unknown option or missing value: " << a << "\n";
			SetExitCode(2);
			return;
		}
	}
	options.root = root.IsEmpty() ? String(".") : root;

	Scenario scenario;
	String error;
	if(!LoadScenarioFile(config, options, scenario, error)) {
		Cerr() << error << "\n";
		SetExitCode(1);
		return;
	}
	World world(scenario.fieldWidth, scenario.fieldHeight, seed);
	world.SetWalls(scenario.walls);
	Vector<String> warnings;
	if(!BuildScenario(scenario, world, options, warnings, error)) {
		Cerr() << error << "\n";
		SetExitCode(1);
		return;
	}
	for(const String& w : warnings) Cerr() << "warning: " << w << "\n";

	String log;
	for(int s = 0; s < steps; s++) {
		world.Step();
		if(!logFile.IsEmpty())
			for(int i = 0; i < world.GetCount(); i++)
				log << "step=" << AsString(world.GetStep()) << " " << Describe(world.At(i)) << "\n";
	}

	Cout() << "scenario: " << scenario.title << "\n";
	Cout() << "steps=" << world.GetStep() << " entities=" << world.GetCount() << "\n";
	if(dump)
		for(int i = 0; i < world.GetCount(); i++) Cout() << Describe(world.At(i)) << "\n";
	if(trace)
		for(int i = 0; i < world.GetCount(); i++)
			if(Animate* a = dynamic_cast<Animate*>(&world.At(i)))
				if(BaseDecisionUnit* du = a->GetDecisionUnit())
					for(const String& line : du->GetTrace()) Cout() << line << "\n";
	if(!logFile.IsEmpty() && !SaveFile(logFile, log)) {
		Cerr() << "cannot write log: " << logFile << "\n";
		SetExitCode(1);
	}
}

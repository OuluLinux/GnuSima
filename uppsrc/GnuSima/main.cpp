#include "ScenarioSelector.h"
#include "WorldWindow.h"
#include <Sima/Scenario/Scenario.h>

using namespace Upp;

// GnuSima application. -path DIR sets the directory that holds config/ (default: the
// current directory). The GUI and TUI builds share these sources.

#ifdef flagMAIN
GUI_APP_MAIN
{
	String root, worldFile;
	const Vector<String>& args = CommandLine();
	for(int i = 0; i + 1 < args.GetCount(); i++) {
		if(args[i] == "-path") root = args[i + 1];
		if(args[i] == "-world") worldFile = args[i + 1];
	}
	if(root.IsEmpty()) root = GetCurrentDirectory();

	// -world FILE opens the world display window directly (no selector), for checks.
	if(!worldFile.IsEmpty()) {
		Sima::Scenario s;
		Sima::BuildOptions options;
		options.root = root;
		String error;
		if(!Sima::LoadScenarioFile(worldFile, options, s, error)) {
			PromptOK("The scenario cannot be loaded:&" + error);
			return;
		}
		One<Sima::World> built = MakeOne<Sima::World>(s.fieldWidth, s.fieldHeight, 1);
		built->SetWalls(s.walls);
		Vector<String> warnings;
		if(!Sima::BuildScenario(s, *built, options, warnings, error)) {
			PromptOK("The scenario cannot be built:&" + error);
			return;
		}
		GnuSima::WorldWindow window(pick(built));
		window.Run();
		return;
	}

	GnuSima::ScenarioSelector selector(root);
	selector.Run();
	// Start Scenario closes the selector with a world; the world display window runs next.
	if(selector.HasWorld()) {
		GnuSima::WorldWindow window(selector.TakeWorld());
		window.Run();
	}
}
#endif

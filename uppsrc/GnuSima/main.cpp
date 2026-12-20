#include "ScenarioSelector.h"
#include "WorldWindow.h"
#include "ControlWindow.h"

using namespace Upp;

// GnuSima application. -path DIR sets the directory that holds config/ (default: the
// current directory). -world FILE skips the selector and opens the simulator windows on
// that scenario (for checks). The GUI and TUI builds share these sources.

namespace GnuSima {

// Opens the world display and the control window on drv; closing either closes both.
static void RunSimulator(SimDriver& drv)
{
	WorldWindow world(drv);
	ControlWindow control(drv);
	// Both windows are open, not modal. One event loop runs until the world window closes,
	// and closing either window closes the other.
	world.WhenClose = [&] { world.Close(); control.Close(); };
	control.WhenClose = [&] { control.Close(); world.Close(); };
	world.Open();
	control.Open();
	Ctrl::EventLoop(&world);
}

}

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

	if(!worldFile.IsEmpty()) {
		GnuSima::SimDriver drv(root, worldFile);
		String error;
		if(!drv.Load(error)) {
			PromptOK("The scenario cannot be loaded:&" + error);
			return;
		}
		GnuSima::RunSimulator(drv);
		return;
	}

	GnuSima::ScenarioSelector selector(root);
	selector.Run();
	// Start Scenario closes the selector with a built simulation; the windows run next.
	if(selector.HasDriver()) {
		One<GnuSima::SimDriver> drv = selector.TakeDriver();
		GnuSima::RunSimulator(*drv);
	}
}
#endif

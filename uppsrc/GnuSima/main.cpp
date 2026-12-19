#include "ScenarioSelector.h"

using namespace Upp;

// GnuSima application. -path DIR sets the directory that holds config/ (default: the
// current directory). The GUI and TUI builds share these sources.

#ifdef flagMAIN
GUI_APP_MAIN
{
	String root;
	const Vector<String>& args = CommandLine();
	for(int i = 0; i + 1 < args.GetCount(); i++)
		if(args[i] == "-path") root = args[i + 1];
	if(root.IsEmpty()) root = GetCurrentDirectory();

	GnuSima::ScenarioSelector selector(root);
	selector.Run();
}
#endif

#include <CtrlLib/CtrlLib.h>

using namespace Upp;

// Skeleton: an empty window. The replica windows (docs/reference/08-gui-reference.md)
// are added in phase gui-replica.

#ifdef flagMAIN
GUI_APP_MAIN
{
	TopWindow win;
	win.Title("GnuSima").Sizeable().SetRect(0, 0, 640, 480);
	Label l;
	l.SetLabel("GnuSima skeleton: no simulation yet");
	win.Add(l.HSizePos(8, 8).VSizePos(8, 8));
	win.Run();
}
#endif

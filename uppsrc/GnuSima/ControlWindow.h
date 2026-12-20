#ifndef _GnuSima_ControlWindow_h_
#define _GnuSima_ControlWindow_h_

#include <CtrlLib/CtrlLib.h>
#include "SimDriver.h"

// Control window "ARSini World V1.3" (docs/reference/08-gui-reference.md section 4.2):
// menu bar, the six-tab pane, and the control bar (next step, pause, restart, the step
// label and the Time combo). The MASON tabs other than About are not documented in
// detail, so they show a placeholder. The control bar drives the shared SimDriver.

namespace GnuSima {

using namespace Upp;

class ControlWindow : public TopWindow {
public:
	explicit ControlWindow(SimDriver& drv);

private:
	void OnTick();
	void OnPlayPause();
	void OnNext();
	void OnRestart();
	void Refresh();

	SimDriver& drv;
	MenuBar menu;
	TabCtrl tabs;
	ParentCtrl aboutPane;
	Label aboutTitle, aboutBy, aboutLink, aboutText;
	Label displaysNote, inspectorsNote, modelNote, eventlogNote, consoleNote;
	Button playPause, nextStep, restart;
	Label stepLabel;
	DropList timeMode;
};

}

#endif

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
	void OnPlayPause();
	void OnNext();
	void OnRestart();
	void Refresh();
	void BuildInspector();
	void RefreshInspector();
	void OnSelectEntity();

	SimDriver& drv;
	MenuBar menu;
	TabCtrl tabs;
	ParentCtrl aboutPane;
	Label aboutTitle, aboutBy, aboutLink, aboutText;
	Label displaysNote, modelNote, eventlogNote, consoleNote;

	// Inspectors tab (08 section 4.3): entity list, location, property rows and buttons.
	ParentCtrl inspectorPane;
	ArrayCtrl entityList;
	Vector<int> entityIds;      // entity id of each list row
	int shownId = -1;           // entity shown in the property rows, -1 for none
	Label location, locationValue, inspectorTitle;
	Label propName[7], propValue[7];
	Button entityDetails, bodyDetails, brainDetails, overview, emptyList, detach;
	Button playPause, nextStep, restart;
	Label stepLabel;
	DropList timeMode;
};

}

#endif

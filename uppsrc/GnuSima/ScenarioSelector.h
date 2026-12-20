#ifndef _GnuSima_ScenarioSelector_h_
#define _GnuSima_ScenarioSelector_h_

#include <CtrlLib/CtrlLib.h>
#include <Sima/Scenario/Scenario.h>
#include "SimDriver.h"

// ARS Scenario Selector (docs/reference/08-gui-reference.md section 2). The layout and
// texts follow the documentation; the scenario list comes from Sima::ListScenarios.
// Start Scenario checks that the selected scenario loads. The simulator windows and
// the scenario editor and adaptor window are later steps (08 sections 3 and 4).

namespace GnuSima {

using namespace Upp;

// The grey image box of the Description group. Draws the image when one is set, otherwise
// a note with the file name.
class ImageBox : public Ctrl {
public:
	Image image;
	String note;

	virtual void Paint(Draw& w) override;
};

class ScenarioSelector : public TopWindow {
public:
	// root: the directory that holds config/ (default: the current directory).
	explicit ScenarioSelector(const String& root);

	// File of the scenario that Start Scenario last accepted (empty if none).
	const String& GetStarted() const { return started; }

	// The simulation built by Start Scenario; empty until a scenario is started. The caller
	// takes ownership (main opens the simulator windows with it).
	bool HasDriver() const { return !driver.IsEmpty(); }
	One<SimDriver> TakeDriver() { return pick(driver); }

private:
	void Fill();
	void OnSelect();
	void OnStart();
	void OnEdit();
	void ShowDetails(const Sima::ScenarioEntry* e);

	String root;
	Vector<Sima::ScenarioEntry> entries;
	String started;
	One<SimDriver> driver;

	ArrayCtrl list;
	Label scenarioGroup, descGroup;
	Label titleLabel, titleValue, fieldLabel, fieldValue, fileLabel, fileValue;
	ImageBox imageBox;
	DocEdit shortDesc, longDesc;
	Option impstage, autostart, adaptor;
	Button startButton, exitButton, editButton;
};

}

#endif

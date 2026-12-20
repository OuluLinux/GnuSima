#include "ControlWindow.h"

namespace GnuSima {

using namespace Upp;

// Milliseconds between the steps of a running simulation (design: the docs give no rate).
static const int TickMs = 40;
static const int TimerId = 1;  // id of the simulation timer (Ctrl timers take an int id)

ControlWindow::ControlWindow(SimDriver& d)
	: drv(d)
{
	Title("ARSini World V1.3");
	Sizeable().Zoomable();
	SetRect(520, 0, 380, 780);

	menu.Set([=](Bar& bar) {
		bar.Sub("File", [=](Bar& sub) { sub.Add("Exit", [=] { Close(); }); });
	});
	Add(menu.TopPos(0, 20).HSizePos());

	// Tab row as in 08 section 4.2. Only About has content; the others are not documented.
	aboutTitle.SetLabel("ARSin World V 1.0");
	aboutBy.SetLabel("By the ARS-Team...");
	aboutLink.SetLabel("ars.ict.tuwien.ac.at");
	aboutText.SetLabel("(The German description is not reproduced here; see docs/reference/09.)");
	displaysNote.SetLabel("Not implemented yet.");
	inspectorsNote.SetLabel("Not implemented yet (08 section 4.3).");
	modelNote.SetLabel("Not implemented yet.");
	eventlogNote.SetLabel("Not implemented yet.");
	consoleNote.SetLabel("Not implemented yet.");

	Add(tabs.HSizePos(4, 4).VSizePos(24, 60));
	tabs.Add(displaysNote.SizePos(), "Displays");
	tabs.Add(inspectorsNote.SizePos(), "Inspectors");
	tabs.Add(modelNote.SizePos(), "Model");
	tabs.Add(eventlogNote.SizePos(), "Eventlog");
	aboutPane.Add(aboutTitle.LeftPos(10, 340).TopPos(20, 24));
	aboutPane.Add(aboutBy.LeftPos(10, 340).TopPos(50, 20));
	aboutPane.Add(aboutLink.LeftPos(10, 340).TopPos(74, 20));
	aboutPane.Add(aboutText.LeftPos(10, 340).TopPos(110, 40));
	tabs.Add(aboutPane.SizePos(), "About");
	tabs.Add(consoleNote.SizePos(), "Console");

	// Control bar, left to right (08 section 4.2 table).
	playPause.SetLabel("\u275A\u275A");
	nextStep.SetLabel("\u25B6|");
	restart.SetLabel("\u25A0");
	playPause.WhenAction = [=] { OnPlayPause(); };
	nextStep.WhenAction = [=] { OnNext(); };
	restart.WhenAction = [=] { OnRestart(); };
	timeMode.Add("Time");
	timeMode.Add("Steps");
	timeMode.SetIndex(1);
	timeMode.WhenAction = [=] { Refresh(); };

	Add(playPause.LeftPos(40, 40).BottomPos(10, 26));
	Add(nextStep.LeftPos(4, 36).BottomPos(10, 26));
	Add(restart.LeftPos(84, 36).BottomPos(10, 26));
	Add(stepLabel.LeftPos(130, 110).BottomPos(14, 20));
	Add(timeMode.RightPos(10, 110).BottomPos(10, 26));

	drv.WhenChanged << [=] { Refresh(); };
	Refresh();
}

void ControlWindow::Refresh()
{
	int step = drv.GetStep();
	// The label shows "At Start" before the first step, then the step number (08 section 4.2).
	if(step == 0)
		stepLabel.SetLabel("At Start");
	else
		stepLabel.SetLabel(Format("%d", step));
	playPause.SetLabel(drv.IsRunning() ? "\u275A\u275A" : "\u25B6");
}

void ControlWindow::OnTick()
{
	drv.Step(drv.GetSkip());
}

void ControlWindow::OnPlayPause()
{
	if(drv.IsRunning()) {
		KillTimeCallback(TimerId);
		drv.SetRunning(false);
	}
	else {
		SetTimeCallback(-TickMs, [=] { OnTick(); }, TimerId);
		drv.SetRunning(true);
	}
}

void ControlWindow::OnNext()
{
	if(drv.IsRunning()) return;  // stepping by hand while running would race the timer
	drv.Step(1);
}

void ControlWindow::OnRestart()
{
	KillTimeCallback(TimerId);
	String error;
	if(!drv.Restart(error))
		PromptOK("The simulation cannot be restarted:&" + error);
}

}

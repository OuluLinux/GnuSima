#include "ControlWindow.h"

namespace GnuSima {

using namespace Upp;

// Milliseconds between the steps of a running simulation (design: the docs give no rate).

ControlWindow::ControlWindow(SimDriver& d)
	: drv(d)
{
	Title("ARSini World V1.3");
	Sizeable().Zoomable();
	SetRect(520, 0, 380, 780);

	AddFrame(menu);  // a frame sits above the window body, like a native menu bar
	menu.Set([=](Bar& bar) {
		bar.Sub("File", [=](Bar& sub) { sub.Add("Exit", [=] { Close(); }); });
	});

	// Tab row as in 08 section 4.2. Only About has content; the others are not documented.
	aboutTitle.SetLabel("ARSin World V 1.0");
	aboutBy.SetLabel("By the ARS-Team...");
	aboutLink.SetLabel("ars.ict.tuwien.ac.at");
	aboutText.SetLabel("(The German description is not reproduced here; see docs/reference/09.)");
	displaysNote.SetLabel("Not implemented yet.");
	modelNote.SetLabel("Not implemented yet.");
	eventlogNote.SetLabel("Not implemented yet.");
	consoleNote.SetLabel("Not implemented yet.");

	Add(tabs.HSizePos(4, 4).VSizePos(24, 60));
	tabs.Add(displaysNote.SizePos(), "Displays");
	BuildInspector();
	tabs.Add(inspectorPane.SizePos(), "Inspectors");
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

// Inspectors tab, layout from 08 section 4.3. The split-pane grip is not drawn: the list
// and the property rows are stacked. Entity Details, Body Details, Brain Details and
// ARSin Overview have no window yet, so they are disabled.
void ControlWindow::BuildInspector()
{
	inspectorTitle.SetLabel("ARS Entity Inspector");
	location.SetLabel("Location");
	locationValue.SetLabel("-");

	static const char *names[7] = { "ID", "UID", "Type", "Body", "Mind", "Position X", "Position Y" };
	for(int i = 0; i < 7; i++) {
		propName[i].SetLabel(names[i]);
		propName[i].SetFont(StdFont().Bold());
		propValue[i].SetLabel("-");
	}

	entityList.AddColumn("Inspected object");
	entityList.WhenSel = [=] { OnSelectEntity(); };

	entityDetails.SetLabel("Entity Details...");
	bodyDetails.SetLabel("Body Details...");
	brainDetails.SetLabel("Brain Details...");
	overview.SetLabel("ARSin Overview");
	emptyList.SetLabel("Empty List");
	detach.SetLabel("Detatch");
	entityDetails.Disable();
	bodyDetails.Disable();
	brainDetails.Disable();
	overview.Disable();
	detach.Disable();
	emptyList.WhenAction = [=] { entityList.KillCursor(); shownId = -1; RefreshInspector(); };

	inspectorPane.Add(entityList.LeftPos(4, 360).TopPos(4, 150));
	inspectorPane.Add(location.LeftPos(4, 80).TopPos(164, 20));
	inspectorPane.Add(locationValue.LeftPos(90, 260).TopPos(164, 20));
	inspectorPane.Add(inspectorTitle.LeftPos(4, 360).TopPos(190, 20));
	for(int i = 0; i < 7; i++) {
		inspectorPane.Add(propName[i].LeftPos(12, 110).TopPos(216 + 22 * i, 20));
		inspectorPane.Add(propValue[i].LeftPos(130, 230).TopPos(216 + 22 * i, 20));
	}
	int y = 216 + 22 * 7 + 16;
	inspectorPane.Add(entityDetails.LeftPos(12, 200).TopPos(y, 26));
	inspectorPane.Add(bodyDetails.LeftPos(12, 200).TopPos(y + 30, 26));
	inspectorPane.Add(brainDetails.LeftPos(12, 200).TopPos(y + 60, 26));
	inspectorPane.Add(overview.LeftPos(12, 200).TopPos(y + 90, 26));
	inspectorPane.Add(emptyList.LeftPos(12, 120).TopPos(y + 130, 26));
	inspectorPane.Add(detach.LeftPos(140, 120).TopPos(y + 130, 26));
}

void ControlWindow::RefreshInspector()
{
	Vector<SimDriver::EntityRow> rows = drv.Entities();

	// Rebuild the list only when the set of entities changes, so the selection survives
	// the 40 ms refreshes; keep the selected entity by id.
	bool same = rows.GetCount() == entityIds.GetCount();
	for(int i = 0; same && i < rows.GetCount(); i++)
		if(rows[i].id != entityIds[i]) same = false;
	if(!same) {
		entityList.Clear();
		entityIds.Clear();
		for(const SimDriver::EntityRow& r : rows) {
			entityList.Add(Format("%s (#%d)", r.type, r.id));
			entityIds.Add(r.id);
		}
		int cursor = -1;
		for(int i = 0; i < entityIds.GetCount(); i++)
			if(entityIds[i] == shownId) cursor = i;
		if(cursor >= 0)
			entityList.SetCursor(cursor);
		else
			shownId = -1;
	}

	const SimDriver::EntityRow* shown = nullptr;
	for(const SimDriver::EntityRow& r : rows)
		if(r.id == shownId) shown = &r;
	if(!shown) {
		locationValue.SetLabel("-");
		for(int i = 0; i < 7; i++)
			propValue[i].SetLabel("-");
		return;
	}
	locationValue.SetLabel(Format("(%.1f, %.1f)", shown->x, shown->y));
	propValue[0].SetLabel(Format("%s (#%d)", shown->type, shown->id));
	propValue[1].SetLabel(Format("%d", shown->id));
	propValue[2].SetLabel(shown->type);
	propValue[3].SetLabel("-");   // body class is not recorded in the world yet
	propValue[4].SetLabel("-");   // mind class is not recorded in the world yet
	propValue[5].SetLabel(Format("%.2f", shown->x));
	propValue[6].SetLabel(Format("%.2f", shown->y));
}

void ControlWindow::OnSelectEntity()
{
	int cursor = entityList.GetCursor();
	shownId = (cursor >= 0 && cursor < entityIds.GetCount()) ? entityIds[cursor] : -1;
	RefreshInspector();
}

void ControlWindow::Refresh()
{
	int step = drv.GetStep();  // locks the driver; the worker may be running
	// The label shows "At Start" before the first step, then the step number (08 section 4.2).
	if(step == 0)
		stepLabel.SetLabel("At Start");
	else
		stepLabel.SetLabel(Format("%d", step));
	playPause.SetLabel(drv.IsRunning() ? "\u275A\u275A" : "\u25B6");
	RefreshInspector();
}

void ControlWindow::OnPlayPause()
{
	if(drv.IsRunning())
		drv.Pause();
	else
		drv.Play();
}

void ControlWindow::OnNext()
{
	if(drv.IsRunning()) return;  // stepping by hand while running would race the worker
	drv.Step(1);
}

void ControlWindow::OnRestart()
{
	drv.Pause();
	drv.RestartAsync([=](const String& error) {
		if(error.GetCount())
			PromptOK("The simulation cannot be restarted:&" + error);
	});
}

}

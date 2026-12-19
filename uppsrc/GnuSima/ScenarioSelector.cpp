#include "ScenarioSelector.h"

namespace GnuSima {

namespace {

// Bold list items (08 section 2: "Items are in bold").
class BoldDisplay : public Display {
public:
	virtual void Paint(Draw& w, const Rect& r, const Value& q, Color ink, Color paper, dword) const
	{
		w.DrawRect(r, paper);
		Font f = StdFont().Bold();
		w.DrawText(r.left + 4, r.top + (r.GetHeight() - f.GetCy()) / 2, q.ToString(), f, ink);
	}
	virtual Size GetStdSize(const Value&) const { return Size(0, 20); }
};

// The grey image box of the Description group. Draws the image when one is set, otherwise
// a note with the file name.
class ImageBox : public Ctrl {
public:
	Image image;
	String note;

	virtual void Paint(Draw& w) override
	{
		Size sz = GetSize();
		w.DrawRect(sz, SColorFace());
		if(!IsNull(image)) {
			Size is = image.GetSize();
			w.DrawImage((sz.cx - is.cx) / 2, (sz.cy - is.cy) / 2, image);
		} else if(!note.IsEmpty())
			w.DrawText(6, 6, note, StdFont().Italic(), SColorDisabled());
	}
};

}

ScenarioSelector::ScenarioSelector(const String& r)
	: root(r)
{
	Title("ARS Scenario Selector - user: " + GetUserName()).Sizeable().SetRect(0, 0, 687, 666);

	scenarioGroup.SetLabel("Scenario");
	Add(scenarioGroup.LeftPos(8, 200).TopPos(4, 18));
	list.NoHeader();
	list.AddColumn("Scenario").SetDisplay(Single<BoldDisplay>());
	list.AddIndex("file");
	list.WhenCursor = THISBACK(OnSelect);
	Add(list.HSizePos(8, 8).TopPos(24, 170));

	descGroup.SetLabel("Description");
	Add(descGroup.LeftPos(8, 200).TopPos(202, 18));
	titleLabel.SetLabel("Scenario Title:").SetFont(StdFont().Bold());
	Add(titleLabel.LeftPos(16, 110).TopPos(224, 18));
	Add(titleValue.HSizePos(130, 8).TopPos(224, 18));
	Add(imageBox.LeftPos(16, 123).TopPos(248, 123));
	shortDesc.SetEditable(false);
	Add(shortDesc.HSizePos(150, 8).TopPos(248, 60));
	fieldLabel.SetLabel("Field Size:").SetFont(StdFont().Bold());
	Add(fieldLabel.LeftPos(150, 90).TopPos(314, 18));
	Add(fieldValue.HSizePos(244, 8).TopPos(314, 18));
	fileLabel.SetLabel("Filename:").SetFont(StdFont().Bold());
	Add(fileLabel.LeftPos(16, 90).TopPos(376, 18));
	Add(fileValue.HSizePos(110, 8).TopPos(376, 18));
	longDesc.SetEditable(false);
	Add(longDesc.HSizePos(8, 8).TopPos(400, 150));

	impstage.SetLabel("impstage");
	autostart.SetLabel("autostart").Set(true);
	adaptor.SetLabel("adaptor");
	Add(impstage.LeftPos(8, 90).BottomPos(10, 24));
	Add(autostart.LeftPos(100, 90).BottomPos(10, 24));
	Add(adaptor.LeftPos(192, 90).BottomPos(10, 24));
	editButton.SetLabel("Edit");
	editButton <<= THISBACK(OnEdit);
	startButton.SetLabel("Start Scenario");
	startButton <<= THISBACK(OnStart);
	exitButton.SetLabel("Exit");
	exitButton <<= THISBACK(Close);
	Add(editButton.RightPos(8, 90).BottomPos(10, 24));
	Add(exitButton.RightPos(102, 90).BottomPos(10, 24));
	Add(startButton.RightPos(196, 150).BottomPos(10, 24));

	Fill();
}

void ScenarioSelector::Fill()
{
	entries = Sima::ListScenarios(AppendFileName(root, "config/scenarios"));
	list.Clear();
	for(const Sima::ScenarioEntry& e : entries)
		list.Add(e.ok ? e.title : (GetFileName(e.file) + " (cannot load)"), e.file);
	if(list.GetCount() > 0) list.SetCursor(0);
	else ShowDetails(nullptr);
}

void ScenarioSelector::OnSelect()
{
	int c = list.GetCursor();
	if(c < 0 || c >= entries.GetCount()) {
		ShowDetails(nullptr);
		return;
	}
	ShowDetails(&entries[c]);
}

void ScenarioSelector::ShowDetails(const Sima::ScenarioEntry* e)
{
	if(!e) {
		titleValue.SetLabel("");
		fieldValue.SetLabel("");
		fileValue.SetLabel("");
		shortDesc.SetData("");
		longDesc.SetData("");
		imageBox.image = Image();
		imageBox.note = "";
		imageBox.Refresh();
		return;
	}
	titleValue.SetLabel(e->title);
	fieldValue.SetLabel(e->ok ? Format("%g x %g", e->fieldWidth, e->fieldHeight) : String());
	fileValue.SetLabel(e->file);
	shortDesc.SetData(e->ok ? e->shortDescription : e->error);
	longDesc.SetData(e->description);
	// Images are not drawn yet: the PNG plugin is not wired into this build. The box
	// names the image instead, so the scenario data stays visible (08 section 2).
	imageBox.image = Image();
	imageBox.note = e->image.IsEmpty() ? String("no image") : "Image: " + e->image;
	imageBox.Refresh();
}

void ScenarioSelector::OnStart()
{
	int c = list.GetCursor();
	if(c < 0 || c >= entries.GetCount()) {
		PromptOK("Select a scenario first.");
		return;
	}
	const Sima::ScenarioEntry& e = entries[c];
	if(!e.ok) {
		PromptOK("The scenario cannot be loaded:&" + e.error);
		return;
	}
	Sima::Scenario s;
	Sima::BuildOptions options;
	options.root = root;
	String error;
	if(!Sima::LoadScenarioFile(e.file, options, s, error)) {
		PromptOK("The scenario cannot be loaded:&" + error);
		return;
	}
	Sima::World world(s.fieldWidth, s.fieldHeight, 1);
	world.SetWalls(s.walls);
	Vector<String> warnings;
	if(!Sima::BuildScenario(s, world, options, warnings, error)) {
		PromptOK("The scenario cannot be built:&" + error);
		return;
	}
	started = e.file;
	String text = Format("Scenario \"%s\" loaded: %d entities.", s.title, world.GetCount());
	for(const String& w : warnings) text << "&" << w;
	if(adaptor.Get()) text << "&The adaptor window is not implemented yet (08 section 2 [U]).";
	if(!autostart.Get()) text << "&autostart is off: the simulator windows will wait for a start (08 section 2 [E]).";
	PromptOK(text);
	Close();
}

void ScenarioSelector::OnEdit()
{
	PromptOK("The scenario editor is not implemented yet (08 section 3: layout not documented).");
}

}

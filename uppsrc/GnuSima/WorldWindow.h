#ifndef _GnuSima_WorldWindow_h_
#define _GnuSima_WorldWindow_h_

#include <CtrlLib/CtrlLib.h>
#include <Sima/World/World.h>

// World display window: "ARSini V1.3 ARSini World" (docs/reference/08-gui-reference.md
// section 4.1). It draws the field (torus or walled), the entities, and the vision
// sector of each animate agent. Colours and shapes are newly drawn, not copied from the
// wiki images. The window owns its world.

namespace GnuSima {

using namespace Upp;

class WorldField : public Ctrl {
public:
	virtual void Paint(Draw& w) override;

	void SetWorld(Sima::World* w) { world = w; }
	void SetScale(double s) { scale = s; }
	void SetOffset(Point p) { offset = p; Refresh(); }
	double GetScale() const { return scale; }
	Size FieldSize() const;

private:
	Sima::World* world = nullptr;
	double scale = 2;
	Point offset = Point(0, 0);
};

class WorldWindow : public TopWindow {
public:
	// Takes ownership of the world. The title follows 08 section 4.1.
	explicit WorldWindow(One<Sima::World> world);

	Sima::World& GetWorld() { return *world; }

	// Scale: pixels per world unit (08 section 4.1 "Scale:"). Skip: steps per redraw
	// (08 section 4.1 "Skip:"); the control window will use it when the simulation runs.
	int GetScale() const { return (int)scaleEd.GetData(); }
	int GetSkip() const { return (int)skipEd.GetData(); }

private:
	virtual void Layout() override;
	void OnScale();

	One<Sima::World> world;
	Label scaleLabel, skipLabel;
	EditIntSpin scaleEd, skipEd;
	WorldField field;
	ScrollBars sb;
};

}

#endif

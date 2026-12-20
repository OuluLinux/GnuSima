#include "WorldWindow.h"
#include <Sima/World/Entities.h>

namespace GnuSima {

using namespace Upp;

static Point ToScreen(double scale, Sima::Vec2 v)
{
	return Point((int)(v.x * scale + 0.5), (int)(v.y * scale + 0.5));
}

// Colour of an entity by its type key (newly chosen; the wiki images are not copied).
static Color TypeColor(const String& type)
{
	if(type == "STONE") return Color(120, 120, 120);
	if(type == "CAKE") return Color(230, 200, 140);
	if(type == "SCHNITZEL") return Color(235, 170, 60);
	if(type == "PLANT") return Color(120, 200, 80);
	if(type == "CAN") return Color(170, 170, 190);
	return Color(80, 80, 200);
}

Size WorldField::FieldSize() const
{
	if(!driver) return Size(0, 0);
	return Size((int)(driver->GetFieldWidth() * scale) + 1, (int)(driver->GetFieldHeight() * scale) + 1);
}

void WorldField::Paint(Draw& w)
{
	Size view = GetSize();
	w.DrawRect(view, White());
	if(!driver) return;
	// The worker thread may be stepping or swapping the world: hold the lock for the paint.
	Mutex::Lock __(driver->Mtx());
	if(!driver->HasWorld()) return;
	Sima::World& world = driver->World();

	// The field is drawn in its own coordinates; the scroll position moves the origin.
	w.Offset(-offset.x, -offset.y);

	Size fs((int)(world.GetWidth() * scale) + 1, (int)(world.GetHeight() * scale) + 1);
	// Nothing outside the world square is drawn (vision arcs may reach past the edge).
	w.Clip(0, 0, fs.cx, fs.cy);
	w.DrawRect(0, 0, fs.cx, fs.cy, Color(245, 245, 240));

	// Boundary: a thick brick-coloured frame for walls, a thin grey line for the torus.
	if(world.GetWalls()) {
		Color brick(150, 60, 40);
		w.DrawRect(0, 0, fs.cx, 4, brick);
		w.DrawRect(0, fs.cy - 4, fs.cx, 4, brick);
		w.DrawRect(0, 0, 4, fs.cy, brick);
		w.DrawRect(fs.cx - 4, 0, 4, fs.cy, brick);
	}
	else {
		Color grey(160, 160, 160);
		w.DrawLine(0, 0, fs.cx - 1, 0, 1, grey);
		w.DrawLine(0, fs.cy - 1, fs.cx - 1, fs.cy - 1, 1, grey);
		w.DrawLine(0, 0, 0, fs.cy - 1, 1, grey);
		w.DrawLine(fs.cx - 1, 0, fs.cx - 1, fs.cy - 1, 1, grey);
	}

	// Vision sectors of the animate agents: concentric arcs and radial lines (blue).
	for(int i = 0; i < world.GetCount(); i++) {
		Sima::Animate* a = dynamic_cast<Sima::Animate*>(&world.At(i));
		if(!a || !a->alive) continue;
		const Sima::BodyParams& p = a->GetParams();
		double half = p.halfVisionAngle;
		Color blue(64, 96, 255);
		for(int r = 1; r <= 3; r++) {
			double rad = p.visionRange * r / 3.0;
			// Segments, not DrawPolyline: polylines are not clipped to the field.
			const int steps = 24;
			Point prev = ToScreen(scale, a->position + Sima::Vec2(cos(a->angle - half), sin(a->angle - half)) * rad);
			for(int s = 1; s <= steps; s++) {
				double t = a->angle - half + 2 * half * s / steps;
				Point p = ToScreen(scale, a->position + Sima::Vec2(cos(t), sin(t)) * rad);
				w.DrawLine(prev, p, 1, blue);
				prev = p;
			}
		}
		for(int s = 0; s <= 3; s++) {
			double t = a->angle - half + 2 * half * s / 3.0;
			w.DrawLine(ToScreen(scale, a->position),
			           ToScreen(scale, a->position + Sima::Vec2(cos(t), sin(t)) * p.visionRange), 1, blue);
		}
	}

	// Entities, in list order. Animate agents: green body, two eyes, black centre.
	for(int i = 0; i < world.GetCount(); i++) {
		Sima::WorldEntity& e = world.At(i);
		if(!e.alive) continue;
		Point c = ToScreen(scale, e.position);
		int r = max(1, (int)(e.radius * scale + 0.5));
		if(dynamic_cast<Sima::Animate*>(&e)) {
			w.DrawEllipse(c.x - r, c.y - r, 2 * r, 2 * r, Color(40, 160, 60), 1, Black());
			int er = max(1, r / 4);
			Sima::Vec2 fwd(cos(e.angle), sin(e.angle));
			Point eye1 = ToScreen(scale, e.position + Sima::Vec2(-fwd.y, fwd.x) * (e.radius * 0.45) + fwd * (e.radius * 0.35));
			Point eye2 = ToScreen(scale, e.position - Sima::Vec2(-fwd.y, fwd.x) * (e.radius * 0.45) + fwd * (e.radius * 0.35));
			w.DrawEllipse(eye1.x - er, eye1.y - er, 2 * er, 2 * er, White(), 1, Black());
			w.DrawEllipse(eye2.x - er, eye2.y - er, 2 * er, 2 * er, White(), 1, Black());
			w.DrawEllipse(c.x - 1, c.y - 1, 3, 3, Black());
		}
		else {
			Color col = TypeColor(e.type);
			w.DrawEllipse(c.x - r, c.y - r, 2 * r, 2 * r, col, 1, Black());
		}
	}
	w.End();  // clip
	w.End();  // offset
}

WorldWindow::WorldWindow(SimDriver& d)
	: drv(d)
{
	Title("ARSini V1.3 ARSini World");
	Sizeable().Zoomable();
	SetRect(0, 0, 500, 700);

	scaleLabel.SetLabel("Scale:");
	skipLabel.SetLabel("Skip:");
	scaleEd.MinMax(1, 20);
	skipEd.MinMax(1, 1000);
	scaleEd <<= 2;
	skipEd <<= drv.GetSkip();
	skipEd.WhenAction = [=] { drv.SetSkip(skipEd.GetData()); };
	scaleEd.WhenAction = [=] { OnScale(); };

	field.SetDriver(&drv);
	field.SetScale(2);
	drv.WhenChanged << [=] { Layout(); field.Refresh(); };
	AddFrame(sb);
	Add(scaleLabel.LeftPos(4, 44).TopPos(4, 20));
	Add(scaleEd.LeftPos(50, 60).TopPos(2, 24));
	Add(skipLabel.LeftPos(124, 40).TopPos(4, 20));
	Add(skipEd.LeftPos(164, 60).TopPos(2, 24));
	Add(field.HSizePos().VSizePos(30, 0));
	sb.WhenScroll = [=] {
		field.SetOffset(Point(sb.x.Get(), sb.y.Get()));
	};
}

void WorldWindow::OnScale()
{
	field.SetScale((double)GetScale());
	Layout();
}

void WorldWindow::Layout()
{
	// The scroll range is the field size; the page is the visible part.
	sb.SetPage(field.GetSize());
	sb.SetTotal(field.FieldSize());
	field.SetOffset(Point(sb.x.Get(), sb.y.Get()));
}

}

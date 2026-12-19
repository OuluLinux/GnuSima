#include <Sima/World/World.h>

using namespace Sima;

static int failures = 0;

#define TCHECK(cond) do { if(!(cond)) { failures++; Cerr() << "FAIL " << __LINE__ << ": " #cond "\n"; } } while(0)

static bool Near(double a, double b) { return std::fabs(a - b) < 1e-9; }

// Records every phase call in a shared log, so the order can be checked.
static Vector<String>* gLog = nullptr;

class Recorder : public WorldEntity {
public:
	explicit Recorder(const char* name) : name(name) {}
	void Update(World&) override { gLog->Add(String(name) + ".update"); }
	void Sense(World&) override { gLog->Add(String(name) + ".sense"); }
	void Process(World&) override { gLog->Add(String(name) + ".process"); }
	void Execute(World&) override { gLog->Add(String(name) + ".execute"); }
private:
	const char* name;
};

class Mover : public WorldEntity {
public:
	Vec2 velocity;
	void Execute(World&) override { position = position + velocity; }
};

class Reaper : public WorldEntity {
public:
	void Sense(World&) override { alive = false; }
};

static void TestAngles()
{
	TCHECK(Near(NormalizeAngle(0), 0));
	TCHECK(Near(NormalizeAngle(-Pi2 / 4), 3 * Pi2 / 4));  // -pi/2 -> 3pi/2 (up)
	TCHECK(Near(NormalizeAngle(Pi2 + 0.5), 0.5));
}

static void TestBoundaries()
{
	World torus(200, 200);
	Vec2 p = torus.Confine(Vec2(-1, 201));
	TCHECK(Near(p.x, 199) && Near(p.y, 1));
	Vec2 d = torus.Delta(Vec2(5, 5), Vec2(195, 5));   // wrap: 190 is longer than -10
	TCHECK(Near(d.x, -10) && Near(d.y, 0));

	World walled(200, 200);
	walled.SetWalls(true);
	Vec2 c = walled.Confine(Vec2(-1, 201));
	TCHECK(Near(c.x, 0) && Near(c.y, 200));
	Vec2 dw = walled.Delta(Vec2(5, 5), Vec2(195, 5));  // walls: no wrap
	TCHECK(Near(dw.x, 190));
}

static void TestPhaseOrder()
{
	Vector<String> log;
	gLog = &log;
	World w(200, 200);
	w.Add(One<WorldEntity>(new Recorder("A")));
	w.Add(One<WorldEntity>(new Recorder("B")));
	w.Step();
	TCHECK(log.GetCount() == 8);
	// all updates before any sense, all senses before any process, and so on
	TCHECK(log[0] == "A.update" && log[1] == "B.update");
	TCHECK(log[2] == "A.sense" && log[3] == "B.sense");
	TCHECK(log[4] == "A.process" && log[5] == "B.process");
	TCHECK(log[6] == "A.execute" && log[7] == "B.execute");
	TCHECK(w.GetStep() == 1);
	gLog = nullptr;
}

static void TestMovementAndRemoval()
{
	World w(200, 200);
	One<Mover> m(new Mover);
	m->position = Vec2(199, 100);
	m->velocity = Vec2(2, 0);
	w.Add(pick(m));              // wraps on a torus: 201 -> 1
	w.Add(One<WorldEntity>(new Reaper));
	TCHECK(w.GetCount() == 2);
	w.Step();
	TCHECK(w.GetCount() == 1);   // the reaper died in sense and was removed
	TCHECK(Near(w.At(0).position.x, 1));
}

static void TestDeterminism()
{
	SimRandom a(42), b(42), c(43);
	bool same = true;
	bool differ = false;
	for(int i = 0; i < 1000; i++) {
		double x = a.Uniform(), y = b.Uniform(), z = c.Uniform();
		if(x != y) same = false;
		if(x != z) differ = true;
		TCHECK(x >= 0 && x < 1);
	}
	TCHECK(same);
	TCHECK(differ);
}

// Physics: overlapping circles are pushed apart by inverse weight, a stationary body
// does not move, and each body lists the other as a contact.
static void TestPhysics()
{
	World w(200, 200, 1);
	w.SetWalls(true);
	One<WorldEntity> light = One<WorldEntity>(new WorldEntity);
	light->position = Vec2(50, 50);
	light->radius = 5;
	light->weight = 1;
	One<WorldEntity> heavy = One<WorldEntity>(new WorldEntity);
	heavy->position = Vec2(58, 50);
	heavy->radius = 5;
	heavy->weight = 3;
	One<WorldEntity> wall = One<WorldEntity>(new WorldEntity);
	wall->position = Vec2(100, 100);
	wall->radius = 5;
	wall->stationary = true;
	One<WorldEntity> pebble = One<WorldEntity>(new WorldEntity);
	pebble->position = Vec2(106, 100);
	pebble->radius = 5;
	pebble->stationary = true;
	int l = w.Add(pick(light)), h = w.Add(pick(heavy));
	int s = w.Add(pick(wall)), p = w.Add(pick(pebble));

	w.ResolveCollisions();
	WorldEntity* a = w.Find(l);
	WorldEntity* b = w.Find(h);
	double gap = w.Delta(a->position, b->position).x;
	TCHECK(gap >= 9.999 && gap <= 10.001);          // circles now just touch
	// The light body moves 3/4 of the overlap, the heavy one 1/4.
	TCHECK(std::fabs(a->position.x - (50 - 0.75 * 2)) < 1e-9);
	TCHECK(std::fabs(b->position.x - (58 + 0.25 * 2)) < 1e-9);
	TCHECK(a->contacts.GetCount() == 1 && a->contacts[0] == h);
	TCHECK(b->contacts.GetCount() == 1 && b->contacts[0] == l);

	WorldEntity* sw = w.Find(s);
	WorldEntity* sp = w.Find(p);
	TCHECK(sw->position.x == 100 && sp->position.x == 106);   // stationary: not pushed
	TCHECK(sw->contacts.GetCount() == 1 && sw->contacts[0] == p);
	TCHECK(sp->contacts.GetCount() == 1 && sp->contacts[0] == s);
}

CONSOLE_APP_MAIN
{
	TestAngles();
	TestBoundaries();
	TestPhaseOrder();
	TestMovementAndRemoval();
	TestDeterminism();
	TestPhysics();
	if(failures) {
		Cerr() << failures << " check(s) failed\n";
		SetExitCode(1);
		return;
	}
	Cout() << "SimaCheckWorld: all checks passed\n";
}

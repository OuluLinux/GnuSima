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

CONSOLE_APP_MAIN
{
	TestAngles();
	TestBoundaries();
	TestPhaseOrder();
	TestMovementAndRemoval();
	TestDeterminism();
	if(failures) {
		Cerr() << failures << " check(s) failed\n";
		SetExitCode(1);
		return;
	}
	Cout() << "SimaCheckWorld: all checks passed\n";
}

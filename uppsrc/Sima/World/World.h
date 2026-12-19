#ifndef _Sima_World_World_h_
#define _Sima_World_World_h_

#include <Core/Core.h>

// Sima::World — 2D field, entities and the step scheduler.
// Spec: docs/reference/07-simulator-platform.md sections 1, 2.2 and 4.
// Coordinates: origin top-left, x right, y down; angles in radians, 0 = right,
// pi/2 = down (clockwise on screen). Default field 200x200.
//
// Boundary: the wiki describes a torus; the screenshots show brick walls
// (scenario key worldboundarywalls). Here walls clamp positions at the edge and
// a torus wraps them. Walls win when both are set (the walls hide the wrap-around).

namespace Sima {

using namespace Upp;

const double Pi2 = 6.283185307179586;

double NormalizeAngle(double a);  // into [0, 2*pi)

struct Vec2 : Moveable<Vec2> {
	double x = 0, y = 0;
	Vec2() {}
	Vec2(double x, double y) : x(x), y(y) {}
	Vec2 operator+(const Vec2& o) const { return Vec2(x + o.x, y + o.y); }
	Vec2 operator-(const Vec2& o) const { return Vec2(x - o.x, y - o.y); }
	Vec2 operator*(double k) const { return Vec2(x * k, y * k); }
};

class World;

// Base of every object in the field. The scheduler calls the four phases on
// every living entity, finishing one phase for all entities before the next
// (docs 07 section 4). Subclasses override the phases they need.
class WorldEntity {
public:
	WorldEntity() {}
	virtual ~WorldEntity() {}

	virtual void Update(World&) {}    // internal state: grow, digest, internal systems
	virtual void Sense(World&) {}     // sensors read the world
	virtual void Process(World&) {}   // control: the decision unit runs
	virtual void Execute(World&) {}   // actions change the world

	int id = -1;
	String type;                      // entity type key, e.g. ARSIN, CAKE (docs 07 section 2.4)
	Vec2 position;
	double angle = 0;
	double radius = 5;
	double weight = 1;
	bool alive = true;
	bool stationary = false;          // infinite mass: never pushed (docs 07 section 2.2)
	Vector<int> contacts;             // ids touching this entity after the last physics pass
};

// Deterministic generator (xorshift64*). The same seed gives the same run.
class SimRandom {
public:
	explicit SimRandom(uint64 seed = 1) : state(seed ? seed : 1) {}
	uint64 Next();
	double Uniform();                 // [0, 1)
	double Uniform(double lo, double hi);
private:
	uint64 state;
};

class World {
public:
	World(double width = 200, double height = 200, uint64 seed = 1);

	double GetWidth() const { return width; }
	double GetHeight() const { return height; }
	bool GetWalls() const { return walls; }
	bool GetTorus() const { return !walls; }
	void SetWalls(bool on) { walls = on; }
	SimRandom& Rng() { return rng; }
	int GetStep() const { return step; }

	// Takes ownership. Returns the assigned id.
	int Add(One<WorldEntity> e);
	WorldEntity* Find(int id);
	int GetCount() const { return entities.GetCount(); }
	WorldEntity& At(int i) { return *entities[i]; }

	// Applies the boundary rule to a position.
	Vec2 Confine(Vec2 p) const;
	// Shortest vector from a to b on the torus (or plain difference with walls).
	Vec2 Delta(const Vec2& from, const Vec2& to) const;

	// Circle contacts (design, docs 07 section 1 "MasonPhysics" is not documented): an
	// overlap is split between the two bodies by inverse weight; stationary bodies do
	// not move. Fills WorldEntity::contacts. Runs after execute in Step().
	void ResolveCollisions();

	// One step: update, sense, process, execute, physics, then dead entities are removed.
	void Step();

private:
	double width, height;
	bool walls = false;
	SimRandom rng;
	int step = 0;
	int nextId = 1;
	Vector<One<WorldEntity>> entities;
};

}

#endif

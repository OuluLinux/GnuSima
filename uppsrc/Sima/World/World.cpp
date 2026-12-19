#include "World.h"

#include <cmath>
#include <algorithm>

namespace Sima {

double NormalizeAngle(double a)
{
	a = std::fmod(a, Pi2);
	if(a < 0) a += Pi2;
	return a;
}

uint64 SimRandom::Next()
{
	state ^= state >> 12;
	state ^= state << 25;
	state ^= state >> 27;
	return state * 2685821657736338717ULL;
}

double SimRandom::Uniform()
{
	return (Next() >> 11) * (1.0 / 9007199254740992.0);
}

double SimRandom::Uniform(double lo, double hi)
{
	return lo + (hi - lo) * Uniform();
}

World::World(double width, double height, uint64 seed)
	: width(width), height(height), rng(seed)
{
}

int World::Add(One<WorldEntity> e)
{
	e->id = nextId++;
	int id = e->id;
	entities.Add(pick(e));
	return id;
}

WorldEntity* World::Find(int id)
{
	for(int i = 0; i < entities.GetCount(); i++)
		if(entities[i]->id == id) return entities[i].Get();
	return nullptr;
}

Vec2 World::Confine(Vec2 p) const
{
	if(walls) {
		p.x = std::min(std::max(p.x, 0.0), width);
		p.y = std::min(std::max(p.y, 0.0), height);
		return p;
	}
	p.x = std::fmod(p.x, width);
	if(p.x < 0) p.x += width;
	p.y = std::fmod(p.y, height);
	if(p.y < 0) p.y += height;
	return p;
}

static double ShortestAxis(double d, double size)
{
	if(d > size / 2) d -= size;
	else if(d < -size / 2) d += size;
	return d;
}

Vec2 World::Delta(const Vec2& from, const Vec2& to) const
{
	Vec2 d = to - from;
	if(walls) return d;
	return Vec2(ShortestAxis(d.x, width), ShortestAxis(d.y, height));
}

void World::ResolveCollisions()
{
	int n = entities.GetCount();
	for(int i = 0; i < n; i++) entities[i]->contacts.Clear();
	for(int i = 0; i < n; i++) {
		for(int j = i + 1; j < n; j++) {
			WorldEntity& a = *entities[i];
			WorldEntity& b = *entities[j];
			if(!a.alive || !b.alive) continue;
			Vec2 d = Delta(a.position, b.position);      // from a to b
			double dist = std::sqrt(d.x * d.x + d.y * d.y);
			double overlap = a.radius + b.radius - dist;
			if(overlap <= 0) continue;
			a.contacts.Add(b.id);
			b.contacts.Add(a.id);
			Vec2 dir = dist > 1e-9 ? d * (1.0 / dist) : Vec2(1, 0);
			double ia = a.stationary ? 0 : 1.0 / std::max(a.weight, 1e-6);
			double ib = b.stationary ? 0 : 1.0 / std::max(b.weight, 1e-6);
			double sum = ia + ib;
			if(sum <= 0) continue;
			a.position = a.position - dir * (overlap * ia / sum);
			b.position = b.position + dir * (overlap * ib / sum);
		}
	}
}

void World::Step()
{
	for(int phase = 0; phase < 4; phase++) {
		for(int i = 0; i < entities.GetCount(); i++) {
			WorldEntity& e = *entities[i];
			if(!e.alive) continue;
			switch(phase) {
			case 0: e.Update(*this); break;
			case 1: e.Sense(*this); break;
			case 2: e.Process(*this); break;
			case 3: e.Execute(*this); break;
			}
		}
	}
	ResolveCollisions();
	for(int i = entities.GetCount() - 1; i >= 0; i--)
		if(!entities[i]->alive)
			entities.Remove(i);
	for(int i = 0; i < entities.GetCount(); i++)
		entities[i]->position = Confine(entities[i]->position);
	step++;
}

}

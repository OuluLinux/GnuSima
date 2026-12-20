#include "SimDriver.h"

namespace GnuSima {

using namespace Upp;

static const int TickMs = 40;     // pause between batches of Skip steps (wall clock)
static const int ChunkSteps = 8;  // steps per lock; keeps paint waits to a few milliseconds

// Builds a world from the scenario file. Touches no shared state, so it may run on a worker.
static bool BuildWorld(const String& root, const String& file, One<Sima::World>& out,
                       Vector<String>& warnings, String& error)
{
	Sima::Scenario s;
	Sima::BuildOptions options;
	options.root = root;
	if(!Sima::LoadScenarioFile(file, options, s, error))
		return false;
	One<Sima::World> built = MakeOne<Sima::World>(s.fieldWidth, s.fieldHeight, 1);
	built->SetWalls(s.walls);
	warnings.Clear();
	if(!Sima::BuildScenario(s, *built, options, warnings, error))
		return false;
	out = pick(built);
	return true;
}

SimDriver::SimDriver(const String& root_, const String& file_)
	: root(root_), file(file_)
{
}

SimDriver::~SimDriver()
{
	Retire();
}

// Stops the worker and waits until it has left the driver, so no posted callback or
// worker touches a destroyed object. Workers stop within one chunk.
void SimDriver::Retire()
{
	{
		Mutex::Lock __(mtx);
		running = false;
		runGen++;
	}
	for(;;) {
		{
			Mutex::Lock __(mtx);
			if(workers == 0) break;
		}
		Sleep(1);
	}
	KillTimeCallback(this);
}

bool SimDriver::Load(String& error)
{
	One<Sima::World> built;
	Vector<String> w;
	if(!BuildWorld(root, file, built, w, error))
		return false;
	{
		Mutex::Lock __(mtx);
		world = pick(built);
		warnings = pick(w);
		running = false;
		runGen++;
	}
	Notify();
	return true;
}

Vector<String> SimDriver::GetWarnings()
{
	Mutex::Lock __(mtx);
	return clone(warnings);
}

Vector<SimDriver::EntityRow> SimDriver::Entities()
{
	Mutex::Lock __(mtx);
	Vector<EntityRow> rows;
	if(!world) return rows;
	for(int i = 0; i < world->GetCount(); i++) {
		Sima::WorldEntity& e = world->At(i);
		EntityRow& r = rows.Add();
		r.id = e.id;
		r.type = e.type;
		r.x = e.position.x;
		r.y = e.position.y;
	}
	return rows;
}

int SimDriver::GetStep()
{
	Mutex::Lock __(mtx);
	return world ? world->GetStep() : 0;
}

int SimDriver::GetFieldWidth()
{
	Mutex::Lock __(mtx);
	return world ? world->GetWidth() : 0;
}

int SimDriver::GetFieldHeight()
{
	Mutex::Lock __(mtx);
	return world ? world->GetHeight() : 0;
}

bool SimDriver::GetWalls()
{
	Mutex::Lock __(mtx);
	return world && world->GetWalls();
}

bool SimDriver::IsRunning()
{
	Mutex::Lock __(mtx);
	return running;
}

bool SimDriver::IsLoading()
{
	Mutex::Lock __(mtx);
	return loading;
}

int SimDriver::GetSkip()
{
	Mutex::Lock __(mtx);
	return skip;
}

void SimDriver::SetSkip(int n)
{
	Mutex::Lock __(mtx);
	skip = n < 1 ? 1 : n;
}

void SimDriver::Notify()
{
	// One notification at a time: a burst of worker ticks posts a single callback.
	{
		Mutex::Lock __(mtx);
		if(notifyPending) return;
		notifyPending = true;
	}
	PostCallback([=] {
		{
			Mutex::Lock __(mtx);
			notifyPending = false;
		}
		WhenChanged();
	}, this);
}

void SimDriver::Step(int n)
{
	{
		Mutex::Lock __(mtx);
		if(!world) return;
		for(int i = 0; i < n; i++)
			world->Step();
	}
	Notify();
}

void SimDriver::Play()
{
	int gen;
	{
		Mutex::Lock __(mtx);
		if(running || !world || loading) return;
		running = true;
		gen = ++runGen;
		workers++;
	}
	Thread::Start([=] { Work(gen); });
	Notify();
}

void SimDriver::Pause()
{
	{
		Mutex::Lock __(mtx);
		running = false;
	}
	Notify();
}

// Runs on a worker thread until the run is paused or superseded.
void SimDriver::Work(int gen)
{
	for(;;) {
		int todo;
		{
			Mutex::Lock __(mtx);
			todo = skip;
		}
		bool go = true;
		while(todo > 0 && go) {
			int c = todo < ChunkSteps ? todo : ChunkSteps;
			{
				Mutex::Lock __(mtx);
				if(!running || runGen != gen || !world) {
					go = false;
					break;
				}
				for(int i = 0; i < c; i++)
					world->Step();
			}
			todo -= c;
		}
		if(!go) break;
		Notify();
		Sleep(TickMs);
	}
	Mutex::Lock __(mtx);
	workers--;
}

void SimDriver::RestartAsync(Function<void(const String& error)> done)
{
	{
		Mutex::Lock __(mtx);
		if(loading) return;
		running = false;
		runGen++;
		loading = true;
		workers++;
	}
	Notify();
	Thread::Start([=] {
		One<Sima::World> built;
		Vector<String> w;
		String error;
		bool ok = BuildWorld(root, file, built, w, error);
		{
			Mutex::Lock __(mtx);
			if(ok) {
				world = pick(built);
				warnings = pick(w);
			}
			loading = false;
		}
		// Post before leaving the worker count, so Retire cannot kill the callback too early.
		PostCallback([=] {
			Notify();
			if(done) done(ok ? String() : error);
		}, this);
		Mutex::Lock __(mtx);
		workers--;
	});
}

}

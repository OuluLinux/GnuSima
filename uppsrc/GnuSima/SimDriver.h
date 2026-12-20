#ifndef _GnuSima_SimDriver_h_
#define _GnuSima_SimDriver_h_

#include <CtrlLib/CtrlLib.h>
#include <Sima/Scenario/Scenario.h>
#include <Sima/World/World.h>

// The simulation shared by the simulator windows (docs/reference/08-gui-reference.md
// section 4). It owns the world built from one scenario file, the step counter, the
// play/pause state and the Skip value.
//
// Threading: the GUI thread never steps the world for more than one short chunk.
// Play runs the steps on a worker thread, in chunks of a few steps under Mtx(), and
// posts the change notification back with PostCallback. Restart builds the new world on
// a worker thread and swaps it in under Mtx(). Anything that reads the world from the
// GUI thread (painting, the step label) takes Mtx() for the duration of the read.

namespace GnuSima {

using namespace Upp;

class SimDriver {
public:
	// root: the directory that holds config/; file: the scenario file to build.
	SimDriver(const String& root, const String& file);
	~SimDriver();

	// Builds the world from the scenario file on the calling thread (startup only).
	// Returns false with the reason in error.
	bool Load(String& error);

	// Lock held by any code that reads the world from the GUI thread.
	Mutex& Mtx() { return mtx; }
	// Caller must hold Mtx() and have checked HasWorld().
	Sima::World& World() { return *world; }
	bool HasWorld() { return !world.IsEmpty(); }
	// Warnings from the last successful build (unimplemented scenario keys and the like).
	Vector<String> GetWarnings();

	// One row per entity of the world, copied under the lock for the Inspectors tab.
	struct EntityRow : Moveable<EntityRow> {
		int id = -1;
		String type;
		double x = 0, y = 0;
	};
	Vector<EntityRow> Entities();
	const String& GetFile() const { return file; }

	int GetStep();
	int GetFieldWidth();
	int GetFieldHeight();
	bool GetWalls();

	bool IsRunning();
	bool IsLoading();

	int GetSkip();
	void SetSkip(int n);

	// Starts the simulation on a worker thread; Pause stops it after the current chunk.
	void Play();
	void Pause();

	// Advances the world n steps on the calling thread. Only for single steps (n is small).
	void Step(int n = 1);

	// Rebuilds the world from the file on a worker thread, pauses at step 0 and calls done
	// on the GUI thread with an empty error on success.
	void RestartAsync(Function<void(const String& error)> done);

	// Signalled on the GUI thread after every change the windows must show.
	Event<> WhenChanged;

private:
	void Work(int gen);
	void Notify();
	void Retire();

	String root, file;
	Mutex mtx;
	One<Sima::World> world;
	Vector<String> warnings;
	bool running = false;
	bool loading = false;
	bool notifyPending = false;
	int runGen = 0;
	int workers = 0;
	int skip = 1;
};

}

#endif

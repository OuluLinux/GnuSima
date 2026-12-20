#ifndef _GnuSima_SimDriver_h_
#define _GnuSima_SimDriver_h_

#include <CtrlLib/CtrlLib.h>
#include <Sima/Scenario/Scenario.h>
#include <Sima/World/World.h>

// The simulation shared by the simulator windows (docs/reference/08-gui-reference.md
// section 4). It owns the world built from one scenario file, the step counter, the
// play/pause state and the Skip value. Restart rebuilds the world from the file.

namespace GnuSima {

using namespace Upp;

class SimDriver {
public:
	// root: the directory that holds config/; file: the scenario file to build.
	SimDriver(const String& root, const String& file);

	// Builds the world from the scenario file. Returns false with the reason in error.
	bool Load(String& error);

	Sima::World& World() { return *world; }
	// Warnings from the last successful Load (unimplemented scenario keys and the like).
	const Vector<String>& GetWarnings() const { return warnings; }
	const String& GetFile() const { return file; }
	int GetStep() const { return world ? world->GetStep() : 0; }

	bool IsRunning() const { return running; }
	void SetRunning(bool on) { running = on; WhenChanged(); }

	int GetSkip() const { return skip; }
	void SetSkip(int n) { skip = n < 1 ? 1 : n; }

	// Advances the world n steps. Changed is signalled once at the end.
	void Step(int n = 1);

	// Rebuilds the world from the scenario file and pauses at step 0.
	bool Restart(String& error);

	// Signalled after every change the windows must show.
	Event<> WhenChanged;

private:
	String root, file;
	One<Sima::World> world;
	bool running = false;
	int skip = 1;
	Vector<String> warnings;
};

}

#endif

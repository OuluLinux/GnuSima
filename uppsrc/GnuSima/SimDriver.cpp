#include "SimDriver.h"

namespace GnuSima {

using namespace Upp;

SimDriver::SimDriver(const String& root_, const String& file_)
	: root(root_), file(file_)
{
}

bool SimDriver::Load(String& error)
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
	world = pick(built);
	running = false;
	WhenChanged();
	return true;
}

void SimDriver::Step(int n)
{
	if(!world) return;
	for(int i = 0; i < n; i++)
		world->Step();
	WhenChanged();
}

bool SimDriver::Restart(String& error)
{
	return Load(error);  // Load pauses and signals the change
}

}

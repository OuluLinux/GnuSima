#ifndef _Sima_Scenario_Scenario_h_
#define _Sima_Scenario_Scenario_h_

#include <Core/Core.h>
#include <Sima/Props/Props.h>
#include <Sima/World/World.h>

// Sima::Scenario — scenario loader and entity factory (docs 07 section 5.1,
// SIMPLE_PROPERTY_LOADER version 3). Keys and their meaning are from the docs;
// the memory key (memory.file) and the default file locations are design.

namespace Sima {

using namespace Upp;

struct GroupPosition : Moveable<GroupPosition> {
	double x = 0, y = 0, angle = 0;
};

// One entity group (entitygroups.<n>.*).
struct EntityGroup : Moveable<EntityGroup> {
	String entityType;                    // groupentitytype
	String duType;                        // groupdecisionunittype (PA, REMOTE, DUMB, REACTIVE)
	int numEntities = 0;                  // numentities
	bool listPositions = false;           // positions.positiontype = LIST (else RANDOM)
	Vector<GroupPosition> positions;      // positions.<k>.pos_x / pos_y / pos_angle
	VectorMap<String, String> entityOverrides;   // overwriteentitydefaults.<key>
	Vector<String> entityRemovals;               // removeentitydefaults.<key>
	VectorMap<String, String> duOverrides;       // overwritedecisionunitdefaults.<key>
	Vector<String> duRemovals;                   // removedecisionunitdefaults.<key>
};

struct Scenario {
	String title, shortDescription, description, image;
	double fieldWidth = 200, fieldHeight = 200;
	bool walls = false;                   // worldboundarywalls
	bool useDefaults = true;              // usedefaults
	String memoryFile;                    // memory.file (design; empty = default memory)
	String bodyFile;                      // body.personality.parameter.file (docs 07 section 5.1)
	Vector<EntityGroup> groups;
};

// Parses scenario text. Checks the mandatory keys and the loader type and version.
bool ParseScenario(const String& text, Scenario& s, String& error);

// Options for building a scenario in a world.
struct BuildOptions : Moveable<BuildOptions> {
	String root;                          // directory for relative paths (default: current directory)
	String duOverride;                    // replaces the DU type of every animate entity (e.g. REACTIVE)
	String memoryOverride;                // replaces the memory file
};

// Creates the entities of the scenario in w. w must have the scenario's field size and
// walls. Positions are drawn from w's generator where RANDOM is set, so a seed fixes them.
// warnings lists keys that were read but are not implemented.
bool BuildScenario(const Scenario& s, World& w, const BuildOptions& o, Vector<String>& warnings, String& error);

// Reads a scenario file, resolving the path against o.root when it is relative.
bool LoadScenarioFile(const String& path, const BuildOptions& o, Scenario& s, String& error);

String ResolvePath(const String& root, const String& path);

// One scenario file as the selector lists it (docs 08 section 2). A file that does not
// parse is listed with ok = false and its error, so it is never silently dropped.
struct ScenarioEntry : Moveable<ScenarioEntry> {
	String file;                          // path as found (dir joined with the file name)
	String title, shortDescription, description, image;
	double fieldWidth = 0, fieldHeight = 0;
	bool ok = false;
	String error;
};

// All *.properties files of dir, sorted by file name. The documented list order is
// not alphabetical (08 section 2 [I]); the sorted order here is a design choice.
Vector<ScenarioEntry> ListScenarios(const String& dir);

// Where a scenario's image lives: <root>/config/images/<image> (08 section 2 [E]).
String ScenarioImagePath(const String& root, const String& image);

}

#endif

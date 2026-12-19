#ifndef _Sima_Data_Data_h_
#define _Sima_Data_Data_h_

#include <Core/Core.h>

// Sima::Data — primary and secondary data structures (TP, TPM, DM, WP, WPM)
// and their associations. Spec: docs/reference/05-data-structures-and-memory.md
// (sections 1 and 2). Names and string values follow the observed runtime
// formats; where the docs differ, the paper design (section 1) is used and the
// difference is noted in the docs.

namespace Sima {

using namespace Upp;

enum class DataType : int { ThingPresentation, ThingPresentationMesh, DriveMesh, WordPresentation, WordPresentationMesh };

// Drive-mesh fields, values as printed in the runtime (Textinspector.png).
enum class DComponent : int { Undefined, Aggressive, Libidinous };
enum class PartialDrive : int { Undefined, Oral, Anal, Genital, Phallic };
enum class Organ : int { None, Stomach, Stamina, Rectum, Libido };
enum class Orifice : int { None, OralMucosa, Trachea, RectalMucosa };

const char* DataTypeName(DataType t);
const char* DComponentName(DComponent c);
const char* PartialDriveName(PartialDrive p);
const char* OrganName(Organ o);
const char* OrificeName(Orifice o);

// An association of a data structure to another one (PP: undirected, SP: directed).
struct Association : Moveable<Association> {
	int target = -1;                        // data structure id, -1 = none
	DataType targetType = DataType::ThingPresentation;
	String type;                            // e.g. IMAGE, hasNext, hasSuper, predicate
	String identifier;                      // e.g. image name
	double weight = 1.0;
	bool directed = false;                  // SP associations are directed
};

// One data structure. Which fields apply depends on type:
// TP/WP/TPM use content; DM uses qoa, component, partial, organ and orifice.
struct DataStructure : Moveable<DataStructure> {
	int id = -1;
	DataType type = DataType::ThingPresentation;
	String content;
	double qoa = 0;                         // DM only, 0..1
	DComponent component = DComponent::Undefined;
	PartialDrive partial = PartialDrive::Undefined;
	Organ organ = Organ::None;
	Orifice orifice = Orifice::None;
	bool phantasy = false;                  // PHANTASYFLAG
	Vector<Association> associations;
};

// Runtime display string (docs 05 section 2.1). Drive meshes print like
// "|DM::QoA=0.32772:DComponent=AGGRESSIVE:PartialID=UNDEFINED:Organ=STOMACH:Orifice=ORAL_MUCOSA";
// other types print "::<TYPE>::<id>:PHANTASYFLAG:<TRUE|FALSE>".
String DataStructureDisplay(const DataStructure& d);

// Basic emotion: four scalars in 0..1 (paper section 6.2 of the concept document).
struct BasicEmotion : Moveable<BasicEmotion> {
	double aggregateQoa = 0;                // aggregation of all QoA
	double pleasure = 0;                    // current pleasure
	double libidinousQoa = 0;               // aggregated libidinous QoA
	double aggressiveQoa = 0;               // aggregated aggressive QoA
};

class DataStructureStore {
public:
	// Stores ds. A negative id is replaced by a new one. Returns the id used.
	int Add(DataStructure ds);
	const DataStructure* Find(int id) const;
	DataStructure* Find(int id);
	bool Remove(int id);
	// Removes the structure and every association that points at it, on any structure.
	// Use it when an object is gone from the world (e.g. eaten): no dangling links remain.
	bool Forget(int id);
	int GetCount() const { return items.GetCount(); }
	Vector<int> Ids() const;

	// Adds an association from -> to. Undirected links are stored on both ends.
	// Returns false if an id does not exist.
	bool Link(int from, int to, const String& type, const String& identifier, double weight, bool directed);

	// Returns one message per broken rule: TPM without associations, DM qoa outside
	// 0..1 or without component/organ, associations to missing ids.
	Vector<String> Validate() const;

	String ToJson() const;
	bool FromJson(const String& json);

private:
	VectorMap<int, DataStructure> items;
	int nextId = 1;
};

}

#endif

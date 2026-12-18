#ifndef _Sima_Props_Props_h_
#define _Sima_Props_Props_h_

#include <Core/Core.h>

// Sima::Props — .properties files used by the simulator.
// Spec: docs/reference/07-simulator-platform.md (scenario files, personality
// parameter files, body parameter files).

namespace Sima {

using namespace Upp;

// Java-style .properties document: "key=value" or "key:value", '#' or '!'
// comment lines, backslash escapes (\t \n \r \f \uXXXX) and line continuation
// with a trailing backslash. Later duplicates override earlier ones. Entries
// keep their file order, so Save() writes them back in the same order.
class Properties : public Moveable<Properties> {
public:
	bool Load(const String& text);
	bool LoadFile(const String& path);
	String Save() const;
	bool SaveFile(const String& path) const;

	bool   Has(const String& key) const;
	String GetString(const String& key, const String& def = String()) const;
	double GetDouble(const String& key, double def) const;
	int    GetInt(const String& key, int def) const;
	bool   GetBool(const String& key, bool def) const;  // true/false, yes/no, 1/0 (any case)

	void Set(const String& key, const String& value);
	void Remove(const String& key);
	// Keys that start with prefix, in file order.
	Vector<String> Keys(const String& prefix = String()) const;
	// Copies every entry of other into this; other wins on conflicts.
	void Merge(const Properties& other);

	int GetCount() const { return map.GetCount(); }

private:
	VectorMap<String, String> map;
};

// One personality parameter: "F<module>.<NAME>.value" plus its
// "F<module>.<NAME>.description" (docs 07, "Personality parameters").
struct PersonalityParameter : Moveable<PersonalityParameter> {
	String module;       // e.g. "F07"
	String name;         // e.g. "SUPER_EGO_STRENGTH"
	String value;        // raw text, as in the file
	String description;  // may be empty
};

class PersonalityParameters {
public:
	// Parses a key of the form F<digits>.<NAME>.value or F<digits>.<NAME>.description.
	// field is set to "value" or "description".
	static bool ParseKey(const String& key, String& module, String& name, String& field);

	// Reads all personality parameters in file order. Entries without a matching
	// value (description only) are ignored.
	static PersonalityParameters FromProperties(const Properties& props);
	Properties ToProperties() const;

	const PersonalityParameter* Find(const String& module, const String& name) const;
	double GetDouble(const String& module, const String& name, double def) const;
	void Set(const String& module, const String& name, const String& value, const String& description = String());

	int GetCount() const { return items.GetCount(); }
	const PersonalityParameter& operator[](int i) const { return items[i]; }

private:
	Vector<PersonalityParameter> items;
};

}

#endif

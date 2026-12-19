#ifndef _Sima_Memory_Memory_h_
#define _Sima_Memory_Memory_h_

#include <Core/Core.h>
#include <Sima/Data/Data.h>

// Sima::Memory — long-term memory, short-term memory, environmental image and
// cyclic stores DT1..DT3. Spec: docs/reference/05-data-structures-and-memory.md
// (sections 3 and 4). Where the docs give no rule, the rule used here is marked
// "design" on the method and must be revisited when the thesis rules are known.

namespace Sima {

using namespace Upp;

struct ScoredId : Moveable<ScoredId> {
	int id = -1;
	double score = 0;
};

// Long-term memory: never forgotten (docs 05 section 3). Backed by a
// DataStructureStore, saved as JSON (the memory format is new; Protege is not used).
class LongTermMemory {
public:
	DataStructureStore& Store() { return store; }
	const DataStructureStore& Store() const { return store; }

	bool LoadFile(const String& path);
	bool SaveFile(const String& path) const;

	// Exact content match of one type. Corresponds to searchExactEntity* in section 4.
	Vector<int> FindByContent(DataType type, const String& content) const;

	// Structures of one type whose content contains each term (case-insensitive).
	// Score = matched terms / all terms. Results at or above threshold, best first.
	// Corresponds to searchMesh in section 4. Design: the thesis match value
	// (section 1.5.3) is unknown, so term containment is used.
	Vector<ScoredId> FindSimilar(DataType type, const Vector<String>& terms, double threshold) const;

	// Spread activation from seed (executePsychicSpreadActivation, section 4).
	// Energy goes to the seed; from a node with energy e, each association with
	// weight w passes e * w * decay to its target, and propagation stops when the
	// energy drops below minEnergy. Each node is activated once per call.
	// Design: the paper's recursion (continue while energy > 0) is written as a
	// queue; decay and minEnergy are not documented, so they are parameters.
	VectorMap<int, double> SpreadActivation(int seed, double energy, double decay = 0.5, double minEnergy = 0.01) const;

private:
	DataStructureStore store;
};

// Short-term memory (docs 05 section 3.2). F21 increments the time by one per cycle.
class ShortTermMemory {
public:
	void Tick() { time++; }
	int  GetTime() const { return time; }
	void Remember(int id);
	// Ids remembered within maxAge cycles. The paper gives about 3 s and calls the value arbitrary.
	Vector<int> Recent(int maxAge = 3) const;
	void Forget(int maxAge = 3);

private:
	int time = 0;
	VectorMap<int, int> rememberedAt;   // id -> time
};

// Environmental image: the ids the agent perceives now (feeds F51, F52, F53).
class EnvironmentalImage {
public:
	void Set(const Vector<int>& ids) { current.Clear(); for(int id : ids) current.Add(id); }
	const Vector<int>& Get() const { return current; }
private:
	Vector<int> current;
};

// One cyclic store (DT1 libido buffer, DT2 repressed content, DT3 psychic
// intensity storage, docs 05 section 3.1). Each module has a reserved area.
class CyclicStore {
public:
	explicit CyclicStore(const String& name = String()) : name(name) {}

	const String& GetName() const { return name; }
	void Reserve(const String& module);
	// Adds amount to the module's area; returns the amount stored.
	double Deposit(const String& module, double amount);
	// Takes up to amount from the module's area; returns the amount taken.
	double Withdraw(const String& module, double amount);
	double Available(const String& module) const;
	double Total() const;
	// Takes up to amount, like Withdraw, and counts it as this cycle's use of the module.
	double Use(const String& module, double amount);
	// Average use of the last five cycles. Returns def when the module has no history.
	double Demand(const String& module, double def = 1.0) const;
	// Ends the cycle: stores each module's use in its history and clears the counters.
	void EndCycle();
	// Neutralized intensity is redistributed after each cycle (docs 05 section 3.1).
	// Design: the total is split equally among the reserved areas. The sum is preserved.
	void Redistribute();

private:
	String name;
	VectorMap<String, double> areas;
	VectorMap<String, double> usedThisCycle;
	VectorMap<String, Vector<double>> history;
};

}

#endif

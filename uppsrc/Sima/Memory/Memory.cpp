#include "Memory.h"

namespace Sima {

bool LongTermMemory::LoadFile(const String& path)
{
	String json = Upp::LoadFile(path);
	if(IsNull(json)) return false;
	return store.FromJson(json);
}

bool LongTermMemory::SaveFile(const String& path) const
{
	return Upp::SaveFile(path, store.ToJson());
}

Vector<int> LongTermMemory::FindByContent(DataType type, const String& content) const
{
	Vector<int> r;
	for(int id : store.Ids()) {
		const DataStructure* d = store.Find(id);
		if(d->type == type && d->content == content)
			r.Add(id);
	}
	return r;
}

Vector<ScoredId> LongTermMemory::FindSimilar(DataType type, const Vector<String>& terms, double threshold) const
{
	Vector<ScoredId> r;
	if(terms.IsEmpty()) return r;
	Vector<String> lower;
	for(const String& t : terms) lower.Add(ToLower(t));
	for(int id : store.Ids()) {
		const DataStructure* d = store.Find(id);
		if(d->type != type) continue;
		String content = ToLower(d->content);
		int matched = 0;
		for(const String& t : lower)
			if(content.Find(t) >= 0) matched++;
		double score = double(matched) / lower.GetCount();
		if(score > 0 && score >= threshold) {
			ScoredId s;
			s.id = id;
			s.score = score;
			r.Add(s);
		}
	}
	Sort(r, [](const ScoredId& a, const ScoredId& b) { return a.score > b.score; });
	return r;
}

VectorMap<int, double> LongTermMemory::SpreadActivation(int seed, double energy, double decay, double minEnergy) const
{
	struct Step : Moveable<Step> {
		Step(int id, double energy) : id(id), energy(energy) {}
		int id;
		double energy;
	};
	VectorMap<int, double> activation;
	if(energy <= 0 || !store.Find(seed)) return activation;

	Vector<Step> queue;
	queue.Add(Step(seed, energy));
	for(int qi = 0; qi < queue.GetCount(); qi++) {
		Step s = queue[qi];
		if(s.energy < minEnergy || activation.Find(s.id) >= 0) continue;
		activation.Add(s.id, s.energy);
		const DataStructure* d = store.Find(s.id);
		if(!d) continue;
		for(const Association& a : d->associations) {
			double next = s.energy * a.weight * decay;
			if(a.target >= 0 && next >= minEnergy && activation.Find(a.target) < 0)
				queue.Add(Step(a.target, next));
		}
	}
	return activation;
}

void ShortTermMemory::Remember(int id)
{
	rememberedAt.GetAdd(id) = time;
}

Vector<int> ShortTermMemory::Recent(int maxAge) const
{
	Vector<int> r;
	for(int i = 0; i < rememberedAt.GetCount(); i++)
		if(time - rememberedAt[i] <= maxAge)
			r.Add(rememberedAt.GetKey(i));
	return r;
}

void ShortTermMemory::Forget(int maxAge)
{
	for(int i = rememberedAt.GetCount() - 1; i >= 0; i--)
		if(time - rememberedAt[i] > maxAge)
			rememberedAt.Remove(i);
}

void CyclicStore::Reserve(const String& module)
{
	if(areas.Find(module) < 0)
		areas.Add(module, 0.0);
}

double CyclicStore::Deposit(const String& module, double amount)
{
	if(amount <= 0) return 0;
	Reserve(module);
	areas.Get(module) += amount;
	return amount;
}

double CyclicStore::Withdraw(const String& module, double amount)
{
	int i = areas.Find(module);
	if(i < 0 || amount <= 0) return 0;
	double taken = min(amount, areas[i]);
	areas[i] -= taken;
	return taken;
}

double CyclicStore::Available(const String& module) const
{
	int i = areas.Find(module);
	return i >= 0 ? areas[i] : 0.0;
}

double CyclicStore::Total() const
{
	double t = 0;
	for(int i = 0; i < areas.GetCount(); i++) t += areas[i];
	return t;
}

void CyclicStore::Redistribute()
{
	if(areas.IsEmpty()) return;
	double share = Total() / areas.GetCount();
	for(int i = 0; i < areas.GetCount(); i++) areas[i] = share;
}

double CyclicStore::Use(const String& module, double amount)
{
	double taken = Withdraw(module, amount);
	// Explicit initialisation: GetAdd leaves a new double uninitialised.
	int u = usedThisCycle.Find(module);
	if(u < 0) usedThisCycle.Add(module, taken);
	else usedThisCycle[u] += taken;
	return taken;
}

double CyclicStore::Demand(const String& module, double def) const
{
	int i = history.Find(module);
	if(i < 0 || history[i].IsEmpty()) return def;
	double sum = 0;
	for(double v : history[i]) sum += v;
	return sum / history[i].GetCount();
}

void CyclicStore::EndCycle()
{
	for(int i = 0; i < areas.GetCount(); i++) {
		String m = areas.GetKey(i);
		int u = usedThisCycle.Find(m);
		double used = u < 0 ? 0.0 : usedThisCycle[u];
		Vector<double>& h = history.GetAdd(m);
		h.Add(used);
		if(h.GetCount() > 5) h.Remove(0);
	}
	usedThisCycle.Clear();
}

}

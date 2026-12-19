#include <Sima/Memory/Memory.h>

using namespace Sima;

static int failures = 0;

#define TCHECK(cond) do { if(!(cond)) { failures++; Cerr() << "FAIL " << __LINE__ << ": " #cond "\n"; } } while(0)

static DataStructure Tpm(const String& content)
{
	DataStructure d;
	d.type = DataType::ThingPresentationMesh;
	d.content = content;
	return d;
}

static void TestContentSearch()
{
	LongTermMemory ltm;
	int cake = ltm.Store().Add(Tpm("CAKE"));
	ltm.Store().Add(Tpm("GREEN AGENT"));
	DataStructure wp;
	wp.type = DataType::WordPresentation;
	wp.content = "CAKE";
	ltm.Store().Add(pick(wp));
	Vector<int> hits = ltm.FindByContent(DataType::ThingPresentationMesh, "CAKE");
	TCHECK(hits.GetCount() == 1 && hits[0] == cake);
	TCHECK(ltm.FindByContent(DataType::ThingPresentationMesh, "cake").IsEmpty());
}

static void TestSimilarSearch()
{
	LongTermMemory ltm;
	ltm.Store().Add(Tpm("green agent"));
	ltm.Store().Add(Tpm("green cake"));
	ltm.Store().Add(Tpm("red ball"));
	Vector<String> terms;
	terms << "green" << "agent";
	Vector<ScoredId> r = ltm.FindSimilar(DataType::ThingPresentationMesh, terms, 0.5);
	TCHECK(r.GetCount() == 2);
	TCHECK(r[0].score == 1.0);    // "green agent" matches both terms
	TCHECK(r[1].score == 0.5);    // "green cake" matches one
	TCHECK(ltm.FindSimilar(DataType::ThingPresentationMesh, terms, 0.9).GetCount() == 1);
}

static void TestSpreadActivation()
{
	LongTermMemory ltm;
	DataStructureStore& s = ltm.Store();
	int a = s.Add(Tpm("A"));
	int b = s.Add(Tpm("B"));
	int c = s.Add(Tpm("C"));
	int far = s.Add(Tpm("FAR"));
	s.Link(a, b, "IMAGE", "", 1.0, false);
	s.Link(b, c, "IMAGE", "", 1.0, false);
	s.Link(c, far, "IMAGE", "", 0.1, false);

	VectorMap<int, double> act = ltm.SpreadActivation(a, 1.0, 0.5, 0.05);
	TCHECK(act.Find(a) >= 0 && act.Find(b) >= 0 && act.Find(c) >= 0);
	TCHECK(act.Get(a) == 1.0);
	TCHECK(act.Get(b) == 0.5);             // 1.0 * 1.0 * 0.5
	TCHECK(act.Get(c) == 0.25);            // 0.5 * 1.0 * 0.5
	TCHECK(act.Find(far) < 0);             // 0.25 * 0.1 * 0.5 < 0.05, cut off

	TCHECK(ltm.SpreadActivation(a, 0.0).IsEmpty());
	TCHECK(ltm.SpreadActivation(999, 1.0).IsEmpty());
}

static void TestSpreadActivationCycle()
{
	LongTermMemory ltm;
	DataStructureStore& s = ltm.Store();
	int a = s.Add(Tpm("A"));
	int b = s.Add(Tpm("B"));
	s.Link(a, b, "IMAGE", "", 1.0, false);   // undirected: a <-> b
	VectorMap<int, double> act = ltm.SpreadActivation(a, 1.0, 0.9, 0.01);
	TCHECK(act.GetCount() == 2);            // each node once, no infinite loop
}

static void TestShortTerm()
{
	ShortTermMemory stm;
	stm.Remember(1);
	stm.Tick();
	stm.Remember(2);
	stm.Tick();
	stm.Tick();
	stm.Tick();
	TCHECK(stm.GetTime() == 4);
	Vector<int> recent = stm.Recent(3);
	TCHECK(recent.GetCount() == 1 && recent[0] == 2);   // id 1 is 4 cycles old
	stm.Forget(3);
	TCHECK(stm.Recent(100).GetCount() == 1);
}

static void TestCyclicStore()
{
	CyclicStore dt3("DT3");
	dt3.Reserve("F07");
	dt3.Reserve("F08");
	TCHECK(dt3.Deposit("F07", 0.6) == 0.6);
	TCHECK(dt3.Deposit("F08", 0.2) == 0.2);
	TCHECK(dt3.Deposit("F07", -1) == 0);
	TCHECK(dt3.Withdraw("F07", 0.25) == 0.25);
	TCHECK(dt3.Withdraw("F08", 5) == 0.2);   // takes what is there
	TCHECK(dt3.Available("F08") == 0);
	TCHECK(dt3.Withdraw("unknown", 1) == 0);
	TCHECK(dt3.Total() > 0.349 && dt3.Total() < 0.351);
	dt3.Redistribute();
	TCHECK(dt3.Available("F07") > 0.174 && dt3.Available("F07") < 0.176);
	TCHECK(dt3.Available("F08") == dt3.Available("F07"));
	TCHECK(dt3.Total() > 0.349 && dt3.Total() < 0.351);   // sum preserved

	// Use counts as this cycle's use; the demand is the mean of the last cycles.
	CyclicStore use("DT3");
	use.Deposit("F07", 1.0);
	TCHECK(use.Demand("F07", 1.0) == 1.0);                 // no history yet: default
	TCHECK(use.Use("F07", 0.25) > 0.249 && use.Use("F07", 0.25) < 0.251);
	use.EndCycle();                                       // this cycle used 0.5
	TCHECK(use.Demand("F07", 1.0) > 0.499 && use.Demand("F07", 1.0) < 0.501);
	use.Deposit("F07", 1.0);
	use.Use("F07", 1.5);                                  // takes all 1.5 that are there
	use.EndCycle();                                       // history: 0.5, 1.5
	double d = use.Demand("F07", 0.0);
	TCHECK(d > 0.999 && d < 1.001);                        // mean of the two cycles
	TCHECK(use.Demand("F99", 0.3) == 0.3);                 // unknown module: default
}

static void TestLongTermFile()
{
	LongTermMemory ltm;
	int a = ltm.Store().Add(Tpm("persisted"));
	String path = AppendFileName(GetTempDirectory(), "simacheckmemory.json");
	TCHECK(ltm.SaveFile(path));
	LongTermMemory other;
	TCHECK(other.LoadFile(path));
	TCHECK(other.Store().Find(a) && other.Store().Find(a)->content == "persisted");
	DeleteFile(path);
	TCHECK(!other.LoadFile(path));
}

static void TestSeedMemory(const String& path)
{
	LongTermMemory ltm;
	TCHECK(ltm.LoadFile(path));
	TCHECK(ltm.Store().GetCount() == 8);
	TCHECK(ltm.Store().Validate().IsEmpty());
	TCHECK(ltm.FindByContent(DataType::ThingPresentationMesh, "SCHNITZEL").GetCount() == 1);
	// Adam reaches Bodo and the hunger drive through the seeded associations
	VectorMap<int, double> act = ltm.SpreadActivation(1, 1.0, 0.5, 0.05);
	TCHECK(act.Find(2) >= 0 && act.Find(8) >= 0);
}

CONSOLE_APP_MAIN
{
	TestContentSearch();
	TestSimilarSearch();
	TestSpreadActivation();
	TestSpreadActivationCycle();
	TestShortTerm();
	TestCyclicStore();
	TestLongTermFile();
	String seed = CommandLine().GetCount() > 0 ? String(CommandLine()[0]) : String("config/memories/uc1-seed.json");
	TestSeedMemory(seed);
	if(failures) {
		Cerr() << failures << " check(s) failed\n";
		SetExitCode(1);
		return;
	}
	Cout() << "SimaCheckMemory: all checks passed\n";
}

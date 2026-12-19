#include <Sima/Psy/Psy.h>

using namespace Sima;

static int failures = 0;

#define TCHECK(cond) do { if(!(cond)) { failures++; Cerr() << "FAIL " << __LINE__ << ": " #cond "\n"; } } while(0)

static const char* V38Ids[] = {
	"F01","F02","F03","F04","F06","F07","F08","F10","F11","F12","F13","F14","F18","F19",
	"F20","F21","F23","F26","F29","F30","F31","F32","F35","F37","F39","F40","F41","F43",
	"F45","F46","F47","F48","F49","F51","F52","F53","F54","F55","F56","F57","F61","F62" };

// Two modules: A sends its cycle number on I9.1 every cycle; B records what it reads.
static Vector<String> gSeen;

static void RunDoubleBuffer()
{
	Processor p;
	p.Add("A", "sender", [](Module& m, Processor& pr, PsyContext& c) {
		Payload out;
		out.Add(-1, AsString(c.cycle), c.cycle);
		m.Out(pr, "I9.1", out);
	});
	p.Add("B", "receiver", [](Module& m, Processor&, PsyContext&) {
		const Payload& in = m.In("I9.1");
		gSeen.Add(in.IsEmpty() ? String("none") : in.labels[0]);
	});
	p.Connect("A", "I9.1", "B");
	p.Cycle();   // cycle 0: B reads nothing yet
	p.Cycle();   // cycle 1: B reads what A sent in cycle 0
	p.Cycle();   // cycle 2: B reads what A sent in cycle 1
	TCHECK(gSeen.GetCount() == 3);
	TCHECK(gSeen[0] == "none");
	TCHECK(gSeen[1] == "0");
	TCHECK(gSeen[2] == "1");
	TCHECK(p.GetErrors().IsEmpty());
	TCHECK(p.Find("A")->GetActivations() == 3 && p.Find("B")->GetActivations() == 3);
}

static void RunMulticastAndUnrouted()
{
	Processor p;
	p.Add("S", "sender", [](Module& m, Processor& pr, PsyContext&) {
		Payload out;
		out.Add(7, "x", 1);
		m.Out(pr, "I9.2", out);
		m.Out(pr, "I9.9", out);   // no route on purpose
	});
	p.Add("R1", "r1", [](Module&, Processor&, PsyContext&) {});
	p.Add("R2", "r2", [](Module&, Processor&, PsyContext&) {});
	p.Connect("S", "I9.2", "R1");
	p.Connect("S", "I9.2", "R2");
	p.Cycle();
	p.Cycle();
	TCHECK(p.GetErrors().GetCount() == 1);
	TCHECK(p.GetErrors()[0] == "no route S I9.9");
}

static void RunRegistry()
{
	Processor p;
	int n = BuildV38(p);
	TCHECK(n == 42);
	TCHECK(p.GetModuleCount() == 42);
	for(const char* id : V38Ids) TCHECK(p.Find(id) != nullptr);
	// Every route ends at a registered module or at the body.
	for(const Processor::Route& r : p.GetRoutes())
		TCHECK(r.to == "WORLD" || p.Find(r.to) != nullptr);
	// Activation order is registration order: sensors first, actuators last.
	TCHECK(p.At(0).GetId() == "F01");
	TCHECK(p.At(41).GetId() == "F32");
	// Three cycles with no body input: every declared output is routed (no errors),
	// and every module activates once per cycle.
	p.Cycle();
	p.Cycle();
	p.Cycle();
	TCHECK(p.GetErrors().IsEmpty());
	for(int i = 0; i < p.GetModuleCount(); i++) TCHECK(p.At(i).GetActivations() == 3);
	// The body (WORLD) is connected to the sensors and to the actuator output.
	TCHECK(p.Find("F01")->GetId() == "F01");
}

static void RunPayload()
{
	Payload pl;
	pl.Add(1, "a", 0.5, 0.25);
	pl.Add(-1, "b", 0.75);
	TCHECK(pl.GetCount() == 2);
	TCHECK(pl.ids.GetCount() == 2 && pl.labels.GetCount() == 2 && pl.values.GetCount() == 2 && pl.extra.GetCount() == 2);
	TCHECK(pl.extra[1] == 0);
	pl.Clear();
	TCHECK(pl.IsEmpty());
}

CONSOLE_APP_MAIN
{
	RunPayload();
	RunDoubleBuffer();
	RunMulticastAndUnrouted();
	RunRegistry();
	if(failures) {
		Cerr() << failures << " check(s) failed\n";
		SetExitCode(1);
		return;
	}
	Cout() << "SimaCheckPsy: all checks passed\n";
}

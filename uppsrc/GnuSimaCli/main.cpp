#include <Sima/Psy/Agent.h>

using namespace Upp;
using namespace Sima;

// Headless runner. Usage:
//   GnuSimaCli [-steps N] [-seed FILE] [-trace] [-state]
// Runs the UC1 scenario "Adam seeks Schnitzel" (config/memories/uc1-seed.json by default).
// -trace prints one line per step, -state prints the final summary.

CONSOLE_APP_MAIN
{
	int steps = 400;
	String seed = "config/memories/uc1-seed.json";
	bool trace = false;
	const Vector<String>& args = CommandLine();
	for(int i = 0; i < args.GetCount(); i++) {
		const String& a = args[i];
		if(a == "-steps" && i + 1 < args.GetCount()) steps = ScanInt(args[++i]);
		else if(a == "-seed" && i + 1 < args.GetCount()) seed = args[++i];
		else if(a == "-trace") trace = true;
		else {
			Cerr() << "unknown option " << a << "\n";
			SetExitCode(2);
			return;
		}
	}

	World w(200, 200, 1);
	ArsinAgent* agent = nullptr;
	String error;
	if(!BuildUc1(w, agent, seed, error)) {
		Cerr() << error << "\n";
		SetExitCode(1);
		return;
	}
	for(int i = 0; i < steps; i++) w.Step();

	if(trace)
		for(const String& line : agent->GetTrace()) Cout() << line << "\n";
	Cout() << "steps=" << steps << " eaten=" << agent->GetEaten()
	       << " stomach=" << FormatDoubleFix(agent->GetStomachFill(), 4)
	       << " routing-errors=" << agent->du.GetErrors().GetCount() << "\n";
}

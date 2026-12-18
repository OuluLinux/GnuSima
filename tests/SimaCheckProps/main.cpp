#include <Sima/Props/Props.h>

using namespace Sima;

static int failures = 0;

#define TCHECK(cond) do { if(!(cond)) { failures++; Cerr() << "FAIL " << __LINE__ << ": " #cond "\n"; } } while(0)

static void TestParseBasics()
{
	Properties p;
	TCHECK(p.Load("# comment\n! also comment\n\nkey1=value one\nkey2:value2\n  key3 = spaced  \n"));
	TCHECK(p.GetString("key1") == "value one");
	TCHECK(p.GetString("key2") == "value2");
	TCHECK(p.GetString("key3") == "spaced  ");
	TCHECK(p.GetCount() == 3);
	TCHECK(p.GetString("missing", "def") == "def");
}

static void TestEscapesAndContinuation()
{
	Properties p;
	p.Load("a\\ b=c\\:d\\=e\nt=x\\ty\\nz\nu=\\u0041\\u00e4\ncont=one \\\n   two\n");
	TCHECK(p.GetString("a b") == "c:d=e");
	TCHECK(p.GetString("t") == "x\ty\nz");
	TCHECK(p.GetString("u") == "A\xC3\xA4");
	TCHECK(p.GetString("cont") == "one two");
}

static void TestTypedGetters()
{
	Properties p;
	p.Load("d=0.25\ni=42\nb1=true\nb2=No\nbad=abc\n");
	TCHECK(p.GetDouble("d", 9) == 0.25);
	TCHECK(p.GetDouble("bad", 9) == 9);
	TCHECK(p.GetInt("i", 0) == 42);
	TCHECK(p.GetInt("bad", 7) == 7);
	TCHECK(p.GetBool("b1", false) == true);
	TCHECK(p.GetBool("b2", true) == false);
	TCHECK(p.GetBool("bad", true) == true);
}

static void TestDuplicatesAndOrder()
{
	Properties p;
	p.Load("z=1\na=2\nz=3\n");
	TCHECK(p.GetString("z") == "3");
	Vector<String> keys = p.Keys();
	TCHECK(keys.GetCount() == 2);
	TCHECK(keys[0] == "z" && keys[1] == "a");
	TCHECK(p.Keys("a").GetCount() == 1);
}

static void TestRoundTrip()
{
	Properties p;
	p.Set("k with space", " leading and trailing ");
	p.Set("hash#key", "a=b:c");
	p.Set("path", "C:\\dir\\file");
	p.Set("multi", "line1\nline2");
	Properties q;
	TCHECK(q.Load(p.Save()));
	TCHECK(q.GetString("k with space") == " leading and trailing ");
	TCHECK(q.GetString("hash#key") == "a=b:c");
	TCHECK(q.GetString("path") == "C:\\dir\\file");
	TCHECK(q.GetString("multi") == "line1\nline2");
	TCHECK(q.Save() == p.Save());
}

static void TestMergeAndRemove()
{
	Properties defaults, scenario;
	defaults.Load("a=1\nb=2\n");
	scenario.Load("b=3\nc=4\n");
	defaults.Merge(scenario);
	TCHECK(defaults.GetString("a") == "1");
	TCHECK(defaults.GetString("b") == "3");
	TCHECK(defaults.GetString("c") == "4");
	defaults.Remove("a");
	TCHECK(!defaults.Has("a"));
	TCHECK(defaults.GetCount() == 2);
}

static void TestPersonalityParameters()
{
	String m, n, f;
	TCHECK(PersonalityParameters::ParseKey("F07.SUPER_EGO_STRENGTH.value", m, n, f));
	TCHECK(m == "F07" && n == "SUPER_EGO_STRENGTH" && f == "value");
	TCHECK(!PersonalityParameters::ParseKey("F7.x.value", m, n, f));
	TCHECK(!PersonalityParameters::ParseKey("G07.X.value", m, n, f));
	TCHECK(!PersonalityParameters::ParseKey("F07.super.value", m, n, f));
	TCHECK(!PersonalityParameters::ParseKey("F07.X.other", m, n, f));

	Properties p;
	p.Load("F07.SUPER_EGO_STRENGTH.value=0.5\n"
	       "F07.SUPER_EGO_STRENGTH.description=strength of the super-ego\n"
	       "F03.HOMEOSTASIS_RECTUM.value=0.25\n"
	       "F03.HOMEOSTASIS_RECTUM.description=\n"
	       "F99.ORPHAN.description=no value\n");
	PersonalityParameters pp = PersonalityParameters::FromProperties(p);
	TCHECK(pp.GetCount() == 2);
	TCHECK(pp.GetDouble("F07", "SUPER_EGO_STRENGTH", 0) == 0.5);
	TCHECK(pp.GetDouble("F03", "HOMEOSTASIS_RECTUM", 0) == 0.25);
	TCHECK(pp.GetDouble("F99", "ORPHAN", 3) == 3);
	const PersonalityParameter* se = pp.Find("F07", "SUPER_EGO_STRENGTH");
	TCHECK(se && se->description == "strength of the super-ego");

	pp.Set("F07", "SUPER_EGO_STRENGTH", "0.75");
	TCHECK(pp.GetDouble("F07", "SUPER_EGO_STRENGTH", 0) == 0.75);
	Properties out = pp.ToProperties();
	TCHECK(out.GetString("F07.SUPER_EGO_STRENGTH.value") == "0.75");
	TCHECK(out.GetString("F07.SUPER_EGO_STRENGTH.description") == "strength of the super-ego");
	TCHECK(!out.Has("F03.HOMEOSTASIS_RECTUM.description"));
}

static void TestTutorialScenario()
{
	// Excerpt of tutorial.properties (docs/reference/07-simulator-platform.md, section 3.2).
	const char* text =
		"#Sun Jul 26 15:07:41 CEST 2009\n"
		"entitygroups.0.groupentitytype=ARSIN\n"
		"entitygroups.0.groupdecisionunittype=PA\n"
		"entitygroups.0.numentities=1\n"
		"entitygroups.0.positions.0.pos_angle=0\n"
		"entitygroups.0.positions.0.pos_x=100\n"
		"entitygroups.0.positions.0.pos_y=100\n"
		"entitygroups.0.positions.positiontype=LIST\n"
		"entitygroups.0.overwriteentitydefaults.immortal=TRUE\n"
		"loader_type=SIMPLE_PROPERTY_LOADER\n"
		"loader_version=3\n"
		"field_height=200.0\n"
		"field_width=200.0\n"
		"worldboundarywalls=true\n"
		"entitygroups.numentitygroups=1\n";
	Properties p;
	TCHECK(p.Load(text));
	TCHECK(p.GetString("entitygroups.0.groupentitytype") == "ARSIN");
	TCHECK(p.GetInt("entitygroups.0.positions.0.pos_x", 0) == 100);
	TCHECK(p.GetDouble("field_width", 0) == 200.0);
	TCHECK(p.GetBool("worldboundarywalls", false));
	TCHECK(p.GetBool("entitygroups.0.overwriteentitydefaults.immortal", false));
	TCHECK(p.Keys("entitygroups.0.positions.").GetCount() == 4);
	Properties q;
	TCHECK(q.Load(p.Save()));
	TCHECK(q.Save() == p.Save());
}

CONSOLE_APP_MAIN
{
	TestParseBasics();
	TestEscapesAndContinuation();
	TestTypedGetters();
	TestDuplicatesAndOrder();
	TestRoundTrip();
	TestMergeAndRemove();
	TestPersonalityParameters();
	TestTutorialScenario();
	if(failures) {
		Cerr() << failures << " check(s) failed\n";
		SetExitCode(1);
		return;
	}
	Cout() << "SimaCheckProps: all checks passed\n";
}

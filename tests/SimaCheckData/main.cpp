#include <Sima/Data/Data.h>

using namespace Sima;

static int failures = 0;

#define TCHECK(cond) do { if(!(cond)) { failures++; Cerr() << "FAIL " << __LINE__ << ": " #cond "\n"; } } while(0)

static DataStructure Tp(const String& content)
{
	DataStructure d;
	d.type = DataType::ThingPresentation;
	d.content = content;
	return d;
}

static DataStructure Tpm(const String& content)
{
	DataStructure d;
	d.type = DataType::ThingPresentationMesh;
	d.content = content;
	return d;
}

static DataStructure Dm(DComponent c, Organ o, double qoa)
{
	DataStructure d;
	d.type = DataType::DriveMesh;
	d.component = c;
	d.organ = o;
	d.qoa = qoa;
	return d;
}

static void TestAddFindRemove()
{
	DataStructureStore s;
	int a = s.Add(Tp("red"));
	int b = s.Add(Tp("green"));
	TCHECK(a == 1 && b == 2);
	TCHECK(s.GetCount() == 2);
	TCHECK(s.Find(a)->content == "red");
	TCHECK(s.Find(99) == nullptr);
	TCHECK(s.Remove(a));
	TCHECK(!s.Remove(a));
	TCHECK(s.GetCount() == 1);
	DataStructure explicitId = Tp("blue");
	explicitId.id = 10;
	TCHECK(s.Add(pick(explicitId)) == 10);
	TCHECK(s.Add(Tp("next")) == 11);
}

static void TestLinks()
{
	DataStructureStore s;
	int img = s.Add(Tpm("GREEN AGENT"));
	int cake = s.Add(Tpm("CAKE"));
	int step1 = s.Add(Tpm("MOVES TO CAKE"));
	TCHECK(s.Link(img, cake, "IMAGE", "agent", 1.0, false));   // PP, undirected
	TCHECK(s.Find(cake)->associations.GetCount() == 1);
	TCHECK(s.Link(step1, cake, "hasNext", "", 1.0, true));     // SP, directed
	TCHECK(s.Find(cake)->associations.GetCount() == 1);
	TCHECK(s.Find(step1)->associations[0].directed);
	TCHECK(!s.Link(img, 999, "IMAGE", "", 1.0, false));
}

static void TestValidate()
{
	DataStructureStore s;
	int lonely = s.Add(Tpm("lonely"));
	s.Add(Dm(DComponent::Aggressive, Organ::Stomach, 1.5));    // qoa out of range
	s.Add(Dm(DComponent::Undefined, Organ::Stamina, 0.3));     // no component
	int linked = s.Add(Tpm("linked"));
	s.Link(linked, lonely, "IMAGE", "", 1.0, false);
	TCHECK(s.Validate().GetCount() == 2);   // qoa + component

	s.Find(lonely)->associations.Clear();   // dangling: lonely loses its link
	Vector<String> errors = s.Validate();
	bool tpmError = false;
	for(const String& e : errors) if(e.Find("TPM without association") >= 0) tpmError = true;
	TCHECK(tpmError);

	DataStructureStore t;
	int x = t.Add(Tp("x"));
	Association bad;
	bad.target = 42;
	t.Find(x)->associations.Add(bad);
	TCHECK(t.Validate().GetCount() == 1);
}

static void TestJsonRoundTrip()
{
	DataStructureStore s;
	int img = s.Add(Tpm("GREEN AGENT"));
	int cake = s.Add(Tpm("CAKE"));
	s.Link(img, cake, "IMAGE", "agent", 1.0, false);
	DataStructure dm = Dm(DComponent::Libidinous, Organ::Libido, 0.25);
	dm.partial = PartialDrive::Oral;
	dm.orifice = Orifice::OralMucosa;
	dm.phantasy = true;
	int d = s.Add(pick(dm));
	s.Remove(cake);

	String json = s.ToJson();
	DataStructureStore t;
	TCHECK(t.FromJson(json));
	TCHECK(t.GetCount() == s.GetCount());
	const DataStructure* r = t.Find(d);
	TCHECK(r && r->component == DComponent::Libidinous && r->partial == PartialDrive::Oral);
	TCHECK(r && r->organ == Organ::Libido && r->orifice == Orifice::OralMucosa);
	TCHECK(r && r->qoa == 0.25 && r->phantasy);
	TCHECK(t.Find(img) && t.Find(img)->associations.GetCount() == 1);
	TCHECK(t.Find(img)->associations[0].identifier == "agent");
	TCHECK(t.ToJson() == json);
	// ids keep counting after a reload
	TCHECK(t.Add(Tp("new")) > d);
	TCHECK(!t.FromJson("not json"));
}

static void TestNames()
{
	TCHECK(String(DataTypeName(DataType::WordPresentationMesh)) == "WPM");
	TCHECK(String(DComponentName(DComponent::Aggressive)) == "AGGRESSIVE");
	TCHECK(String(OrificeName(Orifice::RectalMucosa)) == "RECTAL_MUCOSA");
}

static void TestDisplayString()
{
	DataStructure dm = Dm(DComponent::Aggressive, Organ::Stomach, 0.32772);
	dm.orifice = Orifice::OralMucosa;
	TCHECK(DataStructureDisplay(dm) ==
	       "|DM::QoA=0.32772:DComponent=AGGRESSIVE:PartialID=UNDEFINED:Organ=STOMACH:Orifice=ORAL_MUCOSA");
	DataStructure wp;
	wp.type = DataType::WordPresentation;
	wp.id = 7;
	wp.phantasy = true;
	TCHECK(DataStructureDisplay(wp) == "::WP::7:PHANTASYFLAG:TRUE");
}

// Forget removes a structure and every association that points at it, so no link
// is left dangling (used when an object is eaten).
static void TestForget()
{
	DataStructureStore s;
	DataStructure a, b, c;
	a.type = DataType::ThingPresentationMesh;
	a.content = "SCHNITZEL";
	b.type = DataType::DriveMesh;
	b.content = "STOMACH";
	b.qoa = 0.5;
	b.component = DComponent::Aggressive;
	b.organ = Organ::Stomach;
	c.type = DataType::ThingPresentationMesh;
	c.content = "CAKE";
	int ia = s.Add(pick(a));
	int ib = s.Add(pick(b));
	int ic = s.Add(pick(c));
	TCHECK(s.Link(ia, ib, "SATISFIES", "stomach", 1.0, false));
	TCHECK(s.Link(ic, ib, "SATISFIES", "stomach", 1.0, false));

	TCHECK(s.Forget(ia));
	TCHECK(s.Find(ia) == nullptr);
	TCHECK(s.Find(ib) != nullptr && s.Find(ic) != nullptr);
	// The drive keeps its other satisfier, and no association points at the removed id.
	bool dangling = false;
	for(int id : s.Ids())
		for(const Association& x : s.Find(id)->associations)
			dangling = dangling || x.target == ia;
	TCHECK(!dangling);
	for(const String& m : s.Validate())
		TCHECK(m.Find("missing id") < 0);
	TCHECK(!s.Forget(ia));    // already gone
}

CONSOLE_APP_MAIN
{
	TestAddFindRemove();
	TestLinks();
	TestForget();
	TestValidate();
	TestJsonRoundTrip();
	TestNames();
	TestDisplayString();
	if(failures) {
		Cerr() << failures << " check(s) failed\n";
		SetExitCode(1);
		return;
	}
	Cout() << "SimaCheckData: all checks passed\n";
}

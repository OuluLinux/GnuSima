#include "Scenario.h"

#include <Sima/Psy/PsyDU.h>
#include <Sima/World/Entities.h>

namespace Sima {

namespace {

const char* DefaultMemory = "config/memories/default.json";
const char* DefaultBody = "config/personality_parameters/body/default.properties";
const char* ParameterFileKey = "processor.psychicapparatus.personality.parameter.file";

// Keys inside an entity group that are read but have no effect yet.
bool Implemented(const String& key)
{
	return key == "immortal";
}

}

String ResolvePath(const String& root, const String& path)
{
	if(path.IsEmpty() || IsFullPath(path) || root.IsEmpty()) return path;
	return AppendFileName(root, path);
}

bool ParseScenario(const String& text, Scenario& s, String& error)
{
	Properties p;
	if(!p.Load(text)) {
		error = "scenario is not a properties file";
		return false;
	}
	if(p.GetString("loader_type") != "SIMPLE_PROPERTY_LOADER") {
		error = "loader_type must be SIMPLE_PROPERTY_LOADER";
		return false;
	}
	if(p.GetInt("loader_version", 0) != 3) {
		error = "loader_version must be 3";
		return false;
	}
	s.title = p.GetString("title");
	s.shortDescription = p.GetString("short_description");
	s.description = p.GetString("description");
	s.image = p.GetString("image");
	s.fieldWidth = p.GetDouble("field_width", 200);
	s.fieldHeight = p.GetDouble("field_height", 200);
	if(s.fieldWidth <= 0 || s.fieldHeight <= 0) {
		error = "field_width and field_height must be positive";
		return false;
	}
	s.walls = p.GetBool("worldboundarywalls", false);
	s.useDefaults = p.GetBool("usedefaults", true);
	s.memoryFile = p.GetString("memory.file");
	s.bodyFile = p.GetString("body.personality.parameter.file");

	int n = p.GetInt("entitygroups.numentitygroups", 0);
	for(int g = 0; g < n; g++) {
		String pre = "entitygroups." + AsString(g) + ".";
		EntityGroup eg;
		eg.entityType = p.GetString(pre + "groupentitytype");
		if(eg.entityType.IsEmpty()) {
			error = "entity group " + AsString(g) + " has no groupentitytype";
			return false;
		}
		eg.duType = p.GetString(pre + "groupdecisionunittype");
		eg.numEntities = p.GetInt(pre + "numentities", 0);
		String positionType = p.GetString(pre + "positions.positiontype", "RANDOM");
		if(positionType != "LIST" && positionType != "RANDOM") {
			error = "entity group " + AsString(g) + ": positiontype must be LIST or RANDOM";
			return false;
		}
		eg.listPositions = positionType == "LIST";
		for(int k = 0; k < 1000; k++) {
			String pk = pre + "positions." + AsString(k) + ".";
			if(!p.Has(pk + "pos_x")) continue;
			GroupPosition gp;
			gp.x = p.GetDouble(pk + "pos_x", 0);
			gp.y = p.GetDouble(pk + "pos_y", 0);
			gp.angle = p.GetDouble(pk + "pos_angle", 0);
			eg.positions.Add(pick(gp));
		}
		for(const String& key : p.Keys(pre + "overwriteentitydefaults."))
			eg.entityOverrides.Add(key.Mid((pre + "overwriteentitydefaults.").GetCount()), p.GetString(key));
		for(const String& key : p.Keys(pre + "removeentitydefaults."))
			eg.entityRemovals.Add(key.Mid((pre + "removeentitydefaults.").GetCount()));
		for(const String& key : p.Keys(pre + "overwritedecisionunitdefaults."))
			eg.duOverrides.Add(key.Mid((pre + "overwritedecisionunitdefaults.").GetCount()), p.GetString(key));
		for(const String& key : p.Keys(pre + "removedecisionunitdefaults."))
			eg.duRemovals.Add(key.Mid((pre + "removedecisionunitdefaults.").GetCount()));
		s.groups.Add(pick(eg));
	}
	return true;
}

bool LoadScenarioFile(const String& path, const BuildOptions& o, Scenario& s, String& error)
{
	String text = LoadFile(ResolvePath(o.root, path));
	if(text.IsEmpty()) {
		error = "cannot read scenario: " + ResolvePath(o.root, path);
		return false;
	}
	return ParseScenario(text, s, error);
}

bool BuildScenario(const Scenario& s, World& w, const BuildOptions& o, Vector<String>& warnings, String& error)
{
	Properties body;
	String bodyPath = ResolvePath(o.root, s.bodyFile.IsEmpty() ? String(DefaultBody) : s.bodyFile);
	if(FileExists(bodyPath) && !body.LoadFile(bodyPath)) {
		error = "cannot read body parameters: " + bodyPath;
		return false;
	}
	BodyParams baseBody;
	baseBody.Load(body);

	String memory = o.memoryOverride.IsEmpty() ? s.memoryFile : o.memoryOverride;
	if(memory.IsEmpty()) memory = DefaultMemory;

	for(const EntityGroup& g : s.groups) {
		for(int k = 0; k < g.entityOverrides.GetCount(); k++)
			if(!Implemented(g.entityOverrides.GetKey(k)))
				warnings.Add("overwriteentitydefaults." + g.entityOverrides.GetKey(k) + " is not implemented");
		for(int i = 0; i < g.numEntities; i++) {
			GroupPosition at;
			if(g.listPositions) {
				if(i >= g.positions.GetCount()) {
					error = "entity group " + g.entityType + " has fewer LIST positions than entities";
					return false;
				}
				at = g.positions[i];
			} else {
				at.x = w.Rng().Uniform(0, w.GetWidth());
				at.y = w.Rng().Uniform(0, w.GetHeight());
				at.angle = w.Rng().Uniform(0, Pi2);
			}

			One<WorldEntity> e;
			String type = g.entityType;
			if(type == "ARSIN" || type == "REMOTEBOT") {
				BodyParams bp = baseBody;
				bp.immortal = ToUpper(g.entityOverrides.Get("immortal", String("FALSE"))) == "TRUE";
				One<Animate> a = MakeOne<Animate>(bp);
				a->type = type;

				String du = o.duOverride.IsEmpty() ? g.duType : o.duOverride;
				if(du == "PA") {
					String param = g.duOverrides.Get(ParameterFileKey, String());
					One<PsyDecisionUnit> psy = MakeOne<PsyDecisionUnit>();
					if(!psy->Setup(ResolvePath(o.root, memory), ResolvePath(o.root, param), error)) return false;
					a->SetDecisionUnit(One<BaseDecisionUnit>(psy.Detach()));
				} else if(du == "REACTIVE") {
					Vector<String> food;
					food.Add("CAKE");
					food.Add("SCHNITZEL");
					food.Add("PLANT");
					food.Add("CAN");
					a->SetDecisionUnit(One<BaseDecisionUnit>(new ReactiveDecisionUnit(food, w.Rng().Next())));
				} else if(du == "DUMB") {
					a->SetDecisionUnit(One<BaseDecisionUnit>(new DumbDecisionUnit(w.Rng().Next())));
				} else if(du == "REMOTE") {
					a->SetDecisionUnit(One<BaseDecisionUnit>(new RemoteDecisionUnit));
				} else {
					error = "entity " + type + " needs a known decision unit type, got '" + du + "'";
					return false;
				}
				e = One<WorldEntity>(pick(a));
			} else {
				e = MakeSimpleEntity(type);
				if(!e) {
					error = "unknown entity type " + type;
					return false;
				}
			}
			e->position = Vec2(at.x, at.y);
			e->angle = at.angle;
			w.Add(pick(e));
		}
	}
	return true;
}


Vector<ScenarioEntry> ListScenarios(const String& dir)
{
	Vector<ScenarioEntry> r;
	Vector<String> files;
	FindFile ff(AppendFileName(dir, "*.properties"));
	while(ff) {
		if(ff.IsFile()) files.Add(ff.GetName());
		ff.Next();
	}
	Sort(files);
	for(const String& name : files) {
		ScenarioEntry e;
		e.file = AppendFileName(dir, name);
		Scenario s;
		BuildOptions options;
		options.root = "";
		if(LoadScenarioFile(e.file, options, s, e.error)) {
			e.ok = true;
			e.title = s.title;
			e.shortDescription = s.shortDescription;
			e.description = s.description;
			e.image = s.image;
			e.fieldWidth = s.fieldWidth;
			e.fieldHeight = s.fieldHeight;
		}
		r.Add(pick(e));
	}
	return r;
}

String ScenarioImagePath(const String& root, const String& image)
{
	if(image.IsEmpty()) return String();
	return AppendFileName(AppendFileName(root, "config/images"), image);
}

}

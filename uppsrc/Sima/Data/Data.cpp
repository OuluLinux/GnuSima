#include "Data.h"

namespace Sima {

const char* DataTypeName(DataType t)
{
	switch(t) {
	case DataType::ThingPresentation: return "TP";
	case DataType::ThingPresentationMesh: return "TPM";
	case DataType::DriveMesh: return "DM";
	case DataType::WordPresentation: return "WP";
	case DataType::WordPresentationMesh: return "WPM";
	}
	return "?";
}

const char* DComponentName(DComponent c)
{
	switch(c) {
	case DComponent::Aggressive: return "AGGRESSIVE";
	case DComponent::Libidinous: return "LIBIDINOUS";
	default: return "UNDEFINED";
	}
}

const char* PartialDriveName(PartialDrive p)
{
	switch(p) {
	case PartialDrive::Oral: return "ORAL";
	case PartialDrive::Anal: return "ANAL";
	case PartialDrive::Genital: return "GENITAL";
	case PartialDrive::Phallic: return "PHALLIC";
	default: return "UNDEFINED";
	}
}

const char* OrganName(Organ o)
{
	switch(o) {
	case Organ::Stomach: return "STOMACH";
	case Organ::Stamina: return "STAMINA";
	case Organ::Rectum: return "RECTUM";
	case Organ::Libido: return "LIBIDO";
	default: return "NONE";
	}
}

const char* OrificeName(Orifice o)
{
	switch(o) {
	case Orifice::OralMucosa: return "ORAL_MUCOSA";
	case Orifice::Trachea: return "TRACHEA";
	case Orifice::RectalMucosa: return "RECTAL_MUCOSA";
	default: return "NONE";
	}
}

namespace {

template <class E>
bool FromName(const String& s, const char* (*name)(E), int count, E& out)
{
	for(int i = 0; i < count; i++) {
		E e = (E)i;
		if(s == name(e)) { out = e; return true; }
	}
	return false;
}

const char* TypeNameLong(DataType t) { return DataTypeName(t); }

Value AssociationToValue(const Association& a)
{
	ValueMap m;
	m.Add("target", a.target);
	m.Add("targetType", DataTypeName(a.targetType));
	m.Add("type", a.type);
	m.Add("identifier", a.identifier);
	m.Add("weight", a.weight);
	m.Add("directed", a.directed);
	return m;
}

Value DataStructureToValue(const DataStructure& d)
{
	ValueMap m;
	m.Add("id", d.id);
	m.Add("type", DataTypeName(d.type));
	m.Add("content", d.content);
	m.Add("qoa", d.qoa);
	m.Add("component", DComponentName(d.component));
	m.Add("partial", PartialDriveName(d.partial));
	m.Add("organ", OrganName(d.organ));
	m.Add("orifice", OrificeName(d.orifice));
	m.Add("phantasy", d.phantasy);
	ValueArray as;
	for(const Association& a : d.associations)
		as.Add(AssociationToValue(a));
	m.Add("associations", as);
	return m;
}

bool AssociationFromValue(const Value& v, Association& a)
{
	ValueMap m = v;
	a.target = (int)m.Get("target");
	if(!FromName<DataType>((String)m.Get("targetType"), TypeNameLong, 5, a.targetType)) return false;
	a.type = (String)m.Get("type");
	a.identifier = (String)m.Get("identifier");
	a.weight = (double)m.Get("weight");
	a.directed = (bool)m.Get("directed");
	return true;
}

bool DataStructureFromValue(const Value& v, DataStructure& d)
{
	ValueMap m = v;
	d.id = (int)m.Get("id");
	if(!FromName<DataType>((String)m.Get("type"), TypeNameLong, 5, d.type)) return false;
	d.content = (String)m.Get("content");
	d.qoa = (double)m.Get("qoa");
	if(!FromName<DComponent>((String)m.Get("component"), DComponentName, 3, d.component)) return false;
	if(!FromName<PartialDrive>((String)m.Get("partial"), PartialDriveName, 5, d.partial)) return false;
	if(!FromName<Organ>((String)m.Get("organ"), OrganName, 5, d.organ)) return false;
	if(!FromName<Orifice>((String)m.Get("orifice"), OrificeName, 4, d.orifice)) return false;
	d.phantasy = (bool)m.Get("phantasy");
	ValueArray as = m.Get("associations");
	for(int i = 0; i < as.GetCount(); i++) {
		Association a;
		if(!AssociationFromValue(as[i], a)) return false;
		d.associations.Add(a);
	}
	return true;
}


}

String DataStructureDisplay(const DataStructure& d)
{
	if(d.type == DataType::DriveMesh)
		return Format("|DM::QoA=%s:DComponent=%s:PartialID=%s:Organ=%s:Orifice=%s",
		              FormatDoubleFix(d.qoa, 5), DComponentName(d.component), PartialDriveName(d.partial),
		              OrganName(d.organ), OrificeName(d.orifice));
	return Format("::%s::%d:PHANTASYFLAG:%s", DataTypeName(d.type), d.id, d.phantasy ? "TRUE" : "FALSE");
}

int DataStructureStore::Add(DataStructure ds)
{
	if(ds.id < 0)
		ds.id = nextId;
	if(ds.id >= nextId)
		nextId = ds.id + 1;
	items.GetAdd(ds.id) = pick(ds);
	return ds.id;
}

const DataStructure* DataStructureStore::Find(int id) const
{
	int i = items.Find(id);
	return i >= 0 ? &items[i] : nullptr;
}

DataStructure* DataStructureStore::Find(int id)
{
	int i = items.Find(id);
	return i >= 0 ? &items[i] : nullptr;
}

bool DataStructureStore::Remove(int id)
{
	int i = items.Find(id);
	if(i < 0) return false;
	items.Remove(i);
	return true;
}

bool DataStructureStore::Forget(int id)
{
	if(!Remove(id)) return false;
	for(int k = 0; k < items.GetCount(); k++) {
		Vector<Association>& as = items[k].associations;
		for(int j = as.GetCount() - 1; j >= 0; j--)
			if(as[j].target == id) as.Remove(j);
	}
	return true;
}

Vector<int> DataStructureStore::Ids() const
{
	Vector<int> r;
	for(int i = 0; i < items.GetCount(); i++)
		r.Add(items.GetKey(i));
	return r;
}

bool DataStructureStore::Link(int from, int to, const String& type, const String& identifier, double weight, bool directed)
{
	DataStructure* a = Find(from);
	DataStructure* b = Find(to);
	if(!a || !b) return false;

	Association ab;
	ab.target = to;
	ab.targetType = b->type;
	ab.type = type;
	ab.identifier = identifier;
	ab.weight = weight;
	ab.directed = directed;
	a->associations.Add(ab);

	if(!directed) {
		Association ba;
		ba.target = from;
		ba.targetType = a->type;
		ba.type = type;
		ba.identifier = identifier;
		ba.weight = weight;
		ba.directed = false;
		b->associations.Add(ba);
	}
	return true;
}

Vector<String> DataStructureStore::Validate() const
{
	Vector<String> errors;
	for(int i = 0; i < items.GetCount(); i++) {
		const DataStructure& d = items[i];
		String where = Format("%s#%d", DataTypeName(d.type), d.id);
		if(d.type == DataType::ThingPresentationMesh && d.associations.IsEmpty())
			errors.Add(where + ": TPM without association (every TPM has at least one)");
		if(d.type == DataType::DriveMesh) {
			if(d.qoa < 0 || d.qoa > 1)
				errors.Add(where + ": qoa outside 0..1");
			if(d.component == DComponent::Undefined)
				errors.Add(where + ": component undefined");
			if(d.organ == Organ::None)
				errors.Add(where + ": organ undefined");
		}
		for(const Association& a : d.associations)
			if(a.target >= 0 && !Find(a.target))
				errors.Add(where + Format(": association to missing id %d", a.target));
	}
	return errors;
}

String DataStructureStore::ToJson() const
{
	ValueMap root;
	root.Add("nextId", nextId);
	ValueArray list;
	for(int i = 0; i < items.GetCount(); i++)
		list.Add(DataStructureToValue(items[i]));
	root.Add("items", list);
	return AsJSON(root, true);
}

bool DataStructureStore::FromJson(const String& json)
{
	Value v = ParseJSON(json);
	if(v.IsNull()) return false;
	ValueMap root = v;
	VectorMap<int, DataStructure> loaded;
	ValueArray list = root.Get("items");
	for(int i = 0; i < list.GetCount(); i++) {
		DataStructure d;
		if(!DataStructureFromValue(list[i], d)) return false;
		loaded.GetAdd(d.id) = pick(d);
	}
	items = pick(loaded);
	nextId = (int)root.Get("nextId");
	for(int i = 0; i < items.GetCount(); i++)
		if(items.GetKey(i) >= nextId) nextId = items.GetKey(i) + 1;
	if(nextId < 1) nextId = 1;
	return true;
}

}

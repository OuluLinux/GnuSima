#include "Props.h"

#include <cstdlib>

namespace Sima {

namespace {

bool IsBlank(int c) { return c == ' ' || c == '\t' || c == '\f'; }

int HexValue(int c)
{
	if(c >= '0' && c <= '9') return c - '0';
	if(c >= 'a' && c <= 'f') return c - 'a' + 10;
	if(c >= 'A' && c <= 'F') return c - 'A' + 10;
	return -1;
}

void AppendUtf8(String& r, int cp)
{
	if(cp < 0x80) r.Cat((char)cp);
	else if(cp < 0x800) { r.Cat((char)(0xC0 | (cp >> 6))); r.Cat((char)(0x80 | (cp & 0x3F))); }
	else { r.Cat((char)(0xE0 | (cp >> 12))); r.Cat((char)(0x80 | ((cp >> 6) & 0x3F))); r.Cat((char)(0x80 | (cp & 0x3F))); }
}

String Unescape(const char* b, const char* e)
{
	String r;
	while(b < e) {
		if(*b != '\\' || b + 1 >= e) {
			r.Cat(*b++);
			continue;
		}
		b++;
		char c = *b++;
		switch(c) {
		case 't': r.Cat('\t'); break;
		case 'n': r.Cat('\n'); break;
		case 'r': r.Cat('\r'); break;
		case 'f': r.Cat('\f'); break;
		case 'u': {
			int cp = 0;
			bool ok = e - b >= 4;
			for(int i = 0; ok && i < 4; i++) {
				int h = HexValue((byte)b[i]);
				if(h < 0) ok = false;
				else cp = cp * 16 + h;
			}
			if(ok) { b += 4; AppendUtf8(r, cp); }
			else r.Cat('u');
			break;
		}
		default: r.Cat(c);
		}
	}
	return r;
}

String Escape(const String& s, bool key)
{
	String r;
	for(int i = 0; i < s.GetCount(); i++) {
		int c = (byte)s[i];
		switch(c) {
		case '\\': r << "\\\\"; break;
		case '\n': r << "\\n"; break;
		case '\r': r << "\\r"; break;
		case '\t': r << "\\t"; break;
		case '=': case ':': case '#': case '!': r << '\\' << (char)c; break;
		case ' ':
			if(key || i == 0) r << "\\ ";
			else r << ' ';
			break;
		default: r.Cat((char)c);
		}
	}
	return r;
}

bool EndsWithOddBackslashes(const String& s)
{
	int n = 0;
	for(int i = s.GetCount() - 1; i >= 0 && s[i] == '\\'; i--) n++;
	return n & 1;
}

}

bool Properties::Load(const String& text)
{
	Vector<String> lines;
	int begin = 0;
	for(int i = 0; i <= text.GetCount(); i++)
		if(i == text.GetCount() || text[i] == '\n') {
			String l = text.Mid(begin, i - begin);
			if(l.GetCount() && l[l.GetCount() - 1] == '\r')
				l = l.Left(l.GetCount() - 1);
			lines.Add(l);
			begin = i + 1;
		}

	for(int i = 0; i < lines.GetCount(); i++) {
		String line = TrimLeft(lines[i]);
		if(line.IsEmpty() || line[0] == '#' || line[0] == '!')
			continue;

		String logical = line;
		while(EndsWithOddBackslashes(logical) && i + 1 < lines.GetCount())
			logical = logical.Left(logical.GetCount() - 1) + TrimLeft(lines[++i]);

		const char* p = logical;
		const char* e = p + logical.GetCount();
		const char* ks = p;
		while(p < e && *p != '=' && *p != ':' && !IsBlank(*p)) {
			if(*p == '\\' && p + 1 < e) p++;
			p++;
		}
		const char* ke = p;
		while(p < e && IsBlank(*p)) p++;
		if(p < e && (*p == '=' || *p == ':')) p++;
		while(p < e && IsBlank(*p)) p++;

		String key = Unescape(ks, ke);
		if(key.IsEmpty())
			continue;
		Set(key, Unescape(p, e));
	}
	return true;
}

bool Properties::LoadFile(const String& path)
{
	String text = Upp::LoadFile(path);
	if(IsNull(text))
		return false;
	return Load(text);
}

String Properties::Save() const
{
	String r;
	for(int i = 0; i < map.GetCount(); i++)
		r << Escape(map.GetKey(i), true) << "=" << Escape(map[i], false) << "\n";
	return r;
}

bool Properties::SaveFile(const String& path) const
{
	return Upp::SaveFile(path, Save());
}

bool Properties::Has(const String& key) const
{
	return map.Find(key) >= 0;
}

String Properties::GetString(const String& key, const String& def) const
{
	int i = map.Find(key);
	return i >= 0 ? map[i] : def;
}

double Properties::GetDouble(const String& key, double def) const
{
	int i = map.Find(key);
	if(i < 0) return def;
	const String& s = map[i];
	char* end = nullptr;
	double v = std::strtod(s, &end);
	if(end == (const char*)s || *end != '\0') return def;
	return v;
}

int Properties::GetInt(const String& key, int def) const
{
	int i = map.Find(key);
	if(i < 0) return def;
	const String& s = map[i];
	char* end = nullptr;
	long v = std::strtol(s, &end, 10);
	if(end == (const char*)s || *end != '\0') return def;
	return (int)v;
}

bool Properties::GetBool(const String& key, bool def) const
{
	int i = map.Find(key);
	if(i < 0) return def;
	String s = ToLower(TrimBoth(map[i]));
	if(s == "true" || s == "yes" || s == "1") return true;
	if(s == "false" || s == "no" || s == "0") return false;
	return def;
}

void Properties::Set(const String& key, const String& value)
{
	int i = map.Find(key);
	if(i >= 0) map[i] = value;
	else map.Add(key, value);
}

void Properties::Remove(const String& key)
{
	int i = map.Find(key);
	if(i >= 0) map.Remove(i);
}

Vector<String> Properties::Keys(const String& prefix) const
{
	Vector<String> r;
	for(int i = 0; i < map.GetCount(); i++)
		if(map.GetKey(i).StartsWith(prefix))
			r.Add(map.GetKey(i));
	return r;
}

void Properties::Merge(const Properties& other)
{
	for(int i = 0; i < other.map.GetCount(); i++)
		Set(other.map.GetKey(i), other.map[i]);
}

bool PersonalityParameters::ParseKey(const String& key, String& module, String& name, String& field)
{
	// F<digits>.<NAME>.<value|description>
	if(key.GetCount() < 2 || key[0] != 'F') return false;
	int dot1 = key.Find('.');
	if(dot1 < 2) return false;
	for(int i = 1; i < dot1; i++)
		if(!IsDigit(key[i])) return false;
	int dot2 = key.Find('.', dot1 + 1);
	if(dot2 < 0 || dot2 == dot1 + 1) return false;
	String n = key.Mid(dot1 + 1, dot2 - dot1 - 1);
	for(int i = 0; i < n.GetCount(); i++)
		if(!(IsUpper(n[i]) || IsDigit(n[i]) || n[i] == '_')) return false;
	String f = key.Mid(dot2 + 1);
	if(f != "value" && f != "description") return false;
	module = key.Left(dot1);
	name = n;
	field = f;
	return true;
}

PersonalityParameters PersonalityParameters::FromProperties(const Properties& props)
{
	PersonalityParameters r;
	for(const String& key : props.Keys()) {
		String module, name, field;
		if(!ParseKey(key, module, name, field) || field != "value") continue;
		String description = props.GetString(module + "." + name + ".description");
		r.Set(module, name, props.GetString(key), description);
	}
	return r;
}

Properties PersonalityParameters::ToProperties() const
{
	Properties p;
	for(const PersonalityParameter& pp : items) {
		p.Set(pp.module + "." + pp.name + ".value", pp.value);
		if(pp.description.GetCount())
			p.Set(pp.module + "." + pp.name + ".description", pp.description);
	}
	return p;
}

const PersonalityParameter* PersonalityParameters::Find(const String& module, const String& name) const
{
	for(const PersonalityParameter& pp : items)
		if(pp.module == module && pp.name == name) return &pp;
	return nullptr;
}

double PersonalityParameters::GetDouble(const String& module, const String& name, double def) const
{
	const PersonalityParameter* pp = Find(module, name);
	if(!pp) return def;
	char* end = nullptr;
	double v = std::strtod(pp->value, &end);
	if(end == (const char*)pp->value || *end != '\0') return def;
	return v;
}

void PersonalityParameters::Set(const String& module, const String& name, const String& value, const String& description)
{
	for(PersonalityParameter& pp : items)
		if(pp.module == module && pp.name == name) {
			pp.value = value;
			if(description.GetCount()) pp.description = description;
			return;
		}
	PersonalityParameter& pp = items.Add();
	pp.module = module;
	pp.name = name;
	pp.value = value;
	pp.description = description;
}

}

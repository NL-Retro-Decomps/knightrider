// The functions of a section of an ini file that give a value, and add the line when it is not there. They are
// in their own file so that FindEntry stays a call, as in the original. The names are ours.

#include "ini_file.h"

#include <stdio.h>

// The growth of one added line: by the count or by one, whichever is more.
template <>
inline int DaviArray<IniEntry*>::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (extra < m_count ? m_count : extra);
    if (capacity > 0x1fffffff) {
        capacity = 0x1fffffff;
    }
    return capacity;
}

// The same as IniSection::FindOrAdd, but with the plain Add, whose growing stays calls. How the source was
// written to get this is not known. The two copies differ only in how hard the compiler is asked to put them in
// place.
static inline IniEntry* FindOrAddPlain(IniSection& p_section, const char* p_key, const char* p_default)
{
    IniEntry* entry = p_section.FindEntry(p_key);
    if (!entry) {
        entry = new IniEntry(p_key, p_default);
        p_section.m_entries.Add(entry);
    }
    return entry;
}

static __forceinline IniEntry* FindOrAddForced(IniSection& p_section, const char* p_key, const char* p_default)
{
    IniEntry* entry = p_section.FindEntry(p_key);
    if (!entry) {
        entry = new IniEntry(p_key, p_default);
        p_section.m_entries.Add(entry);
    }
    return entry;
}

// FUNCTION: KNIGHTRIDER 0x004dcf60
DaviString IniSection::GetString(const char* p_key, const char* p_default)
{
    return FindOrAddForced(*this, p_key, p_default)->Value();
}

// FUNCTION: KNIGHTRIDER 0x004dd0d0
DaviString IniSection::GetString(const char* p_key, const DaviString& p_default)
{
    return FindOrAddForced(*this, p_key, p_default.Text())->Value();
}

// FUNCTION: KNIGHTRIDER 0x004dd240
bool IniSection::GetBoolOrAdd(const char* p_key, bool p_default)
{
    DaviString value(strchr(FindOrAddPlain(*this, p_key, p_default ? "1" : "0")->m_text.Text(), '=') + 1);
    return value.ToBool();
}

// FUNCTION: KNIGHTRIDER 0x004dd3d0
float IniSection::GetFloatOrAdd(const char* p_key, float p_default)
{
    char text[64];
    sprintf(text, "%.*f", 2, p_default);
    DaviString value(strchr(FindOrAddPlain(*this, p_key, text)->m_text.Text(), '=') + 1);
    return value.ToFloat();
}

// FUNCTION: KNIGHTRIDER 0x004dd560
int IniSection::GetIntOrAdd(const char* p_key, int p_default)
{
    char text[64];
    sprintf(text, "%d", p_default);
    DaviString value(strchr(FindOrAddPlain(*this, p_key, text)->m_text.Text(), '=') + 1);
    return value.ToInt();
}

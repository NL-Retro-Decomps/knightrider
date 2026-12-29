// Three functions that work with names. Names with Unk in them, the members and the functions are ours.

#include "davi_string.h"
#include "ini_file.h"

#include <string.h>

// Compares a name that is passed by value.
// FUNCTION: KNIGHTRIDER 0x0053a2a0
int Unk0x0053a2a0(DaviString p_name, int p_unused, const DaviString& p_other)
{
    return _strcmpi(p_name.Text(), p_other.Text());
}

class CUnkOpenedText {
public:
    bool Unk0x004dffe0(const char* p_name); // menu_sound_settings.cpp: the address of a string
};

// The function of the other file is given the string object itself.
inline const char* AsText(const DaviString& p_name)
{
    return reinterpret_cast<const char*>(&p_name);
}

class CUnkKindTable {
public:
    int Unk0x0052a080(IniSection* p_section, void* p_unk);
};

class CUnkSectionReader {
public:
    bool Unk0x0052a390(IniSection* p_section);

    char m_unk0x00[0x08];
    CUnkOpenedText m_names;  // 0x08
    char m_unk0x09[0x14 - 0x09];
    CUnkKindTable m_kinds; // 0x14
    char m_unk0x15[0x2c - 0x15];
    int m_unk0x2c; // 0x2c
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0052a080
int CUnkKindTable::Unk0x0052a080(IniSection* p_section, void* p_unk)
{
    return 0;
}
#pragma auto_inline(on)

// Does not match yet: the result is made a bool in another way.
// FUNCTION: KNIGHTRIDER 0x0052a390
bool CUnkSectionReader::Unk0x0052a390(IniSection* p_section)
{
    if (!m_names.Unk0x004dffe0(AsText(p_section->ReadString("WildCard", "")))) {
        return false;
    }
    int found = m_kinds.Unk0x0052a080(p_section, &m_unk0x2c);
    return found != 0;
}

DaviString Unk0x0048dda0(void* p_node);
DaviString Unk0x0048e3d0(void* p_unk, const char* p_section, const char* p_key, const char* p_default);
int Unk0x0050a850(const DaviString& p_name);

class CUnkKindHolder {
public:
    void Unk0x00502d40(void* p_object);

    char m_unk0x00[0x1c];
    int m_kind; // 0x1c
};

// The kind from the settings wins unless it is unset, or the kind of the name is set and differs.
// Does not match yet: the two strings are kept in each other's slots.
// FUNCTION: KNIGHTRIDER 0x00502d40
void CUnkKindHolder::Unk0x00502d40(void* p_object)
{
    DaviString name = Unk0x0048dda0(p_object);
    DaviString setting = Unk0x0048e3d0(p_object, "glowobject", "lightname", "");
    int fromSetting = Unk0x0050a850(setting);
    int fromName = Unk0x0050a850(name);
    if (fromSetting == fromName) {
        m_kind = fromSetting;
    }
    else if (fromSetting != 0x11 && fromName == 0x11) {
        m_kind = fromSetting;
    }
    else {
        m_kind = fromName;
    }
}

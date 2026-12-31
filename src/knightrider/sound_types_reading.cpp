// Reads the types of sound from the settings of the sounds. All names are ours.

#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

class CLeaf0x004d4460 {
public:
    void Unk0x004d4460(); // leaf_getters_50d.cpp: releases the texts
};

// What one type of sound is. Its constructor is in leaf_methods_six.cpp.
class CUnkTwoTexts {
public:
    CUnkTwoTexts();
    ~CUnkTwoTexts() { reinterpret_cast<CLeaf0x004d4460*>(this)->Unk0x004d4460(); }

    DaviString& Name() { return *reinterpret_cast<DaviString*>(&m_name); }
    DaviString& Path() { return *reinterpret_cast<DaviString*>(&m_path); }
    DaviString& Extra() { return *reinterpret_cast<DaviString*>(&m_extra); }

    char m_unk0x00;       // 0x00
    int m_extra;          // 0x04: a DaviString
    int m_bits;           // 0x08
    float m_unk0x0c;      // 0x0c
    float m_unk0x10;      // 0x10
    int m_unk0x14;        // 0x14
    int m_unk0x18;        // 0x18
    int m_path;           // 0x1c: a DaviString
    int m_name;           // 0x20: a DaviString
    int m_unk0x24;        // 0x24
    int m_unk0x28;        // 0x28
    int m_unk0x2c;        // 0x2c
};

// The numbers of a value (small_families.cpp).
class CUnk0x004dd880 {
public:
    float Unk0x004dd880(int p_unk);
    int Unk0x004dd8b0(int p_unk);
    int Unk0x004dd8e0(int p_unk);
};

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp
};

int Unk0x00484500(); // trivial_methods.cpp: what finds the files

class CUnkBitNames {
public:
    int Unk0x004d3270(const DaviString& p_names); // named_bits.cpp
};

class CUnk0x004d4790 {
public:
    void Unk0x004d4600(class CDaviIniFile* p_file, const class DaviString& p_folder, void* p_other);
    void Unk0x004d44e0(const CUnkTwoTexts& p_type);

    char m_unk0x00;
};

// GLOBAL: KNIGHTRIDER 0x00613978
extern const char* g_unk0x00613978 = "SndTypes";

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004d44e0
void CUnk0x004d4790::Unk0x004d44e0(const CUnkTwoTexts& p_type)
{
}
#pragma auto_inline(on)

static inline CDaviSettingInfo* Entry(IniSection* p_section, int p_index)
{
    return reinterpret_cast<CDaviSettingInfo*>(p_section->m_entries[p_index]);
}

static inline CUnk0x004dd880* Numbers(IniSection* p_section, int p_index)
{
    return reinterpret_cast<CUnk0x004dd880*>(p_section->m_entries[p_index]);
}

// FUNCTION: KNIGHTRIDER 0x004d4600
void CUnk0x004d4790::Unk0x004d4600(CDaviIniFile* p_file, const DaviString& p_folder, void* p_other)
{
    IniSection* section = reinterpret_cast<IniSection*>(
        reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210(g_unk0x00613978));
    int count = section->GetIntOrAdd("Count", 0);
    for (int i = 0; i < count; i++) {
        CUnkTwoTexts type;
        type.Name() = Entry(section, i)->Unk0x004dd930(0);
        DaviString file = Entry(section, i)->Unk0x004dd930(1);
        DaviString path =
            reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(file, p_folder);
        type.Path() = path;
        type.m_unk0x00 = static_cast<char>(Numbers(section, i)->Unk0x004dd8e0(2));
        type.m_unk0x14 = Numbers(section, i)->Unk0x004dd8b0(3);
        type.m_unk0x18 = Numbers(section, i)->Unk0x004dd8b0(4);
        CUnk0x004dd880* entry = Numbers(section, i);
        float outer = entry->Unk0x004dd880(5);
        float inner = entry->Unk0x004dd880(6);
        type.m_unk0x0c = inner * inner;
        type.m_unk0x10 = outer * outer;
        type.Extra() = Entry(section, i)->Unk0x004dd930(7);
        type.m_unk0x24 = Numbers(section, i)->Unk0x004dd8b0(8);
        type.m_bits = reinterpret_cast<CUnkBitNames*>(p_other)->Unk0x004d3270(type.Extra());
        Unk0x004d44e0(type);
    }
}

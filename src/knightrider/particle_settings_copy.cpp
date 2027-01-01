// A copy of the settings of a particle system. CEffectParticleSystemSettings and CDaviRCCopyAble are the game's names
// (from its RTTI); the others are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CDaviIniFile;
class CUnkMarked;
class CUnkKeptThing;
class CUnkKeptCounted;
class CFixedProperty;
struct IniUse;

// The linker kept one copy of equal functions, so these members have the types of the files with those copies.
template <>
class DaviArray<IniUse*> {
public:
    DaviArray(); // ini_statistics.cpp

    void* m_items;  // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

template <>
class DaviArray<CDaviRCPtr<CUnkKeptThing> > {
public:
    void operator=(const DaviArray<CDaviRCPtr<CUnkKeptThing> >& p_other); // row_growth_and_walks.cpp
};

template <>
class DaviArray<CDaviRCPtr<CUnkKeptCounted> > {
public:
    void operator=(const DaviArray<CDaviRCPtr<CUnkKeptCounted> >& p_other); // row_growth_and_walks.cpp
};

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    CDaviRCPtr() : m_object(0) {}
    void operator=(const CDaviRCPtr<CFixedProperty>& p_other); // ini_file_system.cpp

    CFixedProperty* m_object; // 0x00
};

typedef CDaviRCPtr<CDaviRC> CUnkChunkHeld;
void Unk0x004a8db0(CUnkChunkHeld* p_first, CUnkChunkHeld* p_last); // race_chunk_destructor.cpp

template <class T>
class CUnkSettingRow : public DaviArray<IniUse*> {
public:
    void operator=(const CUnkSettingRow<T>& p_other)
    {
        *reinterpret_cast<DaviArray<CDaviRCPtr<T> >*>(this) =
            reinterpret_cast<const DaviArray<CDaviRCPtr<T> >&>(p_other);
    }
    void Empty()
    {
        CUnkChunkHeld* items = static_cast<CUnkChunkHeld*>(m_items);
        Unk0x004a8db0(items, items + m_count);
        m_count = 0;
    }
};

class CUnkStartable;

class CUnkCloner {
public:
    CUnkStartable* Unk0x004b84d0(); // tiny_calls2.cpp
};

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_value); // leaf_methods_assignments.cpp
};

class CUnkLaunchPads {
public:
    void Unk0x004f64e0(void* p_unk, CDaviIniFile* p_file); // sound_and_pad_settings.cpp
};

// A counted object that can be copied: the copy keeps its own count.
class CDaviRCCopyAble {
public:
    CDaviRCCopyAble() : m_refs(0) {}
    virtual ~CDaviRCCopyAble();
    void operator=(const CDaviRCCopyAble& p_other) {}

    int m_refs; // 0x04
};

class CEffectParticleSystemSettings : public CDaviRCCopyAble {
public:
    CEffectParticleSystemSettings() {}
    virtual ~CEffectParticleSystemSettings();

    CEffectParticleSystemSettings* Unk0x004f7310(void* p_unk, CDaviIniFile* p_file, int p_last);

    CDaviRCPtr<CFixedProperty> m_owner;       // 0x08
    int m_unk0x0c;                            // 0x0c
    float m_unk0x10;                          // 0x10
    CDaviRCPtr<CFixedProperty> m_unk0x14;     // 0x14
    int m_unk0x18;                            // 0x18
    CUnkSettingRow<CUnkKeptThing> m_unk0x1c;  // 0x1c
    CDaviRCPtr<CFixedProperty> m_unk0x28;     // 0x28
    CDaviRCPtr<CFixedProperty> m_unk0x2c;     // 0x2c
    CDaviRCPtr<CFixedProperty> m_unk0x30;     // 0x30
    CDaviRCPtr<CFixedProperty> m_skin;        // 0x34
    int m_unk0x38;                            // 0x38
    float m_unk0x3c;                          // 0x3c
    float m_unk0x40;                          // 0x40
    float m_unk0x44;                          // 0x44
    float m_unk0x48;                          // 0x48
    float m_unk0x4c;                          // 0x4c
    float m_unk0x50;                          // 0x50
    float m_unk0x54;                          // 0x54
    float m_unk0x58;                          // 0x58
    float m_unk0x5c;                          // 0x5c
    int m_unk0x60;                            // 0x60
    CUnkSettingRow<CUnkKeptCounted> m_events; // 0x64
    bool m_unk0x70;                           // 0x70
    bool m_unk0x71;                           // 0x71
    bool m_unk0x72;                           // 0x72
    int m_unk0x74;                            // 0x74
    int m_unk0x78;                            // 0x78
    int m_unk0x7c;                            // 0x7c
    float m_unk0x80;                          // 0x80
    float m_unk0x84;                          // 0x84
    float m_unk0x88;                          // 0x88
    float m_unk0x8c;                          // 0x8c
    float m_unk0x90;                          // 0x90
    float m_unk0x94;                          // 0x94
    float m_unk0x98;                          // 0x98
    float m_unk0x9c;                          // 0x9c
    int m_unk0xa0;                            // 0xa0
    CUnkSettingRow<CUnkKeptCounted> m_pads;   // 0xa4
};

// The copy reads launch pads of its own and gets its own curve.
// FUNCTION: KNIGHTRIDER 0x004f7310
CEffectParticleSystemSettings* CEffectParticleSystemSettings::Unk0x004f7310(
    void* p_unk, CDaviIniFile* p_file, int p_last)
{
    CEffectParticleSystemSettings* copy = new CEffectParticleSystemSettings;
    *copy = *this;
    copy->m_pads.Empty();
    reinterpret_cast<CUnkLaunchPads*>(copy)->Unk0x004f64e0(p_unk, p_file);
    if (m_unk0x14.m_object) {
        reinterpret_cast<CUnk0x004c5b50*>(&copy->m_unk0x14)
            ->Unk0x004c5b50(
                reinterpret_cast<CUnkMarked*>(reinterpret_cast<CUnkCloner*>(m_unk0x14.m_object)->Unk0x004b84d0()));
    }
    else {
        reinterpret_cast<CUnk0x004c5b50*>(&copy->m_unk0x14)->Unk0x004c5b50(0);
    }
    return copy;
}

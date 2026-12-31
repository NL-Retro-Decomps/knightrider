// The destructor of CAudibleVehicle. The class names with CAudible are the game's (from its RTTI); the other names
// are ours. CDaviRC is declared here without bodies, so that Release stays a call.

#include "davi_array.h"
#include "davi_string.h"

class CDaviRC {
public:
    void Release();

    virtual ~CDaviRC();

    int Refs() const { return m_refs; }

    int m_refs; // 0x04
};

// The object behind a proxy, and what stands between them.
class CUnkAudibleTarget {
public:
    virtual void Delete(int p_flags);

    CDaviRC* m_proxy; // 0x04
};

// Counted like CDaviRC, with the count marked before the object goes.
class CUnkAudibleProxy {
public:
    virtual ~CUnkAudibleProxy();

    __forceinline void Drop()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs;                  // 0x04
    CUnkAudibleTarget* m_object; // 0x08
};

// A pointer that has its object deleted when only one other still keeps it.
struct CUnkAudibleTargetPointer {
    ~CUnkAudibleTargetPointer()
    {
        if (m_proxy && m_proxy->m_object) {
            CUnkAudibleTarget* object = m_proxy->m_object;
            if (object->m_proxy && object->m_proxy->Refs() - 1 == 1) {
                object->Delete(1);
            }
        }
        if (m_proxy) {
            m_proxy->Drop();
        }
    }

    CUnkAudibleProxy* m_proxy; // 0x00
};

struct IniEntry;
template <>
class DaviArray<IniEntry*> {
public:
    ~DaviArray() { Clear(true); }
    void Clear(bool p_free);

    IniEntry** m_items; // 0x00
    int m_count;        // 0x04
    int m_capacity;     // 0x08
};

class CUnkAudibleSound {
public:
    virtual ~CUnkAudibleSound();
};

struct CUnkAudibleSounds : public DaviArray<CUnkAudibleSound*> {
    void DeleteAll()
    {
        for (int i = 0; i < m_count; i++) {
            if (m_items[i]) {
                delete m_items[i];
                m_items[i] = 0;
            }
        }
    }
};

class CUnkVehiclePart {
public:
    ~CUnkVehiclePart(); // short_destructors.cpp

    int m_unk0x00[3];
};

// Its destructor is the compiler's own.
struct CUnkPartGroup {
    CUnkVehiclePart m_unk0x00;
    CUnkVehiclePart m_unk0x0c;
    CUnkVehiclePart m_unk0x18;
    CUnkVehiclePart m_unk0x24;
    CUnkVehiclePart m_unk0x30;
    CUnkVehiclePart m_unk0x3c;
    CUnkVehiclePart m_unk0x48;
    CUnkVehiclePart m_unk0x54;
    CUnkVehiclePart m_unk0x60;
    CUnkVehiclePart m_unk0x6c;
    CUnkVehiclePart m_unk0x78;
    CUnkVehiclePart m_unk0x84;
    CUnkVehiclePart m_unk0x90;
    CUnkVehiclePart m_unk0x9c;
    CUnkVehiclePart m_unk0xa8;
    CUnkVehiclePart m_unk0xb4;
    int m_unk0xc0[6];
};

// Its destructor is the compiler's own too.
struct CUnkPartGroups {
    DaviArray<CUnkPartGroup> m_groups; // 0x00
    int m_unk0x0c;
    DaviString m_unk0x10; // 0x10
    DaviString m_unk0x14; // 0x14
    int m_unk0x18[2];
};

// SYNTHETIC: KNIGHTRIDER 0x00518dc0
// CUnkPartGroups::`scalar deleting destructor'

// The program calls the destructor of a group here: it lies further in than the compiler puts code in place.
// These steps stand for the calls in between; they are ours.
inline void DestroyGroups0(CUnkPartGroups* p_from, CUnkPartGroups* p_end)
{
    for (; p_from != p_end; p_from++) {
        p_from->~CUnkPartGroups();
    }
}
inline void DestroyGroups1(CUnkPartGroups* p_from, CUnkPartGroups* p_end)
{
    DestroyGroups0(p_from, p_end);
}
inline void DestroyGroups2(CUnkPartGroups* p_from, CUnkPartGroups* p_end)
{
    DestroyGroups1(p_from, p_end);
}
inline void DestroyGroups3(CUnkPartGroups* p_from, CUnkPartGroups* p_end)
{
    DestroyGroups2(p_from, p_end);
}
inline void DestroyGroups4(CUnkPartGroups* p_from, CUnkPartGroups* p_end)
{
    DestroyGroups3(p_from, p_end);
}
template <>
inline void DestroyItems<CUnkPartGroups>(CUnkPartGroups* p_from, CUnkPartGroups* p_end)
{
    DestroyGroups4(p_from, p_end);
}

class CAudibleVehicleEngine {
public:
    virtual ~CAudibleVehicleEngine();

    char m_unk0x04[0x80 - 4];
};

class CAudibleVehicleSkid {
public:
    virtual ~CAudibleVehicleSkid();

    char m_unk0x04[0x28 - 4];
};

class CAudibleVehicleHorn {
public:
    virtual ~CAudibleVehicleHorn();

    char m_unk0x04[0x1c - 4];
};

class CAudibleVehicleEngineOnFire {
public:
    virtual ~CAudibleVehicleEngineOnFire();

    char m_unk0x04[0x2c - 4];
};

class CAudibleVehicleTurbo {
public:
    virtual ~CAudibleVehicleTurbo();

    char m_unk0x04[0x10 - 4];
};

// VTABLE: KNIGHTRIDER 0x00614aec
class CAudibleVehicle {
public:
    virtual ~CAudibleVehicle();

    char m_unk0x04[0x4];
    CUnkAudibleTargetPointer m_target; // 0x08
    char m_unk0x0c[0x14 - 0x0c];
    CUnkAudibleSounds m_sounds; // 0x14
    char m_unk0x20[0x10];
    void* m_block; // 0x30
    char m_unk0x34[0x8];
    CAudibleVehicleEngine m_engine;    // 0x3c
    DaviArray<CUnkPartGroups> m_rows;  // 0xbc
    char m_unk0xc8[0xd8 - 0xc8];
    DaviArray<IniEntry*> m_first;  // 0xd8
    DaviArray<IniEntry*> m_second; // 0xe4
    char m_unk0xf0[0xfc - 0xf0];
    DaviString m_name; // 0xfc
    char m_unk0x100[0x4];
    CAudibleVehicleSkid m_skid;                // 0x104
    CAudibleVehicleHorn m_horn;                // 0x12c
    CAudibleVehicleEngineOnFire m_engineFire; // 0x148
    CAudibleVehicleTurbo m_turbo;              // 0x174
};

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x004fbac0
CAudibleVehicle::~CAudibleVehicle()
{
    if (m_block) {
        operator delete(m_block);
    }
    m_sounds.DeleteAll();
    m_sounds.Clear(true);
    CDaviRC* held = reinterpret_cast<CDaviRC*>(m_target.m_proxy);
    if (held) {
        held->Release();
    }
    m_target.m_proxy = 0;
}

#pragma auto_inline(on)

// SYNTHETIC: KNIGHTRIDER 0x004fbaa0
// CAudibleVehicle::`scalar deleting destructor'

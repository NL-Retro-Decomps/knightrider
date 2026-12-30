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

struct CUnkAudibleRow {
    ~CUnkAudibleRow();

    char m_unk0x00[0x20];
};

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
    DaviArray<CUnkAudibleRow> m_rows;  // 0xbc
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

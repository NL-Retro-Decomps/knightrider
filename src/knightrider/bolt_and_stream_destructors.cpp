// Deleting destructors of an effect with rows of numbers and entries, and of a streamed row of waypoints. They are
// likely the bolt and NiDaviWaypointsStreamable; the names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#pragma auto_inline(off)

// A counted object without the -1 on its release.
class CUnkSharedBeam {
public:
    virtual ~CUnkSharedBeam();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkRowEntry {
    char m_unk0x00[0x18];
};

void Unk0x004fb5a0(CUnkRowEntry* p_first, CUnkRowEntry* p_last); // entry_row_and_marks.cpp

struct CUnkBoltRow {
    CUnkBoltRow() : m_items(0), m_count(0), m_capacity(0) {}
    ~CUnkBoltRow()
    {
        Unk0x004fb5a0(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CUnkRowEntry* m_items;
    int m_count;
    int m_capacity;
};

class CDaviGameObject {
public:
    virtual ~CDaviGameObject(); // game_object_forward.cpp

    char m_unk0x04[0xc4];
};

class CUnkBeamEffect : public CDaviGameObject {
public:
    CUnkBeamEffect();

    DaviString m_name;                       // 0xc8
    int m_unk0xcc;                           // 0xcc
    CDaviRCPtr<CDaviRC> m_owner;             // 0xd0
    CDaviRCPtr<CUnkSharedBeam> m_first;      // 0xd4
    CDaviRCPtr<CUnkSharedBeam> m_second;     // 0xd8
    int m_unk0xdc[3];                        // 0xdc
    CUnkBoltRow m_entries;                   // 0xe8
    DaviArray<int> m_points;                 // 0xf4
    DaviArray<int> m_offsets;                // 0x100
    DaviArray<int> m_times;                  // 0x10c
};

// SYNTHETIC: KNIGHTRIDER 0x004ec720
// CUnkBeamEffect::`scalar deleting destructor'

// Only here so that the compiler writes the table and the deleting destructor.
CUnkBeamEffect::CUnkBeamEffect()
{
}

class CUnkStreamBase {
public:
    virtual ~CUnkStreamBase();

    char m_unk0x04[0xdc];
};

class CUnkStreamPoint {
public:
    virtual ~CUnkStreamPoint();
};

// VTABLE: KNIGHTRIDER 0x00612b9c
class NiDaviWaypointsStreamable : public CUnkStreamBase {
public:
    NiDaviWaypointsStreamable();
    virtual ~NiDaviWaypointsStreamable()
    {
        if (m_points) {
            for (int i = 0; i < m_points->Count(); i++) {
                delete (*m_points)[i];
            }
            delete m_points;
        }
    }

    DaviArray<CUnkStreamPoint*>* m_points; // 0xe0
};

// SYNTHETIC: KNIGHTRIDER 0x004b1fc0
// NiDaviWaypointsStreamable::`scalar deleting destructor'

// Only here so that the compiler writes the table and the deleting destructor.
NiDaviWaypointsStreamable::NiDaviWaypointsStreamable()
{
}

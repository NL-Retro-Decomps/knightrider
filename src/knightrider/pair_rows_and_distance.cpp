// The release of an object's two rows, and a step that waits until something has moved far enough. The names are
// ours.

#include <math.h>

#include "davi_rc.h"
#include "davi_rc_ptr.h"

struct CUnkPointerPair {
    CDaviRCPtr<CDaviRC> m_first;
    CDaviRCPtr<CDaviRC> m_second;
};

typedef CDaviRCPtr<CDaviRC> CUnkChunkHeld;

void Unk0x004a8db0(CUnkChunkHeld* p_first, CUnkChunkHeld* p_last);     // race_chunk_destructor.cpp
void Unk0x004b4360(CUnkPointerPair* p_first, CUnkPointerPair* p_last); // leaf_methods_twelve.cpp

struct CUnkHeldRow {
    ~CUnkHeldRow()
    {
        Unk0x004a8db0(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CUnkChunkHeld* m_items;
    int m_count;
    int m_capacity;
};

struct CUnkPairRow {
    ~CUnkPairRow()
    {
        Unk0x004b4360(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CUnkPointerPair* m_items;
    int m_count;
    int m_capacity;
};

// Counts its users itself; its release does not mark the count.
class CUnkPlainShared {
public:
    virtual ~CUnkPlainShared();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkPlainHandle {
    ~CUnkPlainHandle()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkPlainShared* m_object;
};

struct CUnkTrackInfo {
    CUnkPlainHandle m_held; // 0x00
    CUnkHeldRow m_first;        // 0x04
    char m_unk0x10[0x1c - 0x10];
    CUnkPairRow m_pairs; // 0x1c
};

class CUnkTrackOwner {
public:
    ~CUnkTrackOwner();

    CUnkPlainHandle m_held; // 0x00
    char m_unk0x04[0x1c - 0x04];
    CUnkTrackInfo* m_info; // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x004acb30
CUnkTrackOwner::~CUnkTrackOwner()
{
    delete m_info;
    m_info = 0;
}

class CUnk0x0050df10 {
public:
    bool Unk0x0050df10();
};

struct CUnkSpot {
    float m_x;
    float m_y;
    float m_z;

    CUnkSpot operator-(const CUnkSpot& p_other) const
    {
        CUnkSpot result;
        result.m_x = m_x - p_other.m_x;
        result.m_y = m_y - p_other.m_y;
        result.m_z = m_z - p_other.m_z;
        return result;
    }

    float Length() const { return static_cast<float>(sqrt(m_x * m_x + m_y * m_y + m_z * m_z)); }
};

struct CUnkMovingObject {
    char m_unk0x00[0x1f8];
    CUnkSpot m_position; // 0x1f8
};

struct CUnkMovingHolder {
    char m_unk0x00[0x08];
    CUnkMovingObject* m_object; // 0x08
};

struct CUnkStepTime {
    int m_unk0x00;
    float m_seconds; // 0x04
};

class CUnkStillnessWatch {
public:
    void Unk0x0050df40(const CUnkStepTime* p_step);

    char m_unk0x00[0xc8];
    float m_distance; // 0xc8
    char m_unk0xcc[0xdc - 0xcc];
    CUnkMovingHolder* m_watched; // 0xdc
    int m_mode;                  // 0xe0
    CUnkSpot m_from;             // 0xe4
    float m_still;               // 0xf0
    float m_waited;              // 0xf4
};

// Counts how long the watched object has stayed near one spot.
// FUNCTION: KNIGHTRIDER 0x0050df40
void CUnkStillnessWatch::Unk0x0050df40(const CUnkStepTime* p_step)
{
    if (m_mode != 1) {
        m_waited = 0;
        m_still = 0;
        return;
    }
    if (reinterpret_cast<CUnk0x0050df10*>(this)->Unk0x0050df10()) {
        m_waited += p_step->m_seconds;
        m_still = 0;
        return;
    }
    CUnkSpot* position = &m_watched->m_object->m_position;
    m_waited = 0;
    if ((*position - m_from).Length() > m_distance) {
        m_from = *position;
        m_still = 0;
        return;
    }
    m_still += p_step->m_seconds;
}

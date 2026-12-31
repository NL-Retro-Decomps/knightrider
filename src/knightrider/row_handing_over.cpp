// Two methods that look at what a row holds and then empty it, as CAICheapTrafficVehicleType does
// (object_factories3.cpp). All names are ours, but CDaviRC, the game's.

#include "davi_array.h"
#include "davi_rc.h"

bool Unk0x0048ea80(void* p_object, void* p_unk); // kind_and_state_steps.cpp

// A counted object that goes without the count being marked.
class CUnkHandedOver : public CDaviRC {
public:
    void Drop()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }
};

class CUnkHandedOverPtr {
public:
    CUnkHandedOverPtr() : m_object(0) {}
    ~CUnkHandedOverPtr()
    {
        if (m_object) {
            m_object->Drop();
        }
    }
    CUnkHandedOver* Get() const { return m_object; }

private:
    CUnkHandedOver* m_object; // 0x00
};

struct CUnkHandOverTarget {
    void* Where() const
    {
        return *reinterpret_cast<void* const*>(
            static_cast<const char*>(*reinterpret_cast<void* const*>(m_unk0x00 + 8)) + 0xc);
    }

    char m_unk0x00[0x0c];
};

class CUnkRowHandingOver {
public:
    void Unk0x005281e0(CUnkHandOverTarget* p_target);

    char m_unk0x00[0x54];
    DaviArray<CUnkHandedOverPtr> m_row; // 0x54
};

class CUnkPhysicsHandingOver {
public:
    void Unk0x004be320(CUnkHandOverTarget* p_target);

    char m_unk0x00[0x34];
    DaviArray<CUnkHandedOverPtr> m_row; // 0x34
    char m_unk0x40[0x4c - 0x40];
    bool m_on; // 0x4c
};

// FUNCTION: KNIGHTRIDER 0x005281e0
void CUnkRowHandingOver::Unk0x005281e0(CUnkHandOverTarget* p_target)
{
    void* where = p_target->Where();
    for (int i = 0; i < m_row.Count(); i++) {
        Unk0x0048ea80(m_row[i].Get(), where);
    }
    m_row.Clear(true);
}

// FUNCTION: KNIGHTRIDER 0x004be320
void CUnkPhysicsHandingOver::Unk0x004be320(CUnkHandOverTarget* p_target)
{
    if (m_on) {
        void* where = p_target->Where();
        for (int i = 0; i < m_row.Count(); i++) {
            Unk0x0048ea80(m_row[i].Get(), where);
        }
        m_row.Clear(true);
    }
}

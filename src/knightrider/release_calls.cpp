// Functions that call CDaviRC::Release, where most others have it put in place. The class names with CUnk are ours.

#define DAVI_RC_CALLS_RELEASE

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CUnkUpdateObject {
public:
    virtual ~CUnkUpdateObject();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CLeaf0x00515cb0 {
    CLeaf0x00515cb0(); // in leaf_getters_100d.cpp

    DaviArray<CDaviRCPtr<CDaviRC> > m_unk0x00;
    int m_unk0x0c[2];
    CDaviRCPtr<CUnkUpdateObject> m_unk0x14;
};

// SYNTHETIC: KNIGHTRIDER 0x00515f00
// CVehicleUpdateStateBase::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x0061537c
class CVehicleUpdateStateBase : public CDaviRC {
public:
    CVehicleUpdateStateBase(void* p_vehicle, void* p_unk);

    CLeaf0x00515cb0 m_unk0x08;
    int m_unk0x20;
    float m_unk0x24;
    int m_unk0x28;
    float m_unk0x2c;
    int m_unk0x30;
    void* m_vehicle; // 0x34
};

void Unk0x005166d0(void* p_unk);

// FUNCTION: KNIGHTRIDER 0x00515eb0
CVehicleUpdateStateBase::CVehicleUpdateStateBase(void* p_vehicle, void* p_unk)
    : m_unk0x20(0), m_unk0x24(-1.0f), m_unk0x28(0), m_unk0x2c(-1.0f), m_unk0x30(0), m_vehicle(p_vehicle)
{
    Unk0x005166d0(p_unk);
}

struct CUnkNoMembers {};

// A row of counted pointers that copies itself in memory of exactly its size.
struct CUnkPointerRow : public CUnkNoMembers, public DaviArray<CDaviRCPtr<CDaviRC> > {
    CUnkPointerRow(const CUnkPointerRow& p_other) : CUnkNoMembers(p_other)
    {
        int count = p_other.m_count;
        if (count) {
            m_items = (CDaviRCPtr<CDaviRC>*) operator new(count * sizeof(CDaviRCPtr<CDaviRC>));
            m_capacity = count;
            CopyItems(p_other.m_items, p_other.m_items + p_other.m_count, m_items);
            m_count = p_other.m_count;
        }
    }
};

// Moves rows of counted pointers to memory that holds none yet, and gives the end of the copy.
// FUNCTION: KNIGHTRIDER 0x004c94c0
CUnkPointerRow* Unk0x004c94c0(CUnkPointerRow* p_from, CUnkPointerRow* p_end, CUnkPointerRow* p_to)
{
    for (; p_from != p_end; p_from++) {
        new (p_to) CUnkPointerRow(*p_from);
        p_from->~CUnkPointerRow();
        p_to++;
    }
    return p_to;
}

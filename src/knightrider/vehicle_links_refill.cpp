// Filling the rows of links of a vehicle anew. CVehicleBase, CDaviObjectWithRefProp, CDaviGameState and CDaviRCPtr are the
// game's names (from its RTTI and templates), the others are ours.

#include "davi_array.h"

class CDaviGameState;
class NiNode;

// Both functions of counted pointers below are ones that the linker kept for several kinds of pointer.
template <class T>
class CDaviRCPtr;

template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other); // 0x004b4340

    CDaviGameState* m_object;
};

template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // 0x00490050
    ~CDaviRCPtr();

    NiNode* m_object;
};

struct CUnkLinked {
    int m_unk0x00;
    int m_refs; // 0x04
};

class CDaviObjectWithRefProp {
public:
    void Unk0x004da6b0(); // ref_prop_on_demand.cpp: makes the property when there is none

    CUnkLinked* Proxy()
    {
        Unk0x004da6b0();
        return m_proxy;
    }

    int m_unk0x00;
    CUnkLinked* m_proxy; // 0x04
};

struct CUnkLinkHandle {
    CUnkLinkHandle(CDaviObjectWithRefProp* p_object) : m_object(!p_object ? 0 : p_object->Proxy())
    {
        if (m_object) {
            m_object->m_refs++;
        }
    }
    ~CUnkLinkHandle();

    CUnkLinked* m_object; // 0x00
};

class CUnkVehicleLink {
public:
    ~CUnkVehicleLink();                         // vehicle_link_destructor.cpp
    void Unk0x005167b0(CUnkLinkHandle p_value); // vehicle_link_destructor.cpp: takes another object

    CUnkLinked* m_object; // 0x00
    void* m_target;       // 0x04
};

// The same handle, with the counting called instead of put in place.
struct CUnkCalledHandle {
    CUnkCalledHandle(CDaviObjectWithRefProp* p_object)
        : m_object(!p_object ? 0 : reinterpret_cast<NiNode*>(p_object->Proxy()))
    {
    }
    ~CUnkCalledHandle();

    CDaviRCPtr<NiNode> m_object; // 0x00
};

typedef void (CUnkVehicleLink::*CUnkTakeCalled)(CUnkCalledHandle);

void Unk0x00518390(CUnkVehicleLink* p_first, CUnkVehicleLink* p_last); // vehicle_link_destructor.cpp

struct CUnkPair8 {
    CUnkPair8(); // static_arrays.cpp

    int m_unk0x00;
    int m_unk0x04;
};

// A link that is not linked yet.
struct CUnkEmptyLink : public CUnkPair8 {
    ~CUnkEmptyLink() { reinterpret_cast<CUnkVehicleLink*>(this)->~CUnkVehicleLink(); }
};

struct CUnkNothing {};

struct CUnkKeyed : public CUnkNothing {
    CUnkKeyed(const CUnkKeyed& p_other); // state_steps_and_releases.cpp: the copy of a link

    int m_hold;  // 0x00
    int m_value; // 0x04
};

// The same copy, put in place.
struct CUnkCopiedLink : public CUnkNothing {
    CUnkCopiedLink(const CUnkCopiedLink& p_other)
        : CUnkNothing(p_other), m_hold(p_other.m_hold), m_value(p_other.m_value)
    {
    }

    CDaviRCPtr<CDaviGameState> m_hold; // 0x00
    int m_value;                       // 0x04
};

struct CUnkLinkEntry {
    int m_object;
    int m_target;
};

template <>
void DaviArray<CUnkLinkEntry>::Reserve(int p_capacity); // row_growth_and_walks.cpp

class CLeaf0x004b4010 {
public:
    int Unk0x004b4010(int p_unk); // leaf_getters_100.cpp: the capacity for so many items
};

// The linker kept one operator[] for all rows with items of 8 bytes.
struct CUnkNumberedName {
    int m_number;
    int m_name;
};

template <>
CUnkNumberedName& DaviArray<CUnkNumberedName>::operator[](int p_index); // pair_searches.cpp

class CUnkLinkRow : public DaviArray<CUnkLinkEntry> {
public:
    CUnkVehicleLink& At(int p_index)
    {
        return reinterpret_cast<CUnkVehicleLink&>((*reinterpret_cast<DaviArray<CUnkNumberedName>*>(this))[p_index]);
    }
    void Empty()
    {
        Unk0x00518390(
            reinterpret_cast<CUnkVehicleLink*>(m_items), reinterpret_cast<CUnkVehicleLink*>(m_items + m_count));
        m_count = 0;
    }
    void Add(const CUnkEmptyLink& p_link)
    {
        if (m_count + 1 > m_capacity) {
            int extra = m_count > 1 ? m_count : 1;
            int capacity = m_count + extra;
            Reserve(capacity > 0xfffffff ? 0xfffffff : capacity);
        }
        new (m_items + m_count) CUnkKeyed(reinterpret_cast<const CUnkKeyed&>(p_link));
        m_count++;
    }
    void AddCopied(const CUnkEmptyLink& p_link)
    {
        if (m_count + 1 > m_capacity) {
            Reserve(reinterpret_cast<CLeaf0x004b4010*>(this)->Unk0x004b4010(m_count + 1));
        }
        new (m_items + m_count) CUnkCopiedLink(reinterpret_cast<const CUnkCopiedLink&>(p_link));
        m_count++;
    }
};

class CVehicleBase {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void Unk0x54(); // vtable+0x54
    void Unk0x0050b240(int p_others, int p_extra);

    char m_unk0x004[0x250 - 0x04];
    CUnkVehicleLink m_own; // 0x250
    CUnkLinkRow m_others;  // 0x258
    CUnkLinkRow m_extra;   // 0x264
};

#define OBJECT reinterpret_cast<CDaviObjectWithRefProp*>(this)

// Empties both rows and gives them so many links, all to the vehicle itself.
// FUNCTION: KNIGHTRIDER 0x0050b240
void CVehicleBase::Unk0x0050b240(int p_others, int p_extra)
{
    Unk0x54();
    m_others.Empty();
    m_extra.Empty();
    m_own.Unk0x005167b0(OBJECT);
    CUnkEmptyLink empty;
    int i;
    for (i = 0; i < p_others; i++) {
        m_others.Add(empty);
        m_others.At(i).Unk0x005167b0(OBJECT);
    }
    for (i = 0; i < p_extra; i++) {
        m_extra.AddCopied(empty);
        (m_extra.At(i).*reinterpret_cast<CUnkTakeCalled>(&CUnkVehicleLink::Unk0x005167b0))(OBJECT);
    }
}

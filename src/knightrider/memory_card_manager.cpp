// The memory cards, which are made when they are first asked for. CDaviMemoryCardManager, CDaviMemoryCard and
// CDaviMemoryCardPC are the game's names (from its RTTI), the others are ours.

#include "davi_array.h"

class CDaviObjectVirtualNoCopy {
public:
    CDaviObjectVirtualNoCopy(); // vehicle_of_cheap_traffic_state.cpp
    virtual ~CDaviObjectVirtualNoCopy() {}
};

// As in davi_rc.h. This file calls the constructor of the base and one of the releases.
class CDaviRC : public CDaviObjectVirtualNoCopy {
public:
    CDaviRC() : m_refs(0) {}

    void AddRef() { m_refs++; }
    void Release(); // at 0x00401c40
    void ReleaseInPlace()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CDaviMemoryCard : public CDaviRC {
public:
    CDaviMemoryCard(); // member_constructors2.cpp

    int m_unk0x08; // 0x08
};

// VTABLE: KNIGHTRIDER 0x00613374
class CDaviMemoryCardPC : public CDaviMemoryCard {
public:
    CDaviMemoryCardPC() {}
};

class CUnkMarked;

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_value); // leaf_methods_assignments.cpp: holds it
};

template <class T>
class CDaviRCPtr {
public:
    CDaviRCPtr() : m_object(0) {}
    CDaviRCPtr(const CDaviRCPtr<T>& p_other);
    ~CDaviRCPtr()
    {
        if (m_object) {
            reinterpret_cast<CDaviRC*>(m_object)->Release();
        }
    }

    T* m_object; // 0x00
};

// The kind of item under which the linker kept the adding (davi_array_adds.cpp).
class CUnkAddItemA;

template <>
class DaviArray<CDaviRCPtr<CUnkAddItemA> > {
public:
    DaviArray() : m_items(0), m_count(0), m_capacity(0) {}
    ~DaviArray();

    void Add(const CDaviRCPtr<CUnkAddItemA>& p_item);

    CDaviRCPtr<CUnkAddItemA>* m_items; // 0x00
    int m_count;                       // 0x04
    int m_capacity;                    // 0x08
};

class CDaviMemoryCardManager : public CDaviRC {
public:
    CDaviMemoryCardManager()
    {
        CDaviRCPtr<CUnkAddItemA> card;
        reinterpret_cast<CUnk0x004c5b50*>(&card)->Unk0x004c5b50(reinterpret_cast<CUnkMarked*>(new CDaviMemoryCardPC));
        m_cards.Add(card);
    }
    virtual ~CDaviMemoryCardManager();

    DaviArray<CDaviRCPtr<CUnkAddItemA> > m_cards; // 0x08
};

class CUnkCardStatics {
public:
    static CDaviRCPtr<CDaviMemoryCardManager> s_manager; // card_manager_static.cpp
};

// The pointer itself: this file releases what it points to in place.
inline CDaviMemoryCardManager*& Manager()
{
    return reinterpret_cast<CDaviMemoryCardManager*&>(CUnkCardStatics::s_manager);
}

static inline void KeepManager(CDaviMemoryCardManager* p_manager)
{
    if (p_manager) {
        p_manager->AddRef();
    }
    if (Manager()) {
        Manager()->ReleaseInPlace();
    }
    Manager() = p_manager;
}

class CUnkCardData;

// FUNCTION: KNIGHTRIDER 0x004bfea0
CUnkCardData* Unk0x004bfea0(int p_unk)
{
    if (!Manager()) {
        KeepManager(new CDaviMemoryCardManager);
    }
    return reinterpret_cast<CUnkCardData*>(Manager()->m_cards.m_items[p_unk].m_object);
}

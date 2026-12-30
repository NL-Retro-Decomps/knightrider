// Destructors of the physical world and of the cheap traffic. The class names are the game's (from its
// RTTI) where they have no Unk in them; members are ours.

#include "davi_array.h"
#include "davi_string.h"

// Only declared, so that the release of a proxy stays a call.
class CDaviRC {
public:
    virtual ~CDaviRC();
    void Release();
    void Drop()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }
    void DeleteThis()
    {
        m_refs = -1;
        delete this;
    }

    int m_refs; // 0x04
};

// The same count, released in place.
struct CUnkCountedPtr {
    ~CUnkCountedPtr()
    {
        CDaviRC* object = m_object;
        if (object) {
            object->Drop();
        }
    }

    CDaviRC* m_object;
};

class CDaviIniFile;
class IniEntry;

// Both are calls in the original.
template <>
class DaviArray<CDaviIniFile*> {
public:
    void Remove(int p_index, int p_count);
};

template <>
class DaviArray<IniEntry*> {
public:
    void Clear(bool p_free);
};

class CUnkShown;

class CUnkShowing {
public:
    void Unk0x004d13b0(CUnkShown* p_shown); // sound_sources_and_lookups.cpp
};

class CUnkPhysicalPart {
public:
    virtual void Unk0x00();
    virtual void Unk0x04(int p_flags);
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10(int p_flags);
};

class CUnkPhysicalThing {
public:
    virtual ~CUnkPhysicalThing();
};

class CPhysicalObject {
public:
    virtual ~CPhysicalObject();

    char m_unk0x004[0x14 - 4];
    DaviArray<int> m_unk0x014;
    CUnkPhysicalPart* m_unk0x020;
    char m_unk0x024[0x44 - 0x24];
    DaviArray<int> m_unk0x044;
    CUnkPhysicalThing* m_unk0x050;
    char m_unk0x054[0xc0 - 0x54];
    CUnkShowing* m_unk0x0c0;
    char m_unk0x0c4[0xc8 - 0xc4];
};

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x004cc650
CPhysicalObject::~CPhysicalObject()
{
    m_unk0x0c0->Unk0x004d13b0(reinterpret_cast<CUnkShown*>(this));
    if (m_unk0x020) {
        m_unk0x020->Unk0x10(1);
        m_unk0x020 = 0;
    }
    for (int i = m_unk0x014.Count(); i > 0; i--) {
        m_unk0x014.Remove(0, 1);
    }
    delete m_unk0x050;
    for (int j = m_unk0x044.Count(); j > 0; j--) {
        m_unk0x044.Remove(0, 1);
    }
}

// SYNTHETIC: KNIGHTRIDER 0x004cc630
// CPhysicalObject::`scalar deleting destructor'

class CUnkManyLists {
public:
    ~CUnkManyLists()
    {
        Unk0x004c9fb0();
    }

    void Unk0x004c9fb0(); // leaf_methods_three.cpp
};

// VTABLE: KNIGHTRIDER 0x00613740
class CPhysicalVehicle : public CPhysicalObject {
public:
    virtual ~CPhysicalVehicle();

    int m_unk0x0c8[4];
    void* m_unk0x0d8[16];
    CUnkManyLists* m_unk0x118;
    bool m_unk0x11c;
    char m_unk0x11d[0x1b4 - 0x11d];
    int m_unk0x1b4;
    char m_unk0x1b8[0x220 - 0x1b8];
    DaviArray<int> m_unk0x220;
    char m_unk0x22c[0x25c - 0x22c];
    DaviArray<int> m_unk0x25c;
};

// FUNCTION: KNIGHTRIDER 0x004cf310
CPhysicalVehicle::~CPhysicalVehicle()
{
    for (int i = 0; i < m_unk0x1b4; i++) {
        if (!m_unk0x11c && m_unk0x0c8[i]) {
            m_unk0x0c0->Unk0x004d13b0(reinterpret_cast<CUnkShown*>(m_unk0x0c8[i]));
        }
        if (m_unk0x0d8[i]) {
            operator delete(m_unk0x0d8[i]);
        }
    }
    if (m_unk0x118) {
        delete m_unk0x118;
        m_unk0x118 = 0;
    }
}

// SYNTHETIC: KNIGHTRIDER 0x004cf2f0
// CPhysicalVehicle::`scalar deleting destructor'

class CUnkTwoLists {
public:
    void Unk0x004cabd0(); // timed_states_and_lists.cpp
};

// VTABLE: KNIGHTRIDER 0x006137b0
class CUnkWorldName {
public:
    virtual ~CUnkWorldName() {}

    DaviString m_name; // 0x04
};

class CUnkWorldItem {
public:
    virtual void Unk0x00();
    virtual void Unk0x04(int p_flags);
};

// A row that deletes its items, with a second row behind it.
struct CUnkWorldRows {
    ~CUnkWorldRows()
    {
        for (int i = m_items.Count(); i > 0; i--) {
            if (m_items[0]) {
                m_items[0]->Unk0x04(1);
            }
            reinterpret_cast<DaviArray<CDaviIniFile*>*>(&m_items)->Remove(0, 1);
        }
        reinterpret_cast<DaviArray<IniEntry*>*>(m_second)->Clear(true);
    }

    DaviArray<CUnkWorldItem*> m_items; // 0x00
    int m_second[3];                   // 0x0c
};

// VTABLE: KNIGHTRIDER 0x0061376c
class CPhysicalWorldManager {
public:
    virtual ~CPhysicalWorldManager();

    char m_unk0x04[0x18 - 4];
    CUnkWorldRows m_rows;    // 0x18
    CUnkWorldName m_first;   // 0x30
    CUnkWorldName m_middle;  // 0x38
    CUnkWorldName m_last;    // 0x40
    DaviArray<int> m_unk0x48;
    char m_unk0x54[0x60 - 0x54];
    DaviArray<int> m_unk0x60;
    char m_unk0x6c[0x78 - 0x6c];
    DaviArray<int> m_unk0x78;
    char m_unk0x84[0x94 - 0x84];
    CUnkTwoLists* m_unk0x94;
};

// FUNCTION: KNIGHTRIDER 0x004d0470
CPhysicalWorldManager::~CPhysicalWorldManager()
{
    CUnkTwoLists* lists = m_unk0x94;
    if (lists) {
        lists->Unk0x004cabd0();
        operator delete(lists);
    }
}

// SYNTHETIC: KNIGHTRIDER 0x004d0450
// CPhysicalWorldManager::`scalar deleting destructor'

class CLeaf0x00401c60 {
public:
    virtual void Unk0x00(int p_flags);

    int Unk0x00401c60() { return m_uses ? m_uses[1] - 1 : 0; }

    int* m_uses; // 0x04
};

class CUnkTrafficProxy : public CDaviRC {
public:
    CLeaf0x00401c60* m_object; // 0x08
};

struct CUnkTrafficRef {
    ~CUnkTrafficRef()
    {
        CUnkTrafficProxy* proxy = m_proxy;
        if (proxy && proxy->m_object) {
            CLeaf0x00401c60* object = proxy->m_object;
            if (object->Unk0x00401c60() == 1) {
                object->Unk0x00(1);
            }
        }
        if (m_proxy) {
            m_proxy->Release();
        }
    }

    CUnkTrafficProxy* m_proxy;
};

class CDaviGameObject;

template <class T>
class CDaviObjectPtr;

// The destructor of this one is a call in the original.
template <>
class CDaviObjectPtr<CDaviGameObject> {
public:
    ~CDaviObjectPtr();

    void* m_proxy;
};

class CAITrafficGeneratorBase {
public:
    virtual ~CAITrafficGeneratorBase();

    char m_unk0x04[0x34 - 4];
};

class CAICheapTrafficGenerator : public CAITrafficGeneratorBase {
public:
    virtual ~CAICheapTrafficGenerator();

    DaviArray<CUnkTrafficRef> m_unk0x34;
    DaviArray<CDaviObjectPtr<CDaviGameObject> > m_unk0x40;
    CUnkCountedPtr m_unk0x4c;
};

// FUNCTION: KNIGHTRIDER 0x0051ef80
CAICheapTrafficGenerator::~CAICheapTrafficGenerator()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0051ef60
// CAICheapTrafficGenerator::`scalar deleting destructor'

// Loads the damaged shape of a vehicle and lets its parts morph to it. The names are ours.

#include "davi_rc_ptr.h"
#include "davi_string.h"
#define NODE_POINTER_IS_PASSED_ON
#include "node_pointer.h"

// Counts its own references.
class CUnkOwnCounted {
public:
    virtual ~CUnkOwnCounted();

    void AddRef() { m_refCount++; }
    void Release()
    {
        if (--m_refCount == 0) {
            delete this;
        }
    }

    int m_refCount; // 0x04
};

struct CUnkPart {
    CUnkPart() : m_object(0) {}
    CUnkPart(const CUnkPart& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkPart()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkOwnCounted* Get() const { return m_object; }

    CUnkOwnCounted* m_object;
};

class CDaviGameState;

// The linker kept one copy constructor for all counted pointers, and it has the name of this class.
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other); // 0x004b4340

    CUnkOwnCounted* m_object; // 0x00
};

typedef CDaviRCPtr<CDaviGameState> CUnkPassedPart;

// The functions below take the same arguments under other names in the files that hold them. The casts change nothing in the
// code and let the calls pair.
class CUnkKindObject;

bool Unk0x0048e130(const DaviString& p_path, CDaviRCPtr<CUnkKindObject> p_parent, const DaviString& p_name,
    CDaviRCPtr<CUnkKindObject>& p_part); // named_part_attaching.cpp
typedef bool (*CUnkPartLoad)(
    const DaviString& p_path, CDaviRCPtr<NiNode> p_parent, const DaviString& p_name, CUnkPart& p_part);

class CUnkRepeated {
public:
    void Unk0x00512150(
        CDaviRCPtr<NiNode> p_from, CDaviRCPtr<NiNode> p_full, CDaviRCPtr<NiNode> p_shown); // vehicle_morph_shapes.cpp
};
typedef void (CUnkRepeated::*CUnkMorphStart)(CUnkPassedPart p_from, CDaviRCPtr<NiNode> p_full, CUnkPart p_shown);
typedef void (CUnkRepeated::*CUnkMorphBoth)(CUnkPassedPart p_from, CUnkPassedPart p_full, CUnkPart p_shown);

void Unk0x00506be0(int p_node, int p_found); // driver_and_wheel_methods.cpp

int Unk0x00432ac0(int p_unk);  // leaf_methods_three.cpp: puts a number on a list
void Unk0x00432b80();          // leaf_getters_100d.cpp: takes it off again
void Unk0x005117c0(int p_unk); // driver_states_and_adapters.cpp

class CDaviPropertyChanger {
public:
    CDaviPropertyChanger(int p_unk0, int p_unk1, bool p_unk2); // counted_pair_copies.cpp

    char m_unk0x00[0x18];
};

class CUnkMarked;

class CUnk0x00502870 {
public:
    void Unk0x00502870(CUnkMarked* p_value); // leaf_methods_assignments.cpp: takes a changer
};

class CUnkPaged {
public:
    int Unk0x004ffab0() const; // tiny_methods2.cpp: whether there is a page
};

class CUnkTripleRow {
public:
    int* m_items;   // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

class CUnkTripleHolder {
public:
    void Unk0x005130a0(const CUnkTripleRow& p_other); // row_growth_and_walks.cpp: takes it over
};

struct CUnkVehicleSettings {
    char m_unk0x00[0x14];
    bool m_morphs; // 0x14
};

class CUnkDamagedBody {
public:
    void Unk0x005132d0();
    void Unk0x005133c0();

    int Morphs() const { return m_morphs || m_settings->m_morphs; }

    char m_unk0x00[0x08];
    bool m_morphs; // 0x08
    char m_unk0x09[0x6c - 0x09];
    CUnkVehicleSettings* m_settings; // 0x6c
    char m_unk0x70[0xcc - 0x70];
    CUnkTripleRow* m_rows; // 0xcc
    char m_unk0xd0[0xd8 - 0xd0];
    int m_row; // 0xd8
    char m_unk0xdc[0xf4 - 0xdc];
    CUnk0x00502870 m_changer; // 0xf4
    char m_unk0xf5[0x118 - 0xf5];
    unsigned char m_partsMorph; // 0x118: the first member of the part that morphs
    char m_unk0x119[0x154 - 0x119];
    CUnkPart m_shown;  // 0x154
    DaviString m_path; // 0x158
    DaviString m_name; // 0x15c
    DaviString m_secondPath; // 0x160
    DaviString m_secondName; // 0x164
};

// FUNCTION: KNIGHTRIDER 0x005132d0
void CUnkDamagedBody::Unk0x005132d0()
{
    CUnkPart damaged;
    if ((unsigned char) reinterpret_cast<CUnkPaged*>(this)->Unk0x004ffab0()) {
        reinterpret_cast<CUnkTripleHolder*>(&m_partsMorph)->Unk0x005130a0(m_rows[m_row]);
    }
    reinterpret_cast<CUnkPartLoad>(Unk0x0048e130)(m_path, CDaviRCPtr<NiNode>(0), m_name, damaged);
    m_partsMorph = Morphs();
    (reinterpret_cast<CUnkRepeated*>(&m_partsMorph)->*reinterpret_cast<CUnkMorphStart>(&CUnkRepeated::Unk0x00512150))(
        reinterpret_cast<const CUnkPassedPart&>(damaged), CDaviRCPtr<NiNode>(0), m_shown);
    bool found = false;
    Unk0x00506be0(reinterpret_cast<int>(damaged.m_object), reinterpret_cast<int>(&found));
}

// The same with two shapes: the parts morph from the one to the other.
// FUNCTION: KNIGHTRIDER 0x005133c0
void CUnkDamagedBody::Unk0x005133c0()
{
    CUnkPart full;
    CUnkPart damaged;
    if ((unsigned char) reinterpret_cast<CUnkPaged*>(this)->Unk0x004ffab0()) {
        reinterpret_cast<CUnkTripleHolder*>(&m_partsMorph)->Unk0x005130a0(m_rows[m_row]);
    }
    Unk0x00432ac0(2);
    reinterpret_cast<CUnkPartLoad>(Unk0x0048e130)(m_path, CDaviRCPtr<NiNode>(0), m_name, damaged);
    reinterpret_cast<CUnkPartLoad>(Unk0x0048e130)(m_secondPath, CDaviRCPtr<NiNode>(0), m_secondName, full);
    Unk0x005117c0(reinterpret_cast<int>(full.m_object));
    m_partsMorph = Morphs();
    (reinterpret_cast<CUnkRepeated*>(&m_partsMorph)->*reinterpret_cast<CUnkMorphBoth>(&CUnkRepeated::Unk0x00512150))(
        reinterpret_cast<const CUnkPassedPart&>(damaged), reinterpret_cast<const CUnkPassedPart&>(full), m_shown);
    m_changer.Unk0x00502870(reinterpret_cast<CUnkMarked*>(new CDaviPropertyChanger(
        reinterpret_cast<int>(m_shown.Get()), reinterpret_cast<int>(full.m_object), false)));
    bool found = false;
    Unk0x00506be0(reinterpret_cast<int>(damaged.m_object), reinterpret_cast<int>(&found));
    found = true;
    Unk0x00506be0(reinterpret_cast<int>(full.m_object), reinterpret_cast<int>(&found));
    Unk0x00432b80();
}

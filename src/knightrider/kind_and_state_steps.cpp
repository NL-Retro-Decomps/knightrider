// Short steps of states, vehicles and sets, and a test of an object's type. CKITTDownForceSystem,
// CDebugMenuState, CPlayerVehicle, CDaviGameState and NiTArray are the game's names (from its RTTI), the others are
// ours.

#include "davi_array.h"
#include "davi_memory.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "global_lists.h"
#include "read_value.h"

struct CUnkRtti {
    const char* m_name;
    const CUnkRtti* m_base; // 0x04
};

class CUnkNiObject {
public:
    virtual void Unk0x00();
    virtual const CUnkRtti* GetRtti() const; // vtable+0x04

    bool IsKindOf(const CUnkRtti* p_rtti) const
    {
        for (const CUnkRtti* rtti = GetRtti(); rtti; rtti = rtti->m_base) {
            if (rtti == p_rtti) {
                return true;
            }
        }
        return false;
    }
};

inline CUnkNiObject* Cast(const CUnkRtti* p_rtti, CUnkNiObject* p_object)
{
    return p_object ? (p_object->IsKindOf(p_rtti) ? p_object : 0) : 0;
}

// GLOBAL: KNIGHTRIDER 0x00638380
bool g_unk0x00638380 = true;

// GLOBAL: KNIGHTRIDER 0x0065caa8
int g_unk0x0065caa8;

// GLOBAL: KNIGHTRIDER 0x0065d0b0
int g_unk0x0065d0b0;

// Always false; the original looks at the types all the same.
// FUNCTION: KNIGHTRIDER 0x0048ea80
bool Unk0x0048ea80(void* p_object, void* p_unk)
{
    if (!g_unk0x00638380) {
        return false;
    }
    CUnkNiObject* object = static_cast<CUnkNiObject*>(p_object);
    CUnkNiObject* found = Cast(reinterpret_cast<const CUnkRtti*>(&g_unk0x0065caa8), object);
    if (found) {
        return false;
    }
    if (object && object->IsKindOf(reinterpret_cast<const CUnkRtti*>(&g_unk0x0065d0b0))) {
        return false;
    }
    return false;
}

struct CUnkTrail {
    void Unk0x004ca9e0(); // small_fills.cpp
};

struct CUnkSwitchState {
    char m_unk0x00[0x8c];
    int m_state; // 0x8c
};

struct CUnkDownForceBody {
    char m_unk0x00[0x56c];
    int m_unk0x56c;
    char m_unk0x570[4];
    CUnkSwitchState* m_switch; // 0x574
};

struct CUnkDownForceCar {
    char m_unk0x00[0x30];
    CUnkDownForceBody* m_body; // 0x30
    char m_unk0x34[0x130 - 0x34];
    int m_unk0x130;
};

class CKITTDownForceSystem {
public:
    virtual void V00();
    CUnkTrail* Unk0x00427d30(void* p_unk);
    void Unk0x00427da0();
    void Unk0x00427ea0(void* p_unk);
    void Unk0x00428060();
    void Unk0x004281b0();

    CUnkDownForceCar* m_car; // 0x04
    CUnkTrail* m_forces;     // 0x08
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x00427ea0
void CKITTDownForceSystem::Unk0x00427ea0(void* p_unk)
{
}

// STUB: KNIGHTRIDER 0x00428060
void CKITTDownForceSystem::Unk0x00428060()
{
}

// STUB: KNIGHTRIDER 0x004281b0
void CKITTDownForceSystem::Unk0x004281b0()
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x00427d30
CUnkTrail* CKITTDownForceSystem::Unk0x00427d30(void* p_unk)
{
    m_forces->Unk0x004ca9e0();
    CUnkSwitchState* state = m_car->m_body->m_switch;
    if (state && state->m_state != 2) {
        if (m_car->m_unk0x130 > 0) {
            if (!m_car->m_body->m_unk0x56c) {
                Unk0x00427ea0(p_unk);
                Unk0x00428060();
                Unk0x004281b0();
            }
        }
        else {
            Unk0x00427da0();
        }
    }
    return m_forces;
}

class CUnkSwitchedEffect {
public:
    void Unk0x0048b330(); // small_passers.cpp
};

class CUnkListView {
public:
    void Unk0x00420d00(int p_unk); // menu_list_layout.cpp
};

struct CUnkStepInfo {
    float m_unk0x00;
    float m_unk0x04;
    int m_unk0x08;
};

struct CUnkMenuStep {
    CUnkMenuStep(float p_unk0x00, float p_unk0x04, int p_unk0x08, void* p_owner)
        : m_unk0x00(p_unk0x00), m_unk0x04(p_unk0x04), m_unk0x08(p_unk0x08), m_unk0x0c(0), m_owner(p_owner)
    {
    }

    float m_unk0x00;
    float m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
    void* m_owner; // 0x10
};

class CDebugMenuState {
public:
    void Unk0x00421ac0(const CUnkStepInfo* p_info, int p_kind);

    char m_unk0x00[0x2c];
    CUnkListView* m_list; // 0x2c
    char m_unk0x30[0x118 - 0x30];
    CUnkSwitchedEffect* m_effect; // 0x118
};

// FUNCTION: KNIGHTRIDER 0x00421ac0
void CDebugMenuState::Unk0x00421ac0(const CUnkStepInfo* p_info, int p_kind)
{
    CUnkMenuStep step(p_info->m_unk0x00, p_info->m_unk0x04, p_info->m_unk0x08, this);
    if (p_kind == 1) {
        if (m_effect) {
            m_effect->Unk0x0048b330();
        }
        if (m_list) {
            m_list->Unk0x00420d00(reinterpret_cast<int>(&step));
        }
    }
}

class CUnkSaveIndex {
public:
    ~CUnkSaveIndex(); // small_passers.cpp
};

// FUNCTION: KNIGHTRIDER 0x00481760
CUnkOwnedEntry::~CUnkOwnedEntry()
{
    int count = m_count;
    for (int i = 0; i < count; i++) {
        void* data = m_parts[i].m_data;
        operator delete(data);
        CUnkSaveIndex* index = m_parts[i].m_index;
        delete index;
    }
    operator delete(m_data);
    if (m_parts) {
        DefaultFree(m_parts);
    }
}

class CUnkCounted {
public:
    virtual ~CUnkCounted();
    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnk0x004a6b10 {
public:
    CUnk0x004a6b10(void* p_object) : m_object(p_object) {}
    CUnk0x004a6b10(const CUnk0x004a6b10& p_other); // leaf_getters_100c.cpp
    int Unk0x004a6b10(); // trivial_methods.cpp

    void* m_object;
};

class CUnk0x004c5880 {
public:
    CUnk0x004c5880(int p_value); // table_lookups.cpp

    int m_unk0x00;
};

class CUnkSets {
public:
    bool Unk0x004b7250(CUnk0x004c5880 p_value, int p_set); // small_lists.cpp
};

class CUnkEntryRows {
public:
    bool Unk0x004b71b0(CUnk0x004c5880 p_entry, int p_row); // row_appends.cpp
};

class CUnkSetMember {
public:
    void Unk0x004b72d0(CUnk0x004a6b10* p_place, CUnk0x004a6b10 p_next, int p_set);
    void Unk0x004b7630(CUnk0x004a6b10 p_next);

    char m_unk0x00[0x9c];
    CUnk0x004a6b10 m_place; // 0x9c
};

#pragma auto_inline(off)
// Leaves the sets of one object for those of another.
// FUNCTION: KNIGHTRIDER 0x004b72d0
void CUnkSetMember::Unk0x004b72d0(CUnk0x004a6b10* p_place, CUnk0x004a6b10 p_next, int p_set)
{
    if (p_place->m_object) {
        reinterpret_cast<CUnkSets*>(p_place->Unk0x004a6b10())
            ->Unk0x004b7250(reinterpret_cast<int>(this), p_set);
    }
    p_place->m_object = p_next.m_object;
    if (p_next.m_object) {
        reinterpret_cast<CUnkEntryRows*>(p_next.Unk0x004a6b10())
            ->Unk0x004b71b0(reinterpret_cast<int>(this), p_set);
    }
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x004b7630
void CUnkSetMember::Unk0x004b7630(CUnk0x004a6b10 p_next)
{
    Unk0x004b72d0(&m_place, p_next, 0);
}

class CUnk0x00509930 {
public:
    void* Unk0x00509930(); // trivial_methods.cpp
};

class CUnkRaceLines {
public:
    void Unk0x00509050(int p_step, DaviString p_line, float* p_time); // race_line_events.cpp
};

class CUnkCarPart {
public:
    virtual void Unk0x00(float* p_time, void* p_body, void* p_place);
};

class CPlayerVehicle {
public:
    void Unk0x005098c0(float* p_time);
    void Unk0x0050a400(float* p_time);

    char m_unk0x00[0xf8];
    char m_place[0x254 - 0xf8]; // 0xf8
    void* m_body;               // 0x254
    char m_unk0x258[0x318 - 0x258];
    bool m_hasLine;     // 0x318
    int m_lineStep;     // 0x31c
    DaviString m_line;  // 0x320
    CUnkCarPart m_part; // 0x324
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0050a400
void CPlayerVehicle::Unk0x0050a400(float* p_time)
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x005098c0
void CPlayerVehicle::Unk0x005098c0(float* p_time)
{
    CUnkCarPart* part = &m_part;
    part->Unk0x00(p_time, m_body, m_place);
    if (m_hasLine) {
        static_cast<CUnkRaceLines*>(reinterpret_cast<CUnk0x00509930*>(this)->Unk0x00509930())
            ->Unk0x00509050(m_lineStep, m_line, p_time);
        m_hasLine = false;
    }
    Unk0x0050a400(p_time);
}

class NiTriBasedGeom;

// A row of the engine's, as far as its destructor shows it.
template <class T>
class NiTArray {
public:
    NiTArray();
    virtual ~NiTArray() { FreeItems(m_items, m_capacity); }

    static void FreeItems(T* p_items, int p_count)
    {
        if (p_items) {
            DaviMemory::Get()->Free(p_items, p_count * sizeof(T));
        }
    }

    T* m_items;     // 0x04
    int m_capacity; // 0x08
};

// Only here so that the compiler writes the table and the deleting destructor.
template <class T>
NiTArray<T>::NiTArray()
{
}

// VTABLE: KNIGHTRIDER 0x0061bc10
// class NiTArray<NiTriBasedGeom *>
template class NiTArray<NiTriBasedGeom*>;

// SYNTHETIC: KNIGHTRIDER 0x0060a2a0
// NiTArray<NiTriBasedGeom *>::`scalar deleting destructor'

class CDaviGameState : public CUnkCounted {
};

// The linker kept one copy of equal copy constructors, the one of game_state_tree.cpp: it is declared here.
template <>
CDaviRCPtr<CDaviGameState>::CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

struct CRefCounted;

class CUnkSceneNode {
public:
    void Unk0x0056af70(float p_time, bool p_unk);
};

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b1f0(); // leaf_methods_three.cpp
    void Unk0x0056b5b0();
};

int Unk0x00484500(); // trivial_methods.cpp: the application

class CUnk0x004d18a0 {
public:
    int Unk0x004d18a0(); // trivial_methods.cpp
};

// The pointer of node_pointer.h, here with the parts that this file takes in.
class NiNode : public CUnkCounted {
};

template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // 0x00490050
    CDaviRCPtr(const CDaviRCPtr<NiNode>& p_other);
    ~CDaviRCPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    void operator=(const CDaviRCPtr<NiNode>& p_other)
    {
        if (p_other.m_object) {
            p_other.m_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_other.m_object;
    }

    NiNode* m_object; // 0x00
};

class CUnkShownModel {
public:
    char m_unk0x00[0x17c];
    CDaviRCPtr<CDaviGameState> m_node; // 0x17c
    char m_unk0x180[0x1b0 - 0x180];
    CDaviRCPtr<NiNode> m_unk0x1b0; // 0x1b0
};

struct CUnkShownEntry {
    char m_unk0x00[0x08];
    CUnkShownModel* m_model; // 0x08
};

class CUnkNodeUser {
public:
    void Unk0x00485b00(CDaviRCPtr<CDaviGameState> p_node, CDaviRCPtr<NiNode> p_unk, void* p_owner);

    int m_unk0x00;
    bool m_used;                         // 0x04
    DaviArray<CUnkShownEntry*> m_entries; // 0x08
};

// What the walk over the nodes hands on.
struct CUnkModelWalk {
    CUnkModelWalk(CUnkNodeUser* p_user, bool p_owned) : m_user(p_user), m_owned(p_owned) {}

    CUnkNodeUser* m_user;
    bool m_owned;
};

class CUnkWalkedNode;
struct CUnkWalkPath;
typedef void (*CUnkVisit)(CUnkWalkedNode* p_node, void* p_user, CUnkWalkPath* p_path);

void Unk0x0048dcc0(CUnkWalkedNode* p_node, CUnkVisit p_visit, void* p_user, CUnkWalkPath* p_path); // scene_node_walks.cpp

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004859b0
void Unk0x004859b0(CUnkWalkedNode* p_node, void* p_user, CUnkWalkPath* p_path)
{
}

// FUNCTION: KNIGHTRIDER 0x00485b00
void CUnkNodeUser::Unk0x00485b00(CDaviRCPtr<CDaviGameState> p_node, CDaviRCPtr<NiNode> p_unk, void* p_owner)
{
    CUnkModelWalk walk(this, reinterpret_cast<bool&>(p_owner));
    Unk0x0048dcc0(reinterpret_cast<CUnkWalkedNode*>(p_node.Get()), Unk0x004859b0, &walk, 0);
    m_used = true;
    for (int i = 0; i < m_entries.Count(); i++) {
        CUnkShownModel* model = m_entries[i]->m_model;
        model->m_node = p_node;
        model->m_unk0x1b0 = p_unk;
        reinterpret_cast<CUnkSceneNode*>(model)->Unk0x0056af70(0.0f, true);
    }
}
#pragma auto_inline(on)

class CUnkNodeOwner {
public:
    void Unk0x0048a0d0(void* p_owner);

    char m_unk0x00[8];
    CDaviRCPtr<CDaviGameState> m_node; // 0x08
    CUnkNodeUser m_user;               // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x0048a0d0
void CUnkNodeOwner::Unk0x0048a0d0(void* p_owner)
{
    if (m_node.Get()) {
        reinterpret_cast<CUnkSceneNode*>(m_node.Get())->Unk0x0056af70(0.0f, true);
        reinterpret_cast<CUnkSceneNodeTimer*>(m_node.Get())->Unk0x0056b1f0();
        reinterpret_cast<CUnkSceneNodeTimer*>(m_node.Get())->Unk0x0056b5b0();
        m_user.Unk0x00485b00(
            m_node,
            reinterpret_cast<NiNode*>(reinterpret_cast<CUnk0x004d18a0*>(Unk0x00484500())->Unk0x004d18a0()),
            p_owner);
    }
}

struct CUnkTextInfo {
    char m_unk0x00[8];
    int m_unk0x08;
};

struct CUnkTextFont {
    char m_unk0x00[0x14];
    int m_unk0x14;
};

class CUnkTextMaker {
public:
    int Unk0x00491360(CDaviRCPtr<CDaviGameState> p_node, int p_unk0, int p_font, const int& p_unk1, CDaviRC* p_unk2,
                      int p_unk3);
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x00491360
int CUnkTextMaker::Unk0x00491360(CDaviRCPtr<CDaviGameState> p_node, int p_unk0, int p_font, const int& p_unk1,
                                 CDaviRC* p_unk2, int p_unk3)
{
    return 0;
}
#pragma auto_inline(on)

class CUnkTextPart {
public:
    void Unk0x004a2680(const CUnkTextInfo* p_info, CDaviRCPtr<CDaviRC> p_unk);

    int m_unk0x00;
    CDaviRCPtr<CDaviGameState> m_node; // 0x04
    int m_unk0x08;
    CUnkTextMaker* m_maker; // 0x0c
    int m_unk0x10;
    int m_made;           // 0x14
    CUnkTextFont* m_font; // 0x18
};

// FUNCTION: KNIGHTRIDER 0x004a2680
void CUnkTextPart::Unk0x004a2680(const CUnkTextInfo* p_info, CDaviRCPtr<CDaviRC> p_unk)
{
    int font = 0;
    if (m_font) {
        font = m_font->m_unk0x14;
    }
    m_made = m_maker->Unk0x00491360(m_node, m_unk0x08, font, m_unk0x10, p_unk.Get(), ReadValue(p_info->m_unk0x08));
}

// The step of the effect on the hull of a vehicle: every two seconds it goes on or off, and while it is on its picture
// turns. CONFIRMED: the class of this function is CVehicleEffectHull (vtable 0x0061521c), which small_passers.cpp calls
// CUnkStateReader: 0x0050f960 keeps what its constructor 0x0050e380 makes at 0x284 of the vehicle, 0x00515968 calls
// 0x0050ea20 for that member, and that is the only direct caller of this function (0x0050ea25). CVehicleEffectHull and
// CDaviEffectState are the game's names (from its RTTI); the others are ours.

#include "davi_array.h"
#include "stepped_countdown.h"

// The original calls the constructor and the release of CDaviRC here; with davi_rc.h they are put in place.
class CDaviRC {
public:
    CDaviRC();
    virtual ~CDaviRC();

    void AddRef() { m_refs++; }
    void Release();

    int m_refs; // 0x04
};

template <class T>
class CDaviRCPtr;

class NiNode;
class CDaviGameState;
class CUnkFreedItem;
class CUnkRowObject;
struct IniSection;
struct IniUse;

// The linker kept one copy of equal functions, and these are the types that the kept ones have in this project.
template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // 0x00490050

    NiNode* m_object;
};

template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other); // 0x004b4340

    void* m_object;
};

template <>
class DaviArray<IniUse*> {
public:
    DaviArray(); // 0x004a8570

    void** m_items; // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const; // 0x0052ef10
};

template <>
class DaviArray<CDaviRCPtr<CUnkFreedItem> > {
public:
    void Reserve(int p_capacity); // 0x00490420
};

template <>
class DaviArray<CDaviRCPtr<CUnkRowObject> > {
public:
    void Reserve(int p_capacity); // 0x004fb510
};

extern const float g_unk0x0060f548; // 10.0

int Unk0x0050e630(); // application_settings.cpp

class CUnkMarkedList {
public:
    void Unk0x005069f0(bool p_marked); // tiny_methods2.cpp
};

class CUnkTextureNode {
public:
    void Unk0x00578d40(); // texture_change_check.cpp
};

class CUnkLit {
public:
    void Unk0x00578ab0(void* p_node);
};

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b5b0(); // leaf_methods_three.cpp
};

// A rotation of the engine.
struct CUnkTurn {
    void Unk0x005b2b60(float p_angle);                     // rotation_results.cpp: a turn about an axis
    CUnkTurn Unk0x005b2c70(const CUnkTurn& p_other) const; // rotation_results.cpp: one turn after the other

    float m_entry[3][3]; // 0x00
};

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: releases

    int m_unk0x00;
    int m_refCount; // 0x04
};

// One of the nodes that an effect of the engine works on.
struct CUnkTextureEntry {
    CUnkOwnCounted* m_object; // 0x00
    CUnkTextureEntry* m_next; // 0x04
};

// An effect of the engine that works on nodes. The one that the vehicle's effect has itself is a NiTextureEffect
// (CONFIRMED: 0x0050e4a0 makes it with 0x0059de80, the constructor in chunk_system_sun.cpp, and puts the picture at
// 0x15c). What those in the row of the vehicle's graphics are is not known: this function only takes their nodes away and
// gives them back.
class CUnkHullEffectNode {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4c();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5c();
    virtual void Update(float p_time, bool p_unk); // vtable+0x60

    void Clear() { reinterpret_cast<CUnkTextureNode*>(this)->Unk0x00578d40(); }
    void Add(void* p_node) { reinterpret_cast<CUnkLit*>(this)->Unk0x00578ab0(p_node); }
    void SetTurn(const CUnkTurn& p_turn) { m_turn = p_turn; }
    const CUnkTurn& TurnNow() const { return m_turn; }

    char m_unk0x04[0x2c - 0x04];
    CUnkTurn m_turn; // 0x2c
    char m_unk0x50[0xe0 - 0x50];
    bool m_on; // 0xe0
    char m_unk0xe1[0xf0 - 0xe1];
    CUnkTextureEntry m_entries; // 0xf0
};

// A pointer that counts: made in place, released by a call.
struct CUnkEntryPtr {
    CUnkEntryPtr(CUnkOwnCounted* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->m_refCount++;
        }
    }
    ~CUnkEntryPtr()
    {
        if (m_object) {
            m_object->Unk0x00403d90();
        }
    }

    CUnkOwnCounted* m_object; // 0x00
};

struct CUnkEntryRow : public DaviArray<IniUse*> {
    void Add(const CUnkEntryPtr& p_item)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<CDaviRCPtr<CUnkFreedItem> >*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        new (m_items + m_count)
            CDaviRCPtr<CDaviGameState>(reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_item));
        m_count++;
    }
};

// An effect and the nodes that it worked on, to put those back. Its deleting destructor is in
// batched_deleting_destructors_two.cpp.
// VTABLE: KNIGHTRIDER 0x00615224
class CDaviEffectState : public CDaviRC {
public:
    CDaviEffectState(CUnkHullEffectNode* p_effect) : m_unk0x08(reinterpret_cast<NiNode*>(p_effect)) {}
    virtual ~CDaviEffectState();

    CUnkHullEffectNode* Effect() const { return reinterpret_cast<CUnkHullEffectNode*>(m_unk0x08.m_object); }

    CDaviRCPtr<NiNode> m_unk0x08; // 0x08
    CUnkEntryRow m_unk0x0c;       // 0x0c
};

struct CUnkEffectStatePtr {
    CUnkEffectStatePtr(CDaviEffectState* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkEffectStatePtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CDaviEffectState* m_object; // 0x00
};

struct CUnkEffectStateRow {
    void Add(const CUnkEffectStatePtr& p_item)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<CDaviRCPtr<CUnkRowObject> >*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        new (m_items + m_count)
            CDaviRCPtr<CDaviGameState>(reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_item));
        m_count++;
    }

    CDaviEffectState** m_items; // 0x00
    int m_count;                // 0x04
    int m_capacity;             // 0x08
};

struct CUnkHullEffectNodes {
    CUnkHullEffectNode** m_items; // 0x00
    int m_count;                  // 0x04
};

struct CUnkHullGraphics {
    char m_unk0x00[0x174];
    CUnkSceneNodeTimer* m_node; // 0x174
    char m_unk0x178[0x204 - 0x178];
    CUnkHullEffectNodes m_effects; // 0x204: m_selfDeleting in graphical_vehicle_end.cpp
};

struct CUnkHullOwner {
    char m_unk0x00[0x08];
    CUnkHullGraphics* m_graphics; // 0x08
};

struct CUnkHullStep {
    float Elapsed() const { return m_elapsed; }

    float m_time;    // 0x00
    float m_elapsed; // 0x04
};

// A pointer to an effect. This class, and that the turn is read and set through methods of the effect, were found by
// trying: only together do they give the original at 0x0050e96c.
struct CUnkHullEffectPtr {
    CUnkHullEffectNode* operator->() const { return m_object; }

    CUnkHullEffectNode* m_object; // 0x00
};

class CUnkStateReader {
public:
    void Unk0x0050e680(int p_unk);

    char m_unk0x00[0x0c];
    CUnkSteppedCountdown m_wait; // 0x0c
    bool m_on;                   // 0x1c
    CUnkHullEffectPtr m_effect;  // 0x20: the effect's own
    CUnkEffectStateRow m_states; // 0x24
    CUnkHullOwner* m_owner;      // 0x30
};

// FUNCTION: KNIGHTRIDER 0x0050e680
void CUnkStateReader::Unk0x0050e680(int p_unk)
{
    if (Unk0x0050e630() != 1) {
        return;
    }
    const CUnkHullStep* step = reinterpret_cast<const CUnkHullStep*>(p_unk);
    if (!m_wait.Step(step->m_time)) {
        m_wait.Start(2.0f);
        m_on = !m_on;
        reinterpret_cast<CUnkMarkedList*>(m_owner->m_graphics)->Unk0x005069f0(!m_on);
        m_effect->m_on = m_on;
        CUnkHullEffectNodes& effects = m_owner->m_graphics->m_effects;
        if (m_on) {
            if (m_states.m_count == 0) {
                for (int i = 0; i < effects.m_count; i++) {
                    CUnkHullEffectNode* effect = effects.m_items[i];
                    CDaviEffectState* state = new CDaviEffectState(effect);
                    for (CUnkTextureEntry* entry = &effect->m_entries; entry; entry = entry->m_next) {
                        CUnkOwnCounted* object = entry->m_object;
                        if (object) {
                            state->m_unk0x0c.Add(object);
                        }
                    }
                    m_states.Add(state);
                    effect->Clear();
                }
            }
            else {
                for (int i = 0; i < effects.m_count; i++) {
                    effects.m_items[i]->Clear();
                }
            }
            m_effect->Add(m_owner->m_graphics->m_node);
            m_owner->m_graphics->m_node->Unk0x0056b5b0();
        }
        else {
            m_effect->Clear();
            for (int i = 0; i < m_states.m_count; i++) {
                for (int j = 0; j < m_states.m_items[i]->m_unk0x0c.m_count; j++) {
                    m_states.m_items[i]->Effect()->Add(m_states.m_items[i]->m_unk0x0c.m_items[j]);
                }
            }
            m_owner->m_graphics->m_node->Unk0x0056b5b0();
        }
    }
    if (m_on) {
        CUnkTurn turn;
        turn.Unk0x005b2b60(m_wait.Left() * step->m_elapsed * g_unk0x0060f548);
        m_effect->SetTurn(turn.Unk0x005b2c70(m_effect->TurnNow()));
        m_effect->Update(-1.0f, true);
    }
}

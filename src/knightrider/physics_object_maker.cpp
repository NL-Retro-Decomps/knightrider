// What makes an object with physics. The class names with Davi are the game's (from its RTTI); the others are ours.

#include "davi_rc_ptr.h"
#include "davi_string.h"

DaviString Unk0x0048dda0(void* p_node);
class CDaviIniFile;

class CDaviGameState {
public:
    virtual ~CDaviGameState();
    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }
    int m_refs;
};

template <> CDaviRCPtr<CDaviGameState>::CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);
bool Unk0x004c01a0(CDaviRCPtr<CDaviGameState> p_node, bool p_unk);

class CDaviGameObjectSPOSimWait {
public:
    void Unk0x004b7820(CDaviGameState* p_node, int p_unk);
};

extern bool g_unk0x0063b0bc;
struct CUnkPieceFull;

class CUnkPieceSink {
public:
    void Unk0x004b6db0(CUnkPieceFull* p_piece);
};

class CUnkPlacedPiece {
public:
    void Unk0x004b77f0();
};

struct CUnkListNode;
struct CNode;
struct CUnkLink;

class CUnkList {
public:
    void Unk0x004c57f0(CUnkListNode* p_node);
};

class CLeaf0x004c5830 {
public:
    void Unk0x004c5830(CNode* p_unk);
};

class CUnkHullPartRow {
public:
    int Unk0x0048f0b0(CDaviGameState* p_node);
    int m_unk0x00[6];
};

class CUnkPhysicsPart {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08(void* p_object, CDaviIniFile* p_file, int p_a, int p_b, int p_c);
    int m_unk0x04[4];
    struct CUnkPhysicsBody* m_body;
};

struct CUnkPhysicsCore {
    unsigned int m_flags;
};

struct CUnkPhysicsLink {
    char m_unk0x00[0x98];
    CUnkPhysicsCore* m_core;
};

struct CUnkPhysicsBody {
    int m_unk0x00[3];
    CUnkPhysicsLink* m_link;
    bool Rests() const { return (m_link->m_core->m_flags & 0xc) == 4; }
};

class CUnkLevelObjects {
public:
    void Put(int* p_link, bool p_add)
    {
        if (p_add) {
            reinterpret_cast<CUnkList*>(&m_list)->Unk0x004c57f0(reinterpret_cast<CUnkListNode*>(p_link));
        }
        else {
            reinterpret_cast<CLeaf0x004c5830*>(&m_list)->Unk0x004c5830(reinterpret_cast<CNode*>(p_link));
        }
    }
    void Unk0x004b5860(CUnkLink** p_head, CUnkLink* p_node, bool p_add);
    char m_unk0x00[0x30];
    CUnkListNode* m_list;
};

class CEffectPhysics {
public:
    CDaviGameState* Node() const { return m_loaded ? m_node : 0; }
    void SetKind(int p_kind)
    {
        if (m_kind != p_kind) {
            if (m_sink) {
                m_sink->Unk0x004b6db0(reinterpret_cast<CUnkPieceFull*>(this));
            }
            m_kind = p_kind;
            reinterpret_cast<CUnkPlacedPiece*>(this)->Unk0x004b77f0();
        }
    }
    void SetOn(bool p_on)
    {
        if (p_on != m_on) {
            m_on = p_on;
            const bool* p_flag = &m_on;
            if (m_owner) {
                m_owner->Put(m_link, *p_flag);
            }
            else if (m_place) {
                m_place->Unk0x004b5860(reinterpret_cast<CUnkLink**>(&m_place->m_list),
                    reinterpret_cast<CUnkLink*>(m_link), *p_flag);
            }
        }
    }
    char m_unk0x00[0x34];
    CUnkLevelObjects* m_place;
    CUnkPieceSink* m_sink;
    int m_kind;
    char m_unk0x40[8];
    int m_link[3];
    char m_unk0x54[0x94 - 0x54];
    bool m_loaded;
    CDaviGameState* m_node;
    int m_unk0x9c;
    CUnkLevelObjects* m_owner;
    int m_unk0xa4[2];
    bool m_on;
    char m_unk0xad[0xc4 - 0xad];
    CUnkPhysicsPart m_physics;
};

class CDaviGameObjectWithPhysicsType {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual CEffectPhysics* V14(DaviString* p_name);
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual int V30();
    CEffectPhysics* Unk0x004be160(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);
    int Number() const { return m_number; }
    int m_unk0x04[2];
    int m_number;
    char m_unk0x10[0x34 - 0x10];
    CUnkHullPartRow m_parts;
    bool m_collects;
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0048f0b0
int CUnkHullPartRow::Unk0x0048f0b0(CDaviGameState* p_node)
{
    return 0;
}
#pragma auto_inline(on)

// An object that rests is taken off the list of what moves.
// FUNCTION: KNIGHTRIDER 0x004be160
CEffectPhysics* CDaviGameObjectWithPhysicsType::Unk0x004be160(CDaviRCPtr<CDaviGameState> p_state,
    CDaviIniFile* p_file, int p_a, int p_b)
{
    DaviString name = DaviString::Format("%s_%d", Unk0x0048dda0(p_state.Get()).Text(), Number());
    CEffectPhysics* object = V14(&name);
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(object)->Unk0x004b7820(p_state.Get(), 2);
    object->m_physics.V08(object, p_file, p_a, p_b, V30());
    if (Unk0x004c01a0(p_state, false)) {
        reinterpret_cast<CDaviGameObjectSPOSimWait*>(object)->Unk0x004b7820(0, object->m_kind);
    }
    if (object->m_physics.m_body->Rests()) {
        object->SetOn(false);
        if (g_unk0x0063b0bc) {
            object->SetKind(3);
        }
        else {
            object->SetKind(2);
        }
    }
    else {
        object->SetKind(1);
    }
    CDaviGameState* node = object->Node();
    if (node && m_collects) {
        m_parts.Unk0x0048f0b0(node);
    }
    return object;
}

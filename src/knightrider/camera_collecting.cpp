// Collecting the cameras below a node. CDaviNiCamera and CDaviGameState are the game's names (from its RTTI), the others
// are ours.

#define DAVI_RC_CALLS_BASE_CONSTRUCTOR
#include <new.h>

#include "node_pointer.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CUnkOwnCounted {
public:
    void Unk0x00403d90();
};

class CDaviGameState;

template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other); // 0x004b4340
    ~CDaviRCPtr()
    {
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
    }
    CDaviGameState* m_object;
};

class CUnkPlain;

class CUnk0x00517f80 {
public:
    void Unk0x00517f80(CUnkPlain* p_value);
};

struct CUnkTurn {
    float m_v[9];
};

struct CUnkPlace {
    float m_x;
    float m_y;
    float m_z;
};

class CUnkSceneNode {
public:
    void Unk0x0056af70(float p_time, bool p_unk);
};

// What the camera holds counts its references itself; its release does not mark the count.
class CUnkCameraPart {
public:
    virtual ~CUnkCameraPart();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkCameraNode {
public:
    virtual ~CUnkCameraNode();
    virtual const struct CUnkCameraType* Type() const;
    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }
    void Update() { reinterpret_cast<CUnkSceneNode*>(this)->Unk0x0056af70(0.0f, true); }
    int m_refs; // 0x04
    char m_unk0x08[0x18 - 0x08];
    CUnkCameraNode* m_parent; // 0x18
    char m_unk0x1c[0x2c - 0x1c];
    CUnkTurn m_turn;   // 0x2c
    CUnkPlace m_place; // 0x50
    char m_unk0x5c[0x60 - 0x5c];
    CUnkTurn m_worldTurn;   // 0x60
    CUnkPlace m_worldPlace; // 0x84
    char m_unk0x90[0x154 - 0x90];
    float m_bounds[4]; // 0x154
    char m_unk0x164[0x17c - 0x164];
    CDaviRCPtr<CUnkCameraPart> m_unk0x17c; // 0x17c
};

struct CUnkTopPtr {
    CUnkTopPtr() : m_object(0) {}
    ~CUnkTopPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }
    void operator=(const CDaviRCPtr<CDaviGameState>& p_other)
    {
        const CUnkTopPtr& other = reinterpret_cast<const CUnkTopPtr&>(p_other);
        if (other.m_object) {
            other.m_object->AddRef();
        }
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
        m_object = other.m_object;
    }
    CUnkCameraNode* m_object;
};

struct CUnkClimber {
    CUnkClimber(CUnkCameraNode* p_node) : m_node(reinterpret_cast<NiNode*>(p_node)) {}
    ~CUnkClimber()
    {
        if (m_node.m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_node.m_object)->Unk0x00403d90();
        }
    }
    CUnkCameraNode* Get() const { return reinterpret_cast<CUnkCameraNode*>(m_node.m_object); }
    CDaviRCPtr<NiNode> m_node;
};

inline CDaviRCPtr<CDaviGameState> TopOf(CUnkCameraNode* p_node)
{
    CUnkClimber top(p_node->m_parent);
    if (top.Get()) {
        while (top.Get()->m_parent) {
            reinterpret_cast<CUnk0x00517f80*>(&top)->Unk0x00517f80(reinterpret_cast<CUnkPlain*>(top.Get()->m_parent));
        }
    }
    return reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(top);
}

bool Unk0x0048deb0(CDaviRCPtr<CUnkSceneNode> p_scene, CDaviGameState* p_state);
typedef bool (*CUnkTakeOut)(CDaviRCPtr<CDaviGameState> p_scene, CUnkCameraNode* p_node);

// VTABLE: KNIGHTRIDER 0x00610ec4
class CDaviNiCamera : public CDaviRC {
public:
    CDaviNiCamera(CUnkCameraNode* p_node, bool p_free);
    virtual ~CDaviNiCamera();
    bool Unk0x004854c0();
    CDaviRCPtr<CUnkCameraNode> m_node; // 0x08
    float m_first;  // 0x0c
    float m_second; // 0x10
    int m_unk0x14;
    int m_unk0x18;
};

// SYNTHETIC: KNIGHTRIDER 0x004853d0
// CDaviNiCamera::`scalar deleting destructor'

CDaviNiCamera::~CDaviNiCamera()
{
    CUnkCameraNode* node = m_node.Get();
    if (node) {
        node->m_unk0x17c = 0;
    }
}

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004854c0
bool CDaviNiCamera::Unk0x004854c0()
{
    CUnkTopPtr top;
    bool done = false;
    m_node->Update();
    top = TopOf(m_node.Get());
    if (top.m_object) {
        m_node->Update();
        CUnkPlace place = m_node->m_worldPlace;
        CUnkTurn turn = m_node->m_worldTurn;
        if (reinterpret_cast<CUnkTakeOut>(Unk0x0048deb0)(reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(top), m_node.Get())) {
            m_node->m_turn = turn;
            m_node->m_place = place;
            m_node->Update();
            done = true;
        }
    }
    return done;
}

#pragma auto_inline(on)
void Unk0x00485440(const float* p_bounds, float* p_first, float* p_second);

inline CDaviNiCamera::CDaviNiCamera(CUnkCameraNode* p_node, bool p_free) : m_node(p_node), m_unk0x14(0), m_unk0x18(0)
{
    if (p_free) {
        Unk0x004854c0();
    }
    Unk0x00485440(m_node->m_bounds, &m_first, &m_second);
}

CDaviRCPtr<CDaviRC>* Unk0x004c9460(CDaviRCPtr<CDaviRC>* p_first, CDaviRCPtr<CDaviRC>* p_last, CDaviRCPtr<CDaviRC>* p_to);

struct CUnkCameraRow {
    void Add(const CDaviRCPtr<CDaviNiCamera>& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CDaviRCPtr<CDaviRC>* items = (CDaviRCPtr<CDaviRC>*) operator new(capacity * 4);
            Unk0x004c9460(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CDaviRCPtr<CDaviGameState>(reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_item));
        m_count++;
    }

    CDaviRCPtr<CDaviRC>* m_items; // 0x00
    int m_count;                  // 0x04
    int m_capacity;               // 0x08
};

struct CUnkCameraType {
    const char* m_name;
    const CUnkCameraType* m_base;
};

// GLOBAL: KNIGHTRIDER 0x0065caf8
CUnkCameraType g_unk0x0065caf8;

class CUnkNodeUser {
public:
    int m_unk0x00;
    bool m_used;
    CUnkCameraRow m_entries; // 0x08
};

struct CUnkModelWalk {
    CUnkNodeUser* m_user;
    bool m_owned;
};

class CUnkWalkedNode;
struct CUnkWalkPath;

inline bool IsCamera(CUnkCameraNode* p_node)
{
    for (const CUnkCameraType* type = p_node->Type(); type; type = type->m_base) {
        if (type == &g_unk0x0065caf8) {
            return true;
        }
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x004859b0
void Unk0x004859b0(CUnkWalkedNode* p_node, void* p_user, CUnkWalkPath* p_path)
{
    CUnkCameraNode* node = reinterpret_cast<CUnkCameraNode*>(p_node);
    if (node && IsCamera(node)) {
        CUnkModelWalk* walk = static_cast<CUnkModelWalk*>(p_user);
        bool owned = walk->m_owned;
        CUnkNodeUser* user = walk->m_user;
        user->m_entries.Add(CDaviRCPtr<CDaviNiCamera>(new CDaviNiCamera(node, owned)));
    }
}

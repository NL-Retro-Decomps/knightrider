// A scene is read from a file and takes the place of the old one. CDaviNiScene is the game's name (from its RTTI), the
// others are ours.

#include "ni_scene.h"

struct CUnkRtti {
    const char* m_name; // 0x00
    CUnkRtti* m_base;   // 0x04
};

class CUnkKindObject;

struct CUnkKindPointer {
    ~CUnkKindPointer();

    CUnkKindObject* m_object;
};

// Counted like a CDaviRC, but the release leaves the count alone before the delete.
class CUnkKindObject {
public:
    virtual ~CUnkKindObject();
    virtual const CUnkRtti* GetKind() const; // 0x04
    virtual void v08(), v0c(), v10(), v14(), v18(), v1c(), v20(), v24(), v28(), v2c(), v30(), v34(), v38(), v3c();
    virtual void v40(), v44(), v48(), v4c(), v50(), v54(), v58(), v5c(), v60(), v64(), v68(), v6c(), v70(), v74();
    virtual void v78(), v7c(), v80(), v84(), v88(), v8c(), v90(), v94(), v98(), v9c(), va0();
    virtual CUnkKindPointer DetachAt(unsigned int p_index); // 0xa4

    void AddRef() { m_refs++; }
    __forceinline void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

inline CUnkKindPointer::~CUnkKindPointer()
{
    if (m_object) {
        m_object->Release();
    }
}

static inline bool IsKindIn(const CUnkKindObject* p_object, const void* p_kind)
{
    for (const CUnkRtti* kind = p_object->GetKind(); kind; kind = kind->m_base) {
        if (kind == p_kind) {
            return true;
        }
    }
    return false;
}

static inline CUnkKindObject* CastKind(const void* p_kind, CUnkKindObject* p_object)
{
    return p_object ? (IsKindIn(p_object, p_kind) ? p_object : 0) : 0;
}

class CUnkPlainCounted {
public:
    virtual ~CUnkPlainCounted();

    int m_refs; // 0x04
};

class NiNode;

// The counted pointer to a node, whose constructor is a call (leaf_getters_100c.cpp).
template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // 0x00490050

    NiNode* m_object;
};

class CUnkCarriedSet {
public:
    void Unk0x0048fc80(CDaviRCPtr<CUnkPlainCounted> p_value); // leaf_methods_three.cpp: takes one out
    void Unk0x0043b270(CDaviRCPtr<CUnkPlainCounted> p_value); // leaf_methods_three.cpp: puts one in
};

// The cast only changes the type of the argument, so that the counted pointer is made by 0x00490050.
typedef void (CUnkCarriedSet::*CUnkTakeOrPut)(CDaviRCPtr<NiNode>);

class CUnkSceneGroup : public CUnkKindObject {
public:
    void TakeOut(CUnkPlainCounted* p_carried)
    {
        (m_set.*reinterpret_cast<CUnkTakeOrPut>(&CUnkCarriedSet::Unk0x0048fc80))(reinterpret_cast<NiNode*>(p_carried));
    }
    void PutIn(CUnkPlainCounted* p_carried)
    {
        (m_set.*reinterpret_cast<CUnkTakeOrPut>(&CUnkCarriedSet::Unk0x0043b270))(reinterpret_cast<NiNode*>(p_carried));
    }

    char m_unk0x08[0x1c - 0x08];
    float m_ball[4]; // 0x1c
    char m_unk0x2c[0xbc - 0x2c];
    CUnkCarriedSet m_set; // 0xbc
    char m_unk0xbd[0xec - 0xbd];
    unsigned int m_childCount; // 0xec
};

// A reader of scene files, of the engine.
class CUnkStream {
public:
    CUnkStream();
    ~CUnkStream();
    bool Unk0x0059a450(const char* p_path);

    char m_unk0x00[0x54];
    CUnkKindObject** m_objects; // 0x54
    char m_unk0x58[0x98 - 0x58];
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp
extern int g_unk0x0065d05c; // of group_loads.cpp
extern bool g_unk0x0065d0c8;

class CFixedProperty;

// The release of these pointers is a call.
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr(); // 0x0043b940

    CFixedProperty* m_object;
};

// Without this step another place on the stack is chosen for an error text. Found by searching.
static inline bool IsGroup(CUnkKindObject* p_object)
{
    return p_object && IsKindIn(p_object, &g_unk0x0065cdb0);
}

static inline void DropCameras(CUnkNodeUser& p_user)
{
    reinterpret_cast<DaviArray<CDaviRCPtr<CFixedProperty> >&>(p_user.m_cameras).Clear(false);
    p_user.m_unk0x00 = 0;
}

// The scene, under the name that its other function has in kind_and_state_steps.cpp.
class CUnkNodeOwner {
public:
    void Unk0x0048a0d0(void* p_owner);
};

inline void CDaviNiScene::SetScene(CUnkSceneGroup* p_scene)
{
    CUnkSceneGroup* old = m_scene.Get();
    if (old && m_carried) {
        old->TakeOut(m_carried);
    }
    m_scene = p_scene;
    CUnkSceneGroup* now = m_scene.Get();
    if (now && m_carried) {
        now->PutIn(m_carried);
    }
}

// Reads another scene from a file and puts it in place of the old one.
// FUNCTION: KNIGHTRIDER 0x0048a290
bool CDaviNiScene::Unk0x0048a290(const DaviString& p_path, DaviString& p_error, void* p_owner)
{
    m_path = p_path;
    CUnkStream stream;
    g_unk0x0065d05c = 0;
    g_unk0x0065d0c8 = false;
    if (!stream.Unk0x0059a450(p_path.Text())) {
        p_error = DaviString::Format("Cannot load file %s (error %d, [%s])", p_path.Text(), g_unk0x0065d05c,
                                     &g_unk0x0065d0c8);
        return false;
    }
    CUnkKindObject* object = stream.m_objects[0];
    if (!IsGroup(object)) {
        p_error = DaviString::Format("Cannot load file %s; object[0] is not a NiNode", p_path.Text());
        return false;
    }
    CUnkSceneGroup* scene = static_cast<CUnkSceneGroup*>(CastKind(&g_unk0x0065cdb0, object));
    if (m_scene.Get()) {
        for (unsigned int i = 0; i < m_scene->m_childCount; i++) {
            m_scene->DetachAt(i);
        }
        DropCameras(m_user);
    }
    SetScene(scene);
    reinterpret_cast<CUnkNodeOwner*>(this)->Unk0x0048a0d0(p_owner);
    return true;
}

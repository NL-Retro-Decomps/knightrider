// Loading the nodes of a graphical game object and hanging them in the scene. All names are ours.

#include "davi_string.h"
#include "graphical_object_nodes.h"

class NiNode;

template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // leaf_getters_100c.cpp
    CDaviRCPtr(const CDaviRCPtr<NiNode>& p_other);
    ~CDaviRCPtr();

    NiNode* m_object;
};

struct CUnkOwnCounted {
    void Unk0x00403d90(); // node_iterators.cpp: releases
};

// A node that a function gives back; its end is a call here.
struct CUnkLoadedNode {
    CUnkLoadedNode(const CDaviRCPtr<CUnkGraphicalNode>& p_node) : m_node(p_node.Get())
    {
        if (m_node) {
            m_node->AddRef();
        }
    }
    ~CUnkLoadedNode()
    {
        if (m_node) {
            reinterpret_cast<CUnkOwnCounted*>(m_node)->Unk0x00403d90();
        }
    }

    const CDaviRCPtr<CUnkGraphicalNode>& Pointer() const
    {
        return reinterpret_cast<const CDaviRCPtr<CUnkGraphicalNode>&>(*this);
    }

    CUnkGraphicalNode* m_node;
};

class CUnkMarkerNode : public CUnkGraphicalNode {
public:
    CUnkMarkerNode(); // maker_factory_methods.cpp

    char m_unk0x100[0x110 - 0x100];
};

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b1f0(); // leaf_methods_three.cpp
    void Unk0x0056b5b0(); // leaf_methods_three.cpp
};

class CUnkNamedParticles {
public:
    void Unk0x0058c460(const char* p_name); // the engine's: sets the name of a node
};

class CUnk0x004a6b10 {
public:
    int Unk0x004a6b10(); // trivial_methods.cpp: gives the object

    int m_object;
};

// The files of parts that are kept loaded.
class CUnkPartCache {
public:
    bool Unk0x004892c0(const DaviString& p_path, CDaviRCPtr<NiNode> p_parent, const DaviString& p_name,
                       CDaviRCPtr<CUnkGraphicalNode>& p_part, DaviString p_look, bool p_unk);
};

int Unk0x00432ac0(int p_unk);   // leaf_methods_three.cpp
void Unk0x00432b80();           // leaf_getters_100d.cpp
void Unk0x005117c0(int p_unk);  // driver_states_and_adapters.cpp

// Of named_part_attaching.cpp, which has a class of its own for the nodes; here it is called with the pointers above.
class CUnkKindObject;
bool Unk0x0048e130(const DaviString& p_path, CDaviRCPtr<CUnkKindObject> p_parent, const DaviString& p_name,
                   CDaviRCPtr<CUnkKindObject>& p_part);
typedef bool (*CUnkPartLoad)(const DaviString& p_path, CDaviRCPtr<NiNode> p_parent, const DaviString& p_name,
                             CDaviRCPtr<CUnkGraphicalNode>& p_part);

// Set while the nodes of an object are loaded.
struct CUnkLoadMode {
    CUnkLoadMode(int p_mode) { Unk0x00432ac0(p_mode); }
    ~CUnkLoadMode() { Unk0x00432b80(); }
};

class CUnkGraphicalObject;

class CUnkIndexOf {
public:
    virtual DaviString Look(CUnkGraphicalObject* p_owner, int p_unk); // vtable+0x00
    virtual int Unk0x04(void* p_owner, int p_unk);                    // vtable+0x04
};

// How the nodes of an object are made.
class CUnkGraphicalSetup : public CUnkIndexOf {
public:
    char m_unk0x04[0x10 - 0x04];
    CUnk0x004a6b10 m_cache; // 0x10
    char m_unk0x14[0x1c - 0x14];
    CUnkGraphicalNode* m_parent; // 0x1c
    CUnkGraphicalTurn m_turn;    // 0x20
    CUnkGraphicalPlace m_place;  // 0x44
    DaviString m_name;           // 0x50
    char m_unk0x54[0x56 - 0x54];
    bool m_unk0x56;
    bool m_damaged; // 0x57
};

class CUnkPicked {
public:
    void Unk0x00504810(CUnkIndexOf* p_index, int p_unk); // driver_and_wheel_methods.cpp
};

class CUnkDamagedBody {
public:
    void Unk0x00513220(); // vehicle_steps_two.cpp
};

struct CUnkGraphicalType {
    char m_unk0x00[0x0c];
    int m_objects; // 0x0c
};

class CUnkGraphicalObject {
public:
    void Unk0x00503f00(CUnkGraphicalSetup* p_setup, int p_unk);
    CUnkLoadedNode Unk0x00504030(CUnkGraphicalSetup* p_setup, int p_unk);

    char m_unk0x00[0x6c];
    CUnkGraphicalType* m_type; // 0x6c
    char m_unk0x70[0x110 - 0x70];
    int m_state; // 0x110
    char m_unk0x114[0x154 - 0x114];
    CDaviRCPtr<CUnkGraphicalNode> m_part; // 0x154
    DaviString m_path;                    // 0x158
    DaviString m_partName;                // 0x15c
    char m_unk0x160[0x174 - 0x160];
    CDaviRCPtr<CUnkGraphicalNode> m_node; // 0x174
    char m_unk0x178[0x1fc - 0x178];
    int m_kind; // 0x1fc
};

// FUNCTION: KNIGHTRIDER 0x00503f00
void CUnkGraphicalObject::Unk0x00503f00(CUnkGraphicalSetup* p_setup, int p_unk)
{
    m_node = Unk0x00504030(p_setup, p_unk).Pointer();
    reinterpret_cast<CUnkPicked*>(this)->Unk0x00504810(p_setup, p_unk);
    if (p_setup->m_damaged) {
        reinterpret_cast<CUnkDamagedBody*>(this)->Unk0x00513220();
    }
    DaviString name = DaviString::Format("%s of %s_%d", "VehicleRoot", p_setup->m_name.Text(), m_type->m_objects);
    reinterpret_cast<CUnkNamedParticles*>(m_node.Get())->Unk0x0058c460(name.Text());
    m_node->m_turn = p_setup->m_turn;
    m_node->m_place = p_setup->m_place;
    p_setup->m_parent->Attach(m_node.Get(), 1);
    reinterpret_cast<CUnkSceneNodeTimer*>(m_node.Get())->Unk0x0056b1f0();
    reinterpret_cast<CUnkSceneNodeTimer*>(m_node.Get())->Unk0x0056b5b0();
    m_node->Update(-1.0f, 1);
}

// FUNCTION: KNIGHTRIDER 0x00504030
CUnkLoadedNode CUnkGraphicalObject::Unk0x00504030(CUnkGraphicalSetup* p_setup, int p_unk)
{
    CDaviRCPtr<CUnkGraphicalNode> root = new CUnkMarkerNode;
    int mode = 1;
    if (m_kind == 5) {
        mode = 0;
    }
    CUnkLoadMode loading(mode);
    DaviString path = m_path;
    CDaviRCPtr<CUnkGraphicalNode> part;
    if (p_setup->m_cache.m_object && m_state != 1) {
        reinterpret_cast<CUnkPartCache*>(p_setup->m_cache.Unk0x004a6b10())
            ->Unk0x004892c0(path, CDaviRCPtr<NiNode>(0), m_partName, part, p_setup->Look(this, p_unk),
                            p_setup->m_unk0x56);
    }
    else {
        reinterpret_cast<CUnkPartLoad>(Unk0x0048e130)(path, CDaviRCPtr<NiNode>(0), m_partName, part);
    }
    Unk0x005117c0(reinterpret_cast<int>(part.Get()));
    root->Attach(part.Get(), 1);
    root->Update(-1.0f, 1);
    reinterpret_cast<CUnkSceneNodeTimer*>(part.Get())->Unk0x0056b5b0();
    reinterpret_cast<CUnkSceneNodeTimer*>(part.Get())->Unk0x0056b1f0();
    m_part = part;
    return root;
}

// Walks through the nodes of a scene, and steps of object types, vehicles and the sound settings.
// CDaviGameObjectWithPhysicsType and CAppGameObjectDedicatedType are the game's names (from its RTTI), the
// others are ours.

#include <string.h>

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

struct CUnkRtti {
    const char* m_name;
    const CUnkRtti* m_base; // 0x04
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp

struct CUnkShownPart {
    char m_unk0x00[0x50];
    float m_value; // 0x50
    int m_changes; // 0x54
};

class CUnkEffectMesh {
public:
    virtual void Unk0x00();
    virtual const CUnkRtti* GetRtti() const; // vtable+0x04
    CUnkShownPart* Unk0x0056ae80(int p_kind);

    bool IsKindOf(const CUnkRtti* p_rtti) const
    {
        for (const CUnkRtti* rtti = GetRtti(); rtti; rtti = rtti->m_base) {
            if (rtti == p_rtti) {
                return true;
            }
        }
        return false;
    }

    char m_unk0x04[0xe4 - 0x04];
    CUnkEffectMesh** m_children; // 0xe4
    char m_unk0xe8[4];
    unsigned int m_size; // 0xec
};

// The engine's own.
#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x0056ae80
// CUnkEffectMesh::Unk0x0056ae80

CUnkShownPart* CUnkEffectMesh::Unk0x0056ae80(int p_kind)
{
    return 0;
}
#pragma auto_inline(on)

// The node when it is a group.
inline CUnkEffectMesh* Group(CUnkEffectMesh* p_node)
{
    return p_node ? (p_node->IsKindOf(reinterpret_cast<const CUnkRtti*>(&g_unk0x0065cdb0)) ? p_node : 0) : 0;
}

// Gives a value to a node and to all below it.
// FUNCTION: KNIGHTRIDER 0x004f0340
void Unk0x004f0340(void* p_target, float p_value)
{
    CUnkEffectMesh* node = static_cast<CUnkEffectMesh*>(p_target);
    CUnkShownPart* part = node->Unk0x0056ae80(3);
    if (part) {
        part->m_value = p_value;
        part->m_changes++;
    }
    CUnkEffectMesh* group = Group(node);
    if (group) {
        for (unsigned int i = 0; i < group->m_size; i++) {
            CUnkEffectMesh* child = group->m_children[i];
            if (child) {
                Unk0x004f0340(child, p_value);
            }
        }
    }
}

bool Unk0x004e91c0(void* p_unk, const DaviString& p_name); // effect_and_level_forwards.cpp

struct CUnkModelNode {
    CUnkEffectMesh* Unk0x004f97d0(void* p_node);

    DaviString m_name; // 0x00
};

// The node with this name, in a node or below it.
// FUNCTION: KNIGHTRIDER 0x004f97d0
CUnkEffectMesh* CUnkModelNode::Unk0x004f97d0(void* p_node)
{
    CUnkEffectMesh* node = static_cast<CUnkEffectMesh*>(p_node);
    if (Unk0x004e91c0(node, m_name)) {
        return node;
    }
    for (unsigned int i = 0; i < node->m_size; i++) {
        CUnkEffectMesh* child = Group(node->m_children[i]);
        if (child) {
            CUnkEffectMesh* found = Unk0x004f97d0(child);
            if (found) {
                return found;
            }
        }
    }
    return 0;
}

class CUnkNiObject {
public:
    virtual ~CUnkNiObject();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

bool Unk0x0048ea80(CUnkNiObject* p_object, void* p_unk); // kind_and_state_steps.cpp

struct CUnkTypeScene {
    char m_unk0x00[0x0c];
    void* m_root; // 0x0c
};

struct CUnkTypeLevel {
    char m_unk0x00[8];
    CUnkTypeScene* m_scene; // 0x08
};

class CDaviGameObjectWithPhysicsType {
public:
    void Unk0x004be320(CUnkTypeLevel* p_level);

    char m_unk0x00[0x34];
    DaviArray<CDaviRCPtr<CUnkNiObject> > m_nodes; // 0x34
    char m_unk0x40[0x4c - 0x40];
    bool m_unk0x4c; // 0x4c
};

// FUNCTION: KNIGHTRIDER 0x004be320
void CDaviGameObjectWithPhysicsType::Unk0x004be320(CUnkTypeLevel* p_level)
{
    if (m_unk0x4c) {
        void* root = p_level->m_scene->m_root;
        for (int i = 0; i < m_nodes.Count(); i++) {
            Unk0x0048ea80(m_nodes[i].Get(), root);
        }
    }
    m_nodes.Clear(true);
}

class CAppGameObjectDedicatedType {
public:
    void Unk0x005281e0(CUnkTypeLevel* p_level);

    char m_unk0x00[0x54];
    DaviArray<CDaviRCPtr<CUnkNiObject> > m_nodes; // 0x54
};

// FUNCTION: KNIGHTRIDER 0x005281e0
void CAppGameObjectDedicatedType::Unk0x005281e0(CUnkTypeLevel* p_level)
{
    void* root = p_level->m_scene->m_root;
    for (int i = 0; i < m_nodes.Count(); i++) {
        Unk0x0048ea80(m_nodes[i].Get(), root);
    }
    m_nodes.Clear(true);
}

class CUnkDrivenPart : public CDaviRC {
public:
    CUnkDrivenPart(void* p_owner, int p_unk0, int p_unk1);
    virtual ~CUnkDrivenPart();

    char m_unk0x08[0x0e - 0x08];
    bool m_on; // 0x0e
    char m_unk0x0f[0xb0 - 0x0f];
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x005105e0
CUnkDrivenPart::CUnkDrivenPart(void* p_owner, int p_unk0, int p_unk1)
{
}
#pragma auto_inline(on)

struct CUnkDrivenType {
    char m_unk0x00[0x14];
    bool m_unk0x14;
};

class CUnkPartOwner {
public:
    void Unk0x00504730(int p_unk0, int p_unk1);
    bool IsOn() const { return m_unk0x08 || m_type->m_unk0x14; }

    char m_unk0x00[8];
    bool m_unk0x08;
    char m_unk0x09[0x6c - 0x09];
    CUnkDrivenType* m_type; // 0x6c
    char m_unk0x70[0x174 - 0x70];
    CDaviRCPtr<CDaviRC> m_unk0x174;
    char m_unk0x178[0x1a8 - 0x178];
    CDaviRCPtr<CUnkDrivenPart> m_part; // 0x1a8
};

// FUNCTION: KNIGHTRIDER 0x00504730
void CUnkPartOwner::Unk0x00504730(int p_unk0, int p_unk1)
{
    m_part = new CUnkDrivenPart(m_unk0x174.Get(), p_unk0, p_unk1);
    m_part->m_on = IsOn();
}

class CLeaf0x004d7090 {
public:
    char* Unk0x004d7090(int p_unk); // leaf_getters_50.cpp
};

class CUnkProviderChoice {
public:
    bool Unk0x004d70a0(int p_index); // provider_choosing.cpp
};

struct CUnkSoundBank {
    char m_unk0x00[0x228];
    int m_providerCount; // 0x228
};

CUnkSoundBank* Unk0x004d6cc0(); // voice_factory.cpp

class CUnk0x004d2870 {
public:
    int ProviderCount() const { return m_unk0x38 ? Unk0x004d6cc0()->m_providerCount : 0; }
    const DaviString& ProviderName(int p_index) const
    {
        // LIKELY: both ways were the same in the original too, as only the test is left of it.
        if (!m_unk0x38) {
            return *reinterpret_cast<const DaviString*>(
                reinterpret_cast<CLeaf0x004d7090*>(Unk0x004d6cc0())->Unk0x004d7090(p_index));
        }
        return *reinterpret_cast<const DaviString*>(
            reinterpret_cast<CLeaf0x004d7090*>(Unk0x004d6cc0())->Unk0x004d7090(p_index));
    }
    bool Choose(int p_index) const
    {
        if (!m_unk0x38) {
            return true;
        }
        return reinterpret_cast<CUnkProviderChoice*>(Unk0x004d6cc0())->Unk0x004d70a0(p_index);
    }

    char m_unk0x00[0x38];
    bool m_unk0x38; // 0x38
};

extern CUnk0x004d2870* g_unk0x0065b5f4;

class CUnkProviderUser {
public:
    bool Unk0x004e8630(const DaviString& p_name);
};

// Takes the first sound provider whose name has this text in it and that works.
// FUNCTION: KNIGHTRIDER 0x004e8630
bool CUnkProviderUser::Unk0x004e8630(const DaviString& p_name)
{
    bool found = false;
    for (int i = 0; i < g_unk0x0065b5f4->ProviderCount(); i++) {
        if (strstr(g_unk0x0065b5f4->ProviderName(i).Text(), p_name.Text())) {
            found = g_unk0x0065b5f4->Choose(i);
            if (found) {
                break;
            }
        }
    }
    return found;
}

class CDaviGameState : public CUnkNiObject {
};

// The linker kept one copy of equal copy constructors, the one of game_state_tree.cpp: it is declared here.
template <>
CDaviRCPtr<CDaviGameState>::CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

class CUnkTripleRow {
public:
    void* m_items;  // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

class CUnkTripleHolder {
public:
    void Unk0x005130a0(const CUnkTripleRow& p_other); // row_growth_and_walks.cpp
};

class CUnkRowUser {
public:
    void Unk0x0048d0e0(CDaviRCPtr<CDaviGameState> p_node, const CUnkTripleRow& p_row);

    char m_unk0x00[0x110 - 0xdc];
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0048d0e0
void CUnkRowUser::Unk0x0048d0e0(CDaviRCPtr<CDaviGameState> p_node, const CUnkTripleRow& p_row)
{
}
#pragma auto_inline(on)

class CUnkCallee0x004ffad0 {
public:
    void Unk0x004ffad0(int p_unk);

    char m_unk0x00[0xcc];
    CUnkTripleRow* m_rows; // 0xcc
    int m_rowCount;        // 0xd0
    int m_unk0xd4;
    int m_row;          // 0xd8
    CUnkRowUser m_user; // 0xdc
    int m_unk0x110;
    int m_unk0x114;
    char m_holder[0x174 - 0x118];      // 0x118
    CDaviRCPtr<CDaviGameState> m_node; // 0x174
};

// FUNCTION: KNIGHTRIDER 0x004ffad0
void CUnkCallee0x004ffad0::Unk0x004ffad0(int p_unk)
{
    if (m_rowCount > 0 && m_row != p_unk) {
        m_user.Unk0x0048d0e0(m_node, m_rows[p_unk]);
        if (m_unk0x110 == 1) {
            reinterpret_cast<CUnkTripleHolder*>(m_holder)->Unk0x005130a0(m_rows[p_unk]);
        }
        m_row = p_unk;
    }
}

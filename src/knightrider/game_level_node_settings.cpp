// Reading the settings of a node of a level from the ini text that the node carries. CDaviGameLevelNodeInfo is the game's
// name (from its RTTI); the other names are ours, those of the members after the keys they are read from.

#define NODE_POINTER_IS_PASSED_ON
#include "ini_file.h"
#include "node_pointer.h"

#include <string.h>

// The type information of an engine object.
class CUnkRtti {
public:
    const char* m_name;
    const CUnkRtti* m_base; // 0x04
};

class CUnkTypedNode {
public:
    virtual void V00();
    virtual const CUnkRtti* GetKind() const; // vtable+0x04

    bool IsKindOf(const CUnkRtti* p_kind) const
    {
        for (const CUnkRtti* kind = GetKind(); kind; kind = kind->m_base) {
            if (kind == p_kind) {
                return true;
            }
        }
        return false;
    }
};

// A type of game objects, STRONGLY SUPPORTED as CDaviGameObjectType of object_types.h; see game_level_type_adding.cpp.
class CUnkNamedItem;

// The game object of a node, as far as used here; game_object_constructor.cpp has all of it.
struct CUnkNodeObject {
    char m_unk0x00[0x6c];
    CUnkNamedItem* m_type; // 0x6c
};

class CUnkObjectData : public CUnkTypedNode {
public:
    char m_unk0x04[0x10 - 4];
    CUnkObjectData* m_next;   // 0x10
    CUnkNodeObject* m_object; // 0x14
};

class CUnk0x00530cd0 {
public:
    int Unk0x00530cd0(); // trivial_methods.cpp: the first extra data
};

class CUnk0x0051e0a0;
extern CUnk0x0051e0a0 g_unk0x0065ad38; // name_links.cpp: the type of the extra data of a game object
extern CUnkRtti g_unk0x0065cd78;       // leaf_methods_eleven.cpp: the type of a shape

struct CUnkKindList {
    char m_unk0x00[0xe4];
    CUnkTypedNode** m_children; // 0xe4
    int m_unk0xe8;
    unsigned int m_count; // 0xec
};

// As 0x004bac50 (leaf_methods_three.cpp).
inline CUnkNodeObject* ObjectOf(int p_node)
{
    CUnkObjectData* data =
        reinterpret_cast<CUnkObjectData*>(reinterpret_cast<CUnk0x00530cd0*>(p_node)->Unk0x00530cd0());
    while (data) {
        if (data->IsKindOf(reinterpret_cast<const CUnkRtti*>(&g_unk0x0065ad38))) {
            break;
        }
        data = data->m_next;
    }
    if (data) {
        return data->m_object;
    }
    return 0;
}

// As 0x004b5ec0 (leaf_methods_three.cpp).
inline bool HasOnlyShapes(const CUnkKindList* p_list)
{
    bool found = false;
    for (unsigned int i = 0; i < p_list->m_count; i++) {
        CUnkTypedNode* child = p_list->m_children[i];
        if (child) {
            if (!child->IsKindOf(&g_unk0x0065cd78)) {
                return false;
            }
            found = true;
        }
    }
    return found;
}

// The same object as CDaviGameLevel in game_level_constructor.cpp.
class CUnkLevelTypes {
public:
    CUnkNamedItem* Unk0x004b5300(CDaviRCPtr<NiNode> p_node, CDaviIniFile** p_file, int p_unused); // node_type_finding.cpp
};

class CDaviGameLevelNodeInfo {
public:
    virtual ~CDaviGameLevelNodeInfo();

    void Unk0x004b5be0(int p_node, int p_level, int p_unused);

    bool m_owns;               // 0x04
    CDaviIniFile* m_file;      // 0x08
    CUnkNamedItem* m_type;     // 0x0c
    CUnkNodeObject* m_object;  // 0x10
    bool m_hidden;             // 0x14: one of the next three
    bool m_invisible;          // 0x15
    bool m_occluder;           // 0x16
    bool m_ignore;             // 0x17
    bool m_onlyShapes;         // 0x18
    bool m_road;               // 0x19
    bool m_shadowReceiver;     // 0x1a
};

// The type comes from the settings, but when the node has a game object already, the type of that object counts.
// A node receives shadows when its "PHYSICS" section is active, has "RemoveGraphics", gets its shape from "triangles", is
// of the type "floor" and can be driven on. "IsShadowReceiver" with 0 or 1 in "Viz" goes before that. A quirk of the
// original: that value is only looked at when there is a "PHYSICS" section, without one it has no effect. "IsSolid" is
// read and not used.
// FUNCTION: KNIGHTRIDER 0x004b5be0
void CDaviGameLevelNodeInfo::Unk0x004b5be0(int p_node, int p_level, int p_unused)
{
    // The order of the first four was found by trying.
    m_file = 0;
    m_owns = false;
    m_object = 0;
    m_type = 0;
    m_hidden = false;
    m_invisible = false;
    m_occluder = false;
    m_ignore = false;
    m_onlyShapes = false;
    m_road = false;
    m_shadowReceiver = false;
    m_type = reinterpret_cast<CUnkLevelTypes*>(p_level)->Unk0x004b5300(
        reinterpret_cast<NiNode*>(p_node), &m_file, p_unused);
    m_object = ObjectOf(p_node);
    if (m_object) {
        CUnkNamedItem* type = m_object->m_type;
        if (type != m_type) {
            m_type = type;
        }
    }
    if (m_file) {
        m_owns = true;
        int receiver = -1;
        IniSection* section = m_file->FindSection("Viz");
        if (section) {
            m_invisible = section->GetBool("Invisible", false);
            m_occluder = section->GetBool("Occluder", false);
            m_ignore = section->GetBool("Ignore", false);
            m_road = section->GetBool("IsRoad", false);
            m_hidden = m_occluder || m_invisible || m_ignore;
            receiver = section->GetInt("IsShadowReceiver", -1);
        }
        section = m_file->FindSection("PHYSICS");
        if (section) {
            bool active = section->GetBool("Active", false);
            bool removed = section->GetBool("RemoveGraphics", false);
            section->GetBool("IsSolid", false);
            DaviString feed = section->ReadString("feed", "none");
            int order = _stricmp(feed.Text(), "triangles");
            bool drivable = section->GetBool("IsDrivable", true);
            DaviString type = section->ReadString("type", "none");
            m_shadowReceiver = active && removed && order == 0 && _stricmp(type.Text(), "floor") == 0 && drivable;
            if (receiver >= 0 && receiver <= 1) {
                m_shadowReceiver = receiver == 1;
            }
        }
    }
    m_onlyShapes = HasOnlyShapes(reinterpret_cast<const CUnkKindList*>(p_node));
}

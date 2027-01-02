// What happens to the children of a node that an effect belongs to: they stay, are hidden or are taken away. The
// words come from the settings in the node. The names are ours.

#include <string.h>

#include "davi_rc_ptr.h"
#include "davi_string.h"

DaviString Unk0x0048e3d0(void* p_unk, const char* p_section, const char* p_key, const char* p_default); // scene_node_texts.cpp

// The run-time type of the scene graph's objects, a chain up to the root.
struct CUnkSceneType {
    const char* m_name;          // 0x00
    const CUnkSceneType* m_base; // 0x04
};

class CUnkSceneThing {
public:
    virtual void Delete(int p_flags);
    virtual const CUnkSceneType* GetType();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            if (this) {
                Delete(1);
            }
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0x14 - 0x08];
    unsigned char m_flags; // 0x14
};

// A counted pointer to a child, as node_children_compacting.cpp has it.
struct CUnkChildPtr {
    CUnkChildPtr(CUnkSceneThing* p_object) : m_object(p_object) {}
    ~CUnkChildPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }
    bool operator!=(const CUnkChildPtr& p_other) const { return m_object != p_other.m_object; }

    CUnkSceneThing* m_object; // 0x00
};

class CUnkChildRow {
public:
    void Unk0x004b36e0(); // node_children_compacting.cpp

    void DropEmptyEnd()
    {
        while (m_size > 0) {
            if (reinterpret_cast<CUnkChildPtr*>(m_items)[m_size - 1] != CUnkChildPtr(0)) {
                break;
            }
            m_size--;
        }
    }

    void* m_unk0x00;
    CUnkSceneThing** m_items; // 0x04
    int m_unk0x08;
    unsigned int m_size; // 0x0c
};

class CDaviGameState : public CUnkSceneThing {
public:
    virtual void V08(); virtual void V0c(); virtual void V10(); virtual void V14();
    virtual void V18(); virtual void V1c(); virtual void V20(); virtual void V24();
    virtual void V28(); virtual void V2c(); virtual void V30(); virtual void V34();
    virtual void V38(); virtual void V3c(); virtual void V40(); virtual void V44();
    virtual void V48(); virtual void V4c(); virtual void V50(); virtual void V54();
    virtual void V58(); virtual void V5c(); virtual void V60(); virtual void V64();
    virtual void V68(); virtual void V6c(); virtual void V70(); virtual void V74();
    virtual void V78(); virtual void V7c(); virtual void V80(); virtual void V84();
    virtual void V88(); virtual void V8c(); virtual void V90(); virtual void V94();
    virtual void V98(); virtual void V9c();
    virtual CDaviRCPtr<CUnkSceneThing> Detach(CUnkSceneThing* p_child); // vtable+0xa0

    char m_unk0x18[0xe0 - 0x18];
    CUnkChildRow m_children; // 0xe0
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp

static inline bool IsSceneType(CUnkSceneThing* p_object, const void* p_type)
{
    for (const CUnkSceneType* type = p_object->GetType(); type; type = type->m_base) {
        if (type == p_type) {
            return true;
        }
    }
    return false;
}

static inline CUnkSceneThing* AsSceneType(const void* p_type, CUnkSceneThing* p_object)
{
    return p_object ? (IsSceneType(p_object, p_type) ? p_object : 0) : 0;
}

// FUNCTION: KNIGHTRIDER 0x004e9200
void Unk0x004e9200(CDaviGameState* p_node, bool p_children)
{
    if (!p_node) {
        return;
    }
    DaviString action = Unk0x0048e3d0(p_node, "Effect", "EffectChildrenAction", "Leave");
    if (strcmpi(action.Text(), "Leave") != 0) {
        if (strcmpi(action.Text(), "Hide") == 0) {
            for (unsigned int i = 0; i < p_node->m_children.m_size; i++) {
                CUnkSceneThing* child = p_node->m_children.m_items[i];
                if (child) {
                    child->m_flags |= 1;
                }
            }
        }
        else if (strcmpi(action.Text(), "Remove") == 0) {
            for (unsigned int i = 0; i < p_node->m_children.m_size; i++) {
                CUnkSceneThing* child = p_node->m_children.m_items[i];
                if (child) {
                    p_node->Detach(child);
                }
            }
            p_node->m_children.Unk0x004b36e0();
            p_node->m_children.DropEmptyEnd();
        }
    }
    if (p_children) {
        for (unsigned int i = 0; i < p_node->m_children.m_size; i++) {
            CUnkSceneThing* below = AsSceneType(&g_unk0x0065cdb0, p_node->m_children.m_items[i]);
            if (below) {
                Unk0x004e9200(static_cast<CDaviGameState*>(below), p_children);
            }
        }
    }
}

// Collecting the shapes that a glowing texture works on. CEffectGlowableTexture and CGlowableObject are the game's
// names (from its RTTI), the others are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#include <string.h>

DaviString Unk0x0048e3d0(void* p_unk, const char* p_section, const char* p_key, const char* p_default); // scene_node_texts.cpp

extern const char g_unk0x00610d8c[]; // the empty text, of sound_and_pad_settings.cpp

// The type records of the engine: each one points at the record of its base class.
class CUnkRtti {
public:
    const char* m_name;
    const CUnkRtti* m_base; // 0x04
};

extern CUnkRtti g_unk0x0065cd78; // the type of a shape, of leaf_methods_eleven.cpp
extern int g_unk0x0065cdb0;      // the type of a group, of name_links.cpp

// A node of the engine's tree, with what only a group has.
class CUnkSceneGroup {
public:
    virtual ~CUnkSceneGroup();
    virtual const CUnkRtti* GetRtti() const; // vtable+0x04

    bool IsKindOf(const void* p_rtti) const
    {
        for (const CUnkRtti* rtti = GetRtti(); rtti; rtti = rtti->m_base) {
            if (rtti == p_rtti) {
                return true;
            }
        }
        return false;
    }

    char m_unk0x04[0xe4 - 0x04];
    CUnkSceneGroup** m_children; // 0xe4
    int m_unk0xe8;
    unsigned int m_size; // 0xec
};

inline CUnkSceneGroup* CastTo(const void* p_rtti, CUnkSceneGroup* p_object)
{
    return p_object ? (p_object->IsKindOf(p_rtti) ? p_object : 0) : 0;
}

class CGlowableObject : public CDaviRC {
public:
    CGlowableObject(); // member_constructors2.cpp

    int m_unk0x08[6];
};

class CUnkPlainCounted;

class CUnkRefreshed {
public:
    void Unk0x00502e10(CUnkPlainCounted* p_object); // driver_states_and_adapters.cpp: takes the shape
};

// The linker kept one copy of equal functions. The row below moves its items with this one, and copies an item with the
// constructor of CDaviRCPtr<CDaviGameState> that follows.
CDaviRCPtr<CDaviRC>* Unk0x004c9460(
    CDaviRCPtr<CDaviRC>* p_first, CDaviRCPtr<CDaviRC>* p_last, CDaviRCPtr<CDaviRC>* p_to); // leaf_methods_twelve.cpp

class CDaviGameState;

template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other); // game_state_tree.cpp

    void* m_object;
};

class CUnkGlowableRow {
public:
    void Add(const CDaviRCPtr<CDaviRC>& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CDaviRCPtr<CDaviRC>* items = (CDaviRCPtr<CDaviRC>*) operator new(capacity * sizeof(CDaviRCPtr<CDaviRC>));
            Unk0x004c9460(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count)
            CDaviRCPtr<CDaviGameState>(reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_item));
        m_count++;
    }

    CDaviRCPtr<CDaviRC>* m_items; // 0x00
    int m_count;                  // 0x04
    int m_capacity;               // 0x08
};

class CEffectGlowableTexture {
public:
    void Unk0x004f0cb0(CUnkSceneGroup* p_node, int p_depth);

    char m_unk0x00[0xd8];
    CUnkGlowableRow m_glowing; // 0xd8
};

// Makes a glowing object of every shape below the node. Nodes further down that have a type of their own are left
// out, with all that is below them.
// FUNCTION: KNIGHTRIDER 0x004f0cb0
void CEffectGlowableTexture::Unk0x004f0cb0(CUnkSceneGroup* p_node, int p_depth)
{
    if (p_depth > 0) {
        DaviString type = Unk0x0048e3d0(p_node, "General", "Type", g_unk0x00610d8c);
        if (_strcmpi(type.Text(), g_unk0x00610d8c)) {
            return;
        }
    }
    for (unsigned int i = 0; i < p_node->m_size; i++) {
        CUnkSceneGroup* shape = CastTo(&g_unk0x0065cd78, p_node->m_children[i]);
        if (shape) {
            CGlowableObject* object = new CGlowableObject;
            reinterpret_cast<CUnkRefreshed*>(object)->Unk0x00502e10(reinterpret_cast<CUnkPlainCounted*>(shape));
            m_glowing.Add(CDaviRCPtr<CDaviRC>(object));
        }
        else {
            CUnkSceneGroup* group = CastTo(&g_unk0x0065cdb0, p_node->m_children[i]);
            if (group) {
                Unk0x004f0cb0(group, p_depth + 1);
            }
        }
    }
}

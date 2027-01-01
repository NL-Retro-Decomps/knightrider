// Collecting what a level has to make from the nodes of its scene. CDaviGameLevelStateCreateObjects is the game's name
// (from its RTTI), the others are ours.

#include "davi_string.h"
#include "level_making_state.h"

#include <string.h>

inline void* operator new(unsigned int, void* p_where)
{
    return p_where;
}

struct IniEntry;
struct IniSection;

// The rows grow with the functions that the linker kept for the rows of an ini file. The classes are specialized as a
// whole, so that those stay calls.
template <class T>
class DaviArray;

template <>
class DaviArray<IniEntry*> {
public:
    void Reserve(int p_capacity); // 0x0043bd00
};

template <>
class DaviArray<DaviString> {
public:
    void Reserve(int p_capacity); // 0x0043b990
};

template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const; // 0x0052ef10
};

// The sorted row of davi_sorted_array.h, with the search as a call.
template <class T, class K>
class DaviSortedArray {
public:
    int Search(const K& p_key, bool& p_found) const; // node_type_finding.cpp

    int IndexOf(const K& p_key) const
    {
        bool found;
        int index = Search(p_key, found);
        return found ? index : -1;
    }

    T* m_items; // 0x00
};

// The level: CDaviGameLevel of game_level_constructor.cpp, which calls this row m_types too.
struct CUnkTypedLevel {
    CUnkNamedItem* Find(const DaviString& p_name)
    {
        int index = m_types.IndexOf(p_name);
        if (index < 0) {
            return 0;
        }
        return m_types.m_items[index];
    }

    char m_unk0x00[0x18];
    DaviSortedArray<CUnkNamedItem*, DaviString> m_types; // 0x18
};

struct CUnkListedKind {
    const char* m_name;
    const CUnkListedKind* m_base;
};

// A node of the engine's tree, as in shape_collecting.cpp.
class CUnkListedNode {
public:
    virtual void V00();
    virtual const CUnkListedKind* GetType() const; // vtable+0x04

    bool IsKindOf(const void* p_type) const
    {
        for (const CUnkListedKind* type = GetType(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }

    char m_unk0x04[0xe4 - 0x04];
    CUnkListedNode** m_children; // 0xe4: of a group
    int m_unk0xe8;
    unsigned int m_count; // 0xec
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp

static inline CUnkListedNode* CastListed(const void* p_type, CUnkListedNode* p_node)
{
    return p_node ? (p_node->IsKindOf(p_type) ? p_node : 0) : 0;
}

class CUnk0x004820c0 {
public:
    int Unk0x004820c0(); // trivial_methods.cpp: the name
};

DaviString Unk0x0048e3d0(void* p_unk, const char* p_section, const char* p_key, const char* p_default);

extern const char g_unk0x00610d8c[]; // the empty text, of sound_and_pad_settings.cpp

static inline void AddMaker(CUnkMakerRow& p_row, CUnkTextObjectMaker* const& p_maker)
{
    if (p_row.m_count + 1 > p_row.m_capacity) {
        int capacity = p_row.m_count + (1 < p_row.m_count ? p_row.m_count : 1);
        if (capacity > 0x1fffffff) {
            capacity = 0x1fffffff;
        }
        reinterpret_cast<DaviArray<IniEntry*>&>(p_row).Reserve(capacity);
    }
    new (p_row.m_items + p_row.m_count) CUnkTextObjectMaker*(p_maker);
    p_row.m_count++;
}

static inline void AddText(CUnkTextRow& p_row, const DaviString& p_text)
{
    if (p_row.m_count + 1 > p_row.m_capacity) {
        reinterpret_cast<DaviArray<DaviString>&>(p_row).Reserve(
            reinterpret_cast<DaviArray<IniSection*>&>(p_row).NextCapacity(p_row.m_count + 1));
    }
    new (static_cast<DaviString*>(p_row.m_items) + p_row.m_count) DaviString(p_text);
    p_row.m_count++;
}

// Goes through a node and the groups below it. A node that names a type the level knows gets a maker; the nodes below
// it get that maker as the one above them. A type that is not known is kept as an error. Below a node with a maker it
// goes on only when m_allChildren is set or the settings of the node say so.
// Does not match yet: the text and the maker have each other's place on the stack.
// FUNCTION: KNIGHTRIDER 0x004b6670
void CDaviGameLevelStateCreateObjects::Unk0x004b6670(CUnkSceneGroup* p_node, CUnkTextObjectMaker* p_above)
{
    CUnkListedNode* node = reinterpret_cast<CUnkListedNode*>(p_node);
    CUnkTextObjectMaker* maker = 0;
    DaviString type = Unk0x0048e3d0(node, "General", "Type", g_unk0x00610d8c);
    if (strcmp(type.Text(), g_unk0x00610d8c) != 0) {
        CUnkNamedItem* found = reinterpret_cast<CUnkTypedLevel*>(m_level.Get())->Find(type);
        if (found) {
            maker = new CUnkTextObjectMaker(reinterpret_cast<CUnkMakerNode*>(node), found, p_above);
            AddMaker(m_makers, maker);
            if (!m_allChildren) {
                bool children = Unk0x0048e3d0(node, "General", "ProcessChildren", "0").ToBool();
                if (!children) {
                    return;
                }
            }
        }
        else {
            AddText(m_errors,
                DaviString::Format("Node '%s' references unknown gameobjecttype '%s'",
                    DaviString(reinterpret_cast<const char*>(reinterpret_cast<CUnk0x004820c0*>(node)->Unk0x004820c0()))
                        .Text(),
                    type.Text()));
        }
    }
    for (unsigned int i = 0; i < node->m_count; i++) {
        CUnkListedNode* group = CastListed(&g_unk0x0065cdb0, node->m_children[i]);
        if (group) {
            Unk0x004b6670(reinterpret_cast<CUnkSceneGroup*>(group), maker ? maker : p_above);
        }
    }
}

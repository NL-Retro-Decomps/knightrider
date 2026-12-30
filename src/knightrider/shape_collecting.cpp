// Collecting the shapes of a tree of the engine's nodes. All the names here are ours.

#include "davi_string.h"

#include <string.h>

struct IniEntry;
struct IniSection;

// The row of shapes grows with the functions the linker kept for the rows of an ini file's entries and sections.
// The classes are specialized as a whole, so that both stay calls.
template <class T>
class DaviArray;

template <>
class DaviArray<IniEntry*> {
public:
    void Reserve(int p_capacity);

    IniEntry** m_items; // 0x00
    int m_count;        // 0x04
    int m_capacity;     // 0x08
};

template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const;
};

inline void* operator new(unsigned int, void* p_where)
{
    return p_where;
}

struct CUnkShapeRow : public DaviArray<IniEntry*> {
    void Add(IniEntry* p_item)
    {
        if (m_count + 1 > m_capacity) {
            Reserve(reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        new (m_items + m_count) IniEntry*(p_item);
        m_count++;
    }
};

struct CUnkListedKind {
    const char* m_name;
    const CUnkListedKind* m_base;
};

// A node of the engine's tree, as far as the walk below shows it.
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

struct CUnkShapeType;
extern CUnkShapeType g_unk0x0065ca88; // the type of a shape, of shape_triangles.cpp
extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp

static inline CUnkListedNode* CastListed(const void* p_type, CUnkListedNode* p_node)
{
    return p_node ? (p_node->IsKindOf(p_type) ? p_node : 0) : 0;
}

DaviString Unk0x0048e3d0(void* p_unk, const char* p_section, const char* p_key, const char* p_default);

extern const char g_unk0x00610d8c[]; // the empty text, of sound_and_pad_settings.cpp

class CUnkLazyLists {
public:
    void Unk0x004c56b0(int p_unk);

    char m_unk0x00[0x14];
    CUnkShapeRow m_pending; // 0x14
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004c56b0
void CUnkLazyLists::Unk0x004c56b0(int p_unk)
{
    CUnkListedNode* node = reinterpret_cast<CUnkListedNode*>(p_unk);
    if (!node) {
        return;
    }
    CUnkListedNode* shape = CastListed(&g_unk0x0065ca88, node);
    if (shape) {
        m_pending.Add(reinterpret_cast<IniEntry*>(shape));
    }
    CUnkListedNode* group = CastListed(&g_unk0x0065cdb0, node);
    if (group) {
        DaviString type = Unk0x0048e3d0(group, "General", "Type", g_unk0x00610d8c);
        if (_strcmpi(type.Text(), "wheel")) {
            bool excluded = Unk0x0048e3d0(group, "Physics", "ExcludeGeometry", "0").ToBool();
            if (!excluded) {
                for (unsigned int i = 0; i < group->m_count; i++) {
                    Unk0x004c56b0(reinterpret_cast<int>(group->m_children[i]));
                }
            }
        }
    }
}

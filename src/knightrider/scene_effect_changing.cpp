// Changes something in a node of a scene and all below it. CDaviNiObjectIterator and CDaviNiEffectChanger are the
// game's names (from its RTTI), the others are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

struct CUnkWalked;

class CUnkWalker {
public:
    bool Unk0x0043abd0(const CUnkWalked* p_sought); // tiny_calls.cpp: is it of the kind
};

struct CUnkShapeData {
    char m_unk0x00[8];
    unsigned short m_count; // 0x08
};

class CUnkShapeNode {
public:
    virtual ~CUnkShapeNode();

    bool IsType(const void* p_type)
    {
        return reinterpret_cast<CUnkWalker*>(this)->Unk0x0043abd0(static_cast<const CUnkWalked*>(p_type));
    }
    void Unk0x005ace10(int p_unk);
    void Unk0x005acd30();
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0xe4 - 0x08];
    CUnkShapeNode** m_children; // 0xe4
    CUnkShapeData* m_data;      // 0xe8
    unsigned int m_childCount;  // 0xec
};

struct CUnkShapePointer {
    ~CUnkShapePointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkShapeNode* m_object;
};

// As in davi_array_adds.cpp.
class CUnkAddItemC {
public:
    virtual ~CUnkAddItemC();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

typedef CDaviRCPtr<CUnkAddItemC> CUnkFoundPart;

// The steps are LIKELY: with these the compiler calls the deleting destructor of a part as the original does.
inline void EndPart(CUnkFoundPart* p_part) { p_part->~CDaviRCPtr<CUnkAddItemC>(); }
inline void EndPartDeep(CUnkFoundPart* p_part) { EndPart(p_part); }

template <>
inline void DestroyItems(CUnkFoundPart* p_from, CUnkFoundPart* p_end)
{
    for (; p_from != p_end; p_from++) {
        EndPartDeep(p_from);
    }
}

struct CUnkFoundRow {
    CUnkFoundRow() : m_items(0), m_count(0), m_capacity(0) {}
    ~CUnkFoundRow() { DropAll(); }

    void DropAll() { Clear(); }
    void Clear()
    {
        DestroyItems(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CUnkFoundPart* m_items; // 0x00
    int m_count;            // 0x04
    int m_capacity;         // 0x08
};

class CUnkOwnCounted;

class CDaviNiObjectIterator {
public:
    CDaviNiObjectIterator() {}
    virtual void Unk0x00(CUnkOwnCounted* p_node, int p_unk) = 0;
    virtual ~CDaviNiObjectIterator() {}
    virtual void Unk0x00489910(void* p_node); // node_iterators.cpp

    CUnkFoundRow m_found; // 0x04
};

class CUnkRtti {
public:
    const char* m_name;     // 0x00
    const CUnkRtti* m_base; // 0x04
};

class CUnkPropertyLink {
public:
    int m_unk0x00[6];
    CUnkPropertyLink* m_next; // 0x18
};

class CUnk0x004820c0 {
public:
    int Unk0x004820c0();
};

class CUnkChainLink {
public:
    int Unk0x0048fda0() const;
};

// A node that was taken out of its parent: counted like a CDaviRC, but the release leaves the count alone before the
// delete.
class CUnkDetachedNode {
public:
    virtual ~CUnkDetachedNode();

    __forceinline void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkDetachedPointer {
public:
    ~CUnkDetachedPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkDetachedNode* m_object; // 0x00
};

struct CUnkTextureNode {
    void Unk0x00578d40();
};

class CUnkChangedNode;

class CUnkParentNode {
public:
    virtual void v00(), v04(), v08(), v0c(), v10(), v14(), v18(), v1c(), v20(), v24(), v28(), v2c(), v30(), v34();
    virtual void v38(), v3c(), v40(), v44(), v48(), v4c(), v50(), v54(), v58(), v5c(), v60(), v64(), v68(), v6c();
    virtual void v70(), v74(), v78(), v7c(), v80(), v84(), v88(), v8c(), v90(), v94(), v98(), v9c();
    virtual CUnkDetachedPointer Detach(CUnkChangedNode* p_child); // 0xa0
};

class CUnkChangedNode {
public:
    virtual ~CUnkChangedNode();
    virtual const CUnkRtti* GetKind() const; // 0x04

    bool IsKind(const void* p_kind) const
    {
        for (const CUnkRtti* kind = GetKind(); kind; kind = kind->m_base) {
            if (kind == p_kind) {
                return true;
            }
        }
        return false;
    }
    unsigned int EntryCount() const
    {
        unsigned int count = m_first != 0;
        if (m_more) {
            count += m_more->Unk0x0048fda0();
        }
        return count;
    }

    char m_unk0x04[0x18 - 0x04];
    CUnkParentNode* m_parent; // 0x18
    char m_unk0x1c[0xe0 - 0x1c];
    bool m_on; // 0xe0: what it switches
    char m_unk0xe1[0xf0 - 0xe1];
    CUnkPropertyLink* m_first; // 0xf0
    CUnkChainLink* m_more;     // 0xf4
    int m_level;               // 0xf8
};

static inline CUnkChangedNode* CastKind(const void* p_kind, CUnkChangedNode* p_node)
{
    return p_node ? (p_node->IsKind(p_kind) ? p_node : 0) : 0;
}

// VTABLE: KNIGHTRIDER 0x00610ee0
class CDaviNiEffectChanger : public CDaviNiObjectIterator {
public:
    CDaviNiEffectChanger(bool p_unk0x10, int p_kind) : m_unk0x10(p_unk0x10), m_changed(0), m_kind(p_kind) {}
    virtual void Unk0x00(CUnkOwnCounted* p_node, int p_unk);

    void Switch(CUnkChangedNode* p_node, bool p_on)
    {
        if (p_node->m_on != p_on) {
            p_node->m_on = p_on;
            m_changed++;
        }
    }

    bool m_unk0x10; // 0x10
    int m_changed;  // 0x14
    int m_kind;     // 0x18
};

// The type of the nodes that the kinds 3 to 5 are about.
// GLOBAL: KNIGHTRIDER 0x0065d038
int g_unk0x0065d038;

// The type of the nodes that the kinds 0 to 2 are about, of scene_collect.cpp.
extern CUnkRtti g_unk0x0065cea0;

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp
extern int g_unk0x0065d0b0; // the type of a shape made of strips
extern int g_unk0x0065a894; // shape_steps.cpp

void Unk0x00489a90(CUnkShapeNode* p_node, int p_unk); // shape_steps.cpp

// The first step of 0x00489a90, put in place here.
static __forceinline void DropPoints(CUnkShapeNode* p_node, bool p_unk)
{
    if (!p_node) {
        return;
    }
    if (p_node->IsType(&g_unk0x0065d0b0)) {
        unsigned short before = p_node->m_data->m_count;
        p_node->Unk0x005ace10(0);
        p_node->Unk0x005acd30();
        g_unk0x0065a894 += before - p_node->m_data->m_count;
    }
    if (p_node->IsType(&g_unk0x0065cdb0)) {
        for (unsigned int i = 0; i < p_node->m_childCount; i++) {
            CUnkShapeNode* child = p_node->m_children[i];
            if (child) {
                reinterpret_cast<void (*)(CUnkShapeNode*, bool)>(Unk0x00489a90)(child, p_unk);
            }
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x00489d50
int Unk0x00489d50(CUnkShapePointer p_node, int p_kind, bool p_unk)
{
    CDaviNiEffectChanger changer(p_unk, p_kind);
    g_unk0x0065a894 = 0;
    switch (p_kind) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        changer.CDaviNiObjectIterator::Unk0x00489910(p_node.m_object);
        break;
    case 6:
        DropPoints(p_node.m_object, p_unk);
        break;
    }
    return changer.m_changed;
}

// Does to one node what the kind says: switches it off (0 and 3) or on (1 and 4), or switches it off and takes it out
// of its parent (2). Kind 5 only looks.
// The second argument is really a bool*: 0x00489910 sets a byte, passes its address, and goes on to the children of the
// node only when the byte is still set (0x004899b2). It is an int here as in the base class of node_iterators.cpp.
// FUNCTION: KNIGHTRIDER 0x00489b50
void CDaviNiEffectChanger::Unk0x00(CUnkOwnCounted* p_node, int p_unk)
{
    if (m_kind == 5) {
        CUnkChangedNode* node = reinterpret_cast<CUnkChangedNode*>(p_node);
        if (node && node->IsKind(&g_unk0x0065d038)) {
            // The answer is not used.
            CastKind(&g_unk0x0065cea0, node);
            if (node->EntryCount() > 0) {
                CUnkPropertyLink* link = node->m_first;
                while (link && !reinterpret_cast<CUnk0x004820c0*>(link)->Unk0x004820c0()) {
                    link = link->m_next;
                }
                // The original never goes on to the next entry either: with a second entry this does not end.
                CUnkChainLink* more = node->m_more;
                while (more) {
                    while (link && !reinterpret_cast<CUnk0x004820c0*>(link)->Unk0x004820c0()) {
                        link = link->m_next;
                    }
                }
            }
        }
    }
    else {
        CUnkChangedNode* node = reinterpret_cast<CUnkChangedNode*>(p_node);
        if (node) {
            if (node->IsKind(&g_unk0x0065cea0)) {
                switch (m_kind) {
                case 0:
                    Switch(node, false);
                    break;
                case 1:
                    Switch(node, true);
                    break;
                case 2:
                    m_changed++;
                    node->m_on = false;
                    reinterpret_cast<CUnkTextureNode*>(node)->Unk0x00578d40();
                    if (node->m_parent) {
                        *reinterpret_cast<bool*>(p_unk) = false;
                        node->m_parent->Detach(node);
                        return;
                    }
                    break;
                }
            }
            if (node->IsKind(&g_unk0x0065d038) && node->m_level <= 3) {
                switch (m_kind) {
                case 3:
                    Switch(node, false);
                    break;
                case 4:
                    Switch(node, true);
                    break;
                }
            }
        }
    }
}

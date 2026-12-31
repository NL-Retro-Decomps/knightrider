// Two walks over a node of a scene and everything below it. All names are ours, except those of the templates.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

// The type records of the engine: each one points at the record of its base class.
class CUnkRtti {
public:
    const char* m_name;
    const CUnkRtti* m_base; // 0x04
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp

class CUnkNiObject {
public:
    virtual void Unk0x00();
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
};

inline CUnkNiObject* Cast(const void* p_rtti, CUnkNiObject* p_object)
{
    return p_object ? (p_object->IsKindOf(p_rtti) ? p_object : 0) : 0;
}

class CUnkWalkedNode : public CUnkNiObject {
public:
    char m_unk0x04[0xe4 - 0x04];
    CUnkWalkedNode** m_children; // 0xe4
    int m_unk0xe8;
    unsigned int m_size; // 0xec
};

class CUnkRowObject : public CDaviRC {};

// A node as the other counted kind of object: its release leaves the count at zero.
class CUnkFreedItem {
public:
    virtual ~CUnkFreedItem();

    void AddRef() { m_refs++; }
    __forceinline void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// As the row below; Reserve is the copy of leaf_methods_three.cpp.
template <>
class DaviArray<CDaviRCPtr<CUnkFreedItem> > {
public:
    void Reserve(int p_capacity);

    __forceinline void Append(const CDaviRCPtr<CUnkFreedItem>& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (m_count > 1 ? m_count : 1);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            Reserve(capacity);
        }
        new (m_items + m_count) CDaviRCPtr<CUnkFreedItem>(p_item);
        m_count++;
    }

    CDaviRCPtr<CUnkFreedItem>* m_items; // 0x00
    int m_count;                        // 0x04
    int m_capacity;                     // 0x08
};

class CUnk0x004820c0 {
public:
    int Unk0x004820c0(); // trivial_methods.cpp
};

int CompareText(const char* p_a, const char* p_b, int p_exact); // text_util.cpp

// The row with its way to add one, whose growth rule is put in place; Reserve stays a call
// (row_growth_and_walks.cpp). As in named_pairs_adding.cpp.
template <>
class DaviArray<CDaviRCPtr<CUnkRowObject> > {
public:
    void Reserve(int p_capacity);

    __forceinline void Append(const CDaviRCPtr<CUnkRowObject>& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (m_count > 1 ? m_count : 1);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            Reserve(capacity);
        }
        new (m_items + m_count) CDaviRCPtr<CUnkRowObject>(p_item);
        m_count++;
    }

    CDaviRCPtr<CUnkRowObject>* m_items; // 0x00
    int m_count;                        // 0x04
    int m_capacity;                     // 0x08
};

CUnkRowObject* Unk0x004aa2e0(CUnkWalkedNode* p_node);

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004aa2e0
CUnkRowObject* Unk0x004aa2e0(CUnkWalkedNode* p_node)
{
    return 0;
}
#pragma auto_inline(on)

// Collects what is made from each node.
// FUNCTION: KNIGHTRIDER 0x004aa570
void Unk0x004aa570(CUnkWalkedNode* p_node, DaviArray<CDaviRCPtr<CUnkRowObject> >* p_row)
{
    CUnkRowObject* made = Unk0x004aa2e0(p_node);
    if (made) {
        CDaviRCPtr<CUnkRowObject> object(made);
        p_row->Append(object);
    }
    for (unsigned int i = 0; i < p_node->m_size; i++) {
        CUnkWalkedNode* child = static_cast<CUnkWalkedNode*>(Cast(&g_unk0x0065cdb0, p_node->m_children[i]));
        if (child) {
            Unk0x004aa570(child, p_row);
        }
    }
}

// The nodes from the first one down to the one that is being visited.
class CUnkSlots {
public:
    void Unk0x004905f0(unsigned int p_room);                          // leaf_methods_three.cpp
    void Unk0x004906a0(unsigned int p_index, void* const& p_value); // small_lists.cpp

    void Push(void* const& p_value)
    {
        unsigned int index = m_size;
        if (index >= m_room) {
            Unk0x004905f0(index + m_step);
        }
        Unk0x004906a0(index, p_value);
    }
    void Pop()
    {
        if (m_size) {
            m_size--;
            void* old = m_items[m_size];
            m_items[m_size] = 0;
            if (old) {
                m_used--;
            }
        }
    }

    int m_unk0x00;
    void** m_items;      // 0x04
    unsigned int m_room; // 0x08
    unsigned int m_size; // 0x0c
    int m_used;          // 0x10
    int m_step;          // 0x14
};

struct CUnkWalkPath : public CUnkSlots {
    bool m_goOn; // 0x18: whether what is below the node is visited too
};

typedef void (*CUnkVisit)(CUnkWalkedNode* p_node, void* p_user, CUnkWalkPath* p_path);

// FUNCTION: KNIGHTRIDER 0x0048dcc0
void Unk0x0048dcc0(CUnkWalkedNode* p_node, CUnkVisit p_visit, void* p_user, CUnkWalkPath* p_path)
{
    if (p_path) {
        p_path->m_goOn = true;
    }
    p_visit(p_node, p_user, p_path);
    if (p_path) {
        if (!p_path->m_goOn) {
            return;
        }
        p_path->Push(reinterpret_cast<void* const&>(p_node));
    }
    if (p_node && p_node->IsKindOf(&g_unk0x0065cdb0)) {
        CUnkWalkedNode* group = p_node;
        for (unsigned int i = 0; i < group->m_size; i++) {
            CUnkWalkedNode* child = group->m_children[i];
            if (child) {
                Unk0x0048dcc0(child, p_visit, p_user, p_path);
            }
        }
    }
    if (p_path) {
        p_path->Pop();
    }
}

// Collects the nodes with the given name.
// FUNCTION: KNIGHTRIDER 0x0048e4a0
void Unk0x0048e4a0(
    CUnkWalkedNode* p_node,
    const char* p_name,
    DaviArray<CDaviRCPtr<CUnkFreedItem> >* p_row,
    int p_exact
)
{
    if (p_node) {
        if (CompareText(
                reinterpret_cast<const char*>(reinterpret_cast<CUnk0x004820c0*>(p_node)->Unk0x004820c0()),
                p_name,
                p_exact
            )
            == 0) {
            CDaviRCPtr<CUnkFreedItem> object(reinterpret_cast<CUnkFreedItem*>(p_node));
            p_row->Append(object);
        }
        CUnkWalkedNode* group = static_cast<CUnkWalkedNode*>(Cast(&g_unk0x0065cdb0, p_node));
        if (group) {
            for (unsigned int i = 0; i < group->m_size; i++) {
                if (group->m_children[i]) {
                    Unk0x0048e4a0(group->m_children[i], p_name, p_row, p_exact);
                }
            }
        }
    }
}

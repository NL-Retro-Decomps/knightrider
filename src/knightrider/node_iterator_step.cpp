// The walk of an iterator through a node and all below it. CDaviNiObjectIterator is the game's name (from its RTTI), the
// others are ours.

#include "davi_array.h"
#include "graphical_object_nodes.h"

class CDaviGameState;

// The linker kept one copy of equal copy constructors (0x004b4340); it is only declared here, so that it is called.
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

    CDaviGameState* m_object;
};

class CUnkFreedItem;

// The growth is a call to the copy the linker kept (leaf_methods_three.cpp).
template <>
class DaviArray<CDaviRCPtr<CUnkFreedItem> > {
public:
    void Reserve(int p_capacity);
};

// The nodes from the top to the one that the iterator is at.
struct CUnkNodePath {
    void Add(const CDaviRCPtr<CUnkGraphicalNode>& p_node)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            reinterpret_cast<DaviArray<CDaviRCPtr<CUnkFreedItem> >*>(this)->Reserve(capacity);
        }
        new (m_items + m_count)
            CDaviRCPtr<CDaviGameState>(reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_node));
        m_count++;
    }

    CDaviRCPtr<CUnkGraphicalNode>* End() { return m_items + m_count; }

    void RemoveLast() { Remove(m_count - 1, 1); }
    void Remove(int p_index, int p_count)
    {
        if (p_count) {
            CDaviRCPtr<CUnkGraphicalNode>* to = m_items + p_index;
            CDaviRCPtr<CUnkGraphicalNode>* end = m_items + m_count;
            for (CDaviRCPtr<CUnkGraphicalNode>* from = m_items + p_index + p_count; from != end; from++) {
                *to = *from;
                to++;
            }
            DestroyItems(End() - p_count, End());
            m_count -= p_count;
        }
    }

    CDaviRCPtr<CUnkGraphicalNode>* m_items; // 0x00
    int m_count;                            // 0x04
    int m_capacity;                         // 0x08
};

class CDaviNiObjectIterator {
public:
    virtual void Visit(CUnkGraphicalNode* p_node, bool* p_goOn) = 0;
    virtual ~CDaviNiObjectIterator();
    virtual void Unk0x00489910(void* p_node); // vtable+0x08

    CUnkNodePath m_path; // 0x04
};

inline CUnkGraphicalNode* CastNode(const void* p_kind, CUnkGraphicalNode* p_node)
{
    return p_node->IsKindOf(p_kind) ? p_node : 0;
}

// Visits a node, and all below it unless the visit says that it need not.
// FUNCTION: KNIGHTRIDER 0x00489910
void CDaviNiObjectIterator::Unk0x00489910(void* p_node)
{
    CUnkGraphicalNode* node = static_cast<CUnkGraphicalNode*>(p_node);
    if (node) {
        m_path.Add(node);
        bool goOn = true;
        Visit(node, &goOn);
        if (goOn && node->IsKindOf(&g_unk0x0065cdb0)) {
            for (unsigned int i = 0; i < node->m_size; i++) {
                CUnkGraphicalNode* child = node->m_children[i];
                if (child) {
                    Unk0x00489910(child);
                }
            }
        }
        m_path.RemoveLast();
    }
}

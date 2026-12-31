// Collecting the shapes below a node of a graphical game object. All names are ours.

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

struct CUnkShapeRow {
    void Add(const CDaviRCPtr<CUnkGraphicalNode>& p_shape)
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
            CDaviRCPtr<CDaviGameState>(reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_shape));
        m_count++;
    }

    CDaviRCPtr<CUnkGraphicalNode>* m_items; // 0x00
    int m_count;                            // 0x04
    int m_capacity;                         // 0x08
};

class CUnkRtti;
extern CUnkRtti g_unk0x0065cea0; // the type of a shape, of scene_collect.cpp

inline CUnkGraphicalNode* CastNode(const void* p_kind, CUnkGraphicalNode* p_node)
{
    return p_node->IsKindOf(p_kind) ? p_node : 0;
}

// Keeps every shape below a group. A group that holds nothing at all is taken out of the scene.
// FUNCTION: KNIGHTRIDER 0x00503cd0
void Unk0x00503cd0(CUnkShapeRow* p_shapes, CUnkGraphicalNode* p_group)
{
    bool noOthers = true;
    bool noShapes = true;
    for (unsigned int i = 0; i < p_group->m_size; i++) {
        CUnkGraphicalNode* child = p_group->m_children[i];
        if (child) {
            CUnkGraphicalNode* group = CastNode(&g_unk0x0065cdb0, child);
            if (group) {
                Unk0x00503cd0(p_shapes, group);
                noOthers = false;
            }
            else {
                CUnkGraphicalNode* shape = CastNode(&g_unk0x0065cea0, child);
                if (shape) {
                    p_shapes->Add(shape);
                    noShapes = false;
                    shape->Update(-1.0f, 1);
                }
                else {
                    noOthers = false;
                }
            }
        }
    }
    if (noOthers && noShapes && p_group->m_parent) {
        p_group->m_parent->Detach(p_group);
    }
}

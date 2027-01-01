// Changing the colours of a node and of everything below it by a row of numbers.
// CDaviNiVertexPaintIterator and CDaviNiObjectIterator are the game's names (from the RTTI), the others are ours.

#define NODE_POINTER_IS_PASSED_ON
#include "node_pointer.h"
#include "vertex_paint_iterator.h"

struct CUnkPlainRef;
void Unk0x004903e0(CUnkPlainRef* p_first, CUnkPlainRef* p_last); // animation_ref_forwards.cpp: releases a row

struct CUnkBlock12;
CUnkBlock12* Unk0x00490790(
    const CUnkBlock12* p_first, const CUnkBlock12* p_last, CUnkBlock12* p_to); // small_tables.cpp: copies a row

class CUnkTripleRow {
public:
    void Unk0x004b3e20(const CUnkTripleRow& p_other); // row_growth_and_walks.cpp: takes a copy of another row
};

inline CUnkFoundObjects::~CUnkFoundObjects()
{
    Unk0x004903e0(reinterpret_cast<CUnkPlainRef*>(m_items), reinterpret_cast<CUnkPlainRef*>(m_items + m_count));
    operator delete(m_items);
    m_capacity = 0;
    m_count = 0;
    m_items = 0;
}

inline CUnkPreviousScaleRow::~CUnkPreviousScaleRow()
{
    operator delete(m_items);
    m_capacity = 0;
    m_count = 0;
    m_items = 0;
}

inline CUnkScaleRow::~CUnkScaleRow()
{
    reinterpret_cast<DaviArray<IniEntry*>*>(this)->Clear(true);
}

struct CUnkPaintTriple {
    float m_r;
    float m_g;
    float m_b;
};

// As DaviArray::operator=. In the function with one row the copying is put in place, in the one with two it is called.
inline void CopyRow(DaviArray<IniUse*>& p_to, const DaviArray<IniUse*>& p_from)
{
    if (&p_from != &p_to) {
        reinterpret_cast<DaviArray<IniEntry*>&>(p_to).Clear(true);
        int count = p_from.m_count;
        if (count) {
            p_to.m_items = (IniUse**) operator new(count * sizeof(CUnkPaintTriple));
            p_to.m_capacity = count;
            const CUnkPaintTriple* items = reinterpret_cast<const CUnkPaintTriple*>(p_from.m_items);
            Unk0x00490790(reinterpret_cast<const CUnkBlock12*>(items),
                reinterpret_cast<const CUnkBlock12*>(items + p_from.m_count),
                reinterpret_cast<CUnkBlock12*>(p_to.m_items));
            p_to.m_count = p_from.m_count;
        }
    }
}

inline void CopyRowByCall(DaviArray<IniUse*>& p_to, const DaviArray<IniUse*>& p_from)
{
    if (&p_from != &p_to) {
        reinterpret_cast<DaviArray<IniEntry*>&>(p_to).Clear(true);
        reinterpret_cast<CUnkTripleRow&>(p_to).Unk0x004b3e20(reinterpret_cast<const CUnkTripleRow&>(p_from));
    }
}

class CUnkCountedNode {
public:
    virtual ~CUnkCountedNode();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

inline CDaviRCPtr<NiNode>::~CDaviRCPtr()
{
    CUnkCountedNode* object = reinterpret_cast<CUnkCountedNode*>(m_object);
    if (object) {
        object->Release();
    }
}

// Multiplies the colours of a node and of everything below it, and gives how many objects were changed.
// FUNCTION: KNIGHTRIDER 0x0048da30
int Unk0x0048da30(CDaviRCPtr<NiNode> p_node, const CUnkScaleRow& p_scales, int p_kind, bool p_unk)
{
    CDaviNiVertexPaintIterator iterator(p_unk, CDaviNiVertexPaintIterator::Mode_Scaled, p_kind);
    CopyRow(iterator.m_scales, p_scales);
    iterator.Unk0x00489910(p_node.m_object);
    return iterator.m_changes;
}

// The same, but the scales of the time before are divided out of the vertices first. The only caller, 0x0048d0e0, gives
// the row that it keeps, and copies the new scales into that afterwards. The division (0x0048d780) takes the first of
// red, green and blue that is above zero and has a scale above zero, and gives all three the quotient, so that a vertex
// becomes grey.
// FUNCTION: KNIGHTRIDER 0x0048db60
int Unk0x0048db60(CDaviRCPtr<NiNode> p_node, const CUnkScaleRow& p_scales, const CUnkPreviousScaleRow& p_previousScales,
    int p_kind, bool p_unk)
{
    CDaviNiVertexPaintIterator iterator(p_unk, CDaviNiVertexPaintIterator::Mode_Scaled, p_kind);
    CopyRowByCall(iterator.m_scales, p_scales);
    CopyRowByCall(iterator.m_previousScales, p_previousScales);
    iterator.m_hasPreviousScales = true;
    iterator.Unk0x00489910(p_node.m_object);
    return iterator.m_changes;
}

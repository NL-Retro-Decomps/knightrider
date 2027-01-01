// The deleting destructor of the iterator that changes the colours of a scene. CDaviNiVertexPaintIterator is the game's
// name (from its RTTI); the others are ours.

#include "davi_rc_ptr.h"
#include "vertex_paint_iterator.h"

#pragma auto_inline(off)

class CUnkFreedItem {
public:
    virtual ~CUnkFreedItem();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// Here the compiler puts everything in place.
inline CUnkFoundObjects::~CUnkFoundObjects()
{
    reinterpret_cast<DaviArray<CDaviRCPtr<CUnkFreedItem> >*>(this)->Clear(true);
}

inline CUnkPreviousScaleRow::~CUnkPreviousScaleRow()
{
    reinterpret_cast<DaviArray<int>*>(this)->Clear(true);
}

inline CUnkScaleRow::~CUnkScaleRow()
{
    reinterpret_cast<DaviArray<int>*>(this)->Clear(true);
}

// VTABLE: KNIGHTRIDER 0x00610f44
// class CDaviNiVertexPaintIterator

// SYNTHETIC: KNIGHTRIDER 0x0048d230
// CDaviNiVertexPaintIterator::`scalar deleting destructor'

// Only here so that the compiler writes the table and the deleting destructor.
CDaviNiVertexPaintIterator::CDaviNiVertexPaintIterator() : CDaviNiObjectIterator(false)
{
}

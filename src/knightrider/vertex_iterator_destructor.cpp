// The deleting destructor of an iterator that paints vertices. CDaviNiObjectIterator is the game's name (from its
// RTTI); the others are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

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

// The base, as leaf_methods_three.cpp has it.
class CDaviNiObjectIterator {
public:
    virtual void Unk0x00() {}
    virtual ~CDaviNiObjectIterator() {}

    DaviArray<CDaviRCPtr<CUnkFreedItem> > m_found; // 0x04
};

// VTABLE: KNIGHTRIDER 0x00610f44
class CUnkPaintIterator : public CDaviNiObjectIterator {
public:
    CUnkPaintIterator();
    virtual ~CUnkPaintIterator() {}

    int m_unk0x10[2];
    DaviArray<int> m_first;  // 0x18
    DaviArray<int> m_second; // 0x24
};

// SYNTHETIC: KNIGHTRIDER 0x0048d230
// CUnkPaintIterator::`scalar deleting destructor'

// Only here so that the compiler writes the table and the deleting destructor.
CUnkPaintIterator::CUnkPaintIterator()
{
}

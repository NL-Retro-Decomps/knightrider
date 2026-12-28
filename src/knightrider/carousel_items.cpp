// A carousel item adds a reference to its value to the animation of the carousel it sits in.
// CDaviMenuPropertyCarouselItem, CDaviMenuControl and CDaviMenuControlCarouselSimple are the game's names
// (from its RTTI); the other names, the members and the functions are ours.

#include "davi_array.h"
#include "davi_rc.h"

class CDaviMenuControl {
public:
    virtual ~CDaviMenuControl();
};

class CUnkItemRef;

// A row whose growing is put in place where it is used.
class CUnkItemRefRow {
public:
    __forceinline void Add(CUnkItemRef* p_ref)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CUnkItemRef** items = (CUnkItemRef**) operator new(capacity * sizeof(CUnkItemRef*));
            CopyItems(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CUnkItemRef*(p_ref);
        m_count++;
    }

    CUnkItemRef** m_items; // 0x00
    int m_count;           // 0x04
    int m_capacity;        // 0x08
};

class CUnkCarouselAnimation {
public:
    char m_unk0x00[0x1c];
    CUnkItemRefRow m_refs; // 0x1c
};

class CDaviMenuControlCarouselSimple : public CDaviMenuControl {
public:
    char m_unk0x04[0x3cc - 0x04];
    CUnkCarouselAnimation* m_animation; // 0x3cc
    char m_unk0x3d0[0x43c - 0x3d0];
    int m_unk0x43c; // 0x43c
};

class CDaviMenuPropertyCarouselItem;

// As CDaviMenuAnimationRef in davi_menu_animation.cpp.
class CUnkAnimationRefBase : public CDaviRC {
public:
    CUnkAnimationRefBase(bool p_unk0x0c, bool p_unk0x0d, bool p_unk0x0e);

    CUnkCarouselAnimation* m_animation; // 0x08
    bool m_unk0x0c;                     // 0x0c
    bool m_unk0x0d;                     // 0x0d
    bool m_unk0x0e;                     // 0x0e
};

class CDaviMenuPropertyCarouselItem {
public:
    void Unk0x00493970(int p_value);
    void Unk0x00493a90(int p_value);

    char m_unk0x00[0x08];
    CDaviMenuControlCarouselSimple* Carousel() const
    {
        return dynamic_cast<CDaviMenuControlCarouselSimple*>(m_control);
    }

    CDaviMenuControl* m_control; // 0x08
};

class CUnkItemRef : public CUnkAnimationRefBase {
public:
    CUnkItemRef(CDaviMenuPropertyCarouselItem* p_item, int p_unk0x14, int p_unk0x18, int p_unk0x1c, bool p_unk0x0c,
        bool p_unk0x0d, bool p_unk0x0e)
        : CUnkAnimationRefBase(p_unk0x0c, p_unk0x0d, p_unk0x0e), m_item(p_item), m_unk0x14(p_unk0x14),
          m_unk0x18(p_unk0x18), m_unk0x1c(p_unk0x1c), m_unk0x20(0), m_carousel(0)
    {
        m_carousel = p_item->Carousel();
    }

    CDaviMenuPropertyCarouselItem* m_item;      // 0x10
    int m_unk0x14;                              // 0x14
    int m_unk0x18;                              // 0x18
    int m_unk0x1c;                              // 0x1c
    int m_unk0x20;                              // 0x20
    CDaviMenuControlCarouselSimple* m_carousel; // 0x24
};

// GLOBAL: KNIGHTRIDER 0x00638fe8
// ??_R0?AVCDaviMenuControlCarouselSimple@@@8

// VTABLE: KNIGHTRIDER 0x006114c8
// class CUnkItemRef

#pragma auto_inline(off)
// Stand-in: the constructor at 0x00491130.
// STUB: KNIGHTRIDER 0x00491130
CUnkAnimationRefBase::CUnkAnimationRefBase(bool p_unk0x0c, bool p_unk0x0d, bool p_unk0x0e)
{
}
#pragma auto_inline(on)

// Does not match yet: a few registers and the place of one push differ.
// FUNCTION: KNIGHTRIDER 0x00493970
void CDaviMenuPropertyCarouselItem::Unk0x00493970(int p_value)
{
    CDaviMenuControlCarouselSimple* carousel = dynamic_cast<CDaviMenuControlCarouselSimple*>(m_control);
    if (carousel) {
        CUnkItemRef* ref = new CUnkItemRef(this, p_value, p_value, p_value, true, true, false);
        CUnkCarouselAnimation* animation = carousel->m_animation;
        if (ref) {
            ref->m_animation = animation;
            animation->m_refs.Add(ref);
        }
    }
}

// Does not match yet: a few registers and the place of one push differ.
// FUNCTION: KNIGHTRIDER 0x00493a90
void CDaviMenuPropertyCarouselItem::Unk0x00493a90(int p_value)
{
    CDaviMenuControlCarouselSimple* carousel = dynamic_cast<CDaviMenuControlCarouselSimple*>(m_control);
    if (carousel) {
        CUnkItemRef* ref =
            new CUnkItemRef(this, p_value, carousel->m_unk0x43c, p_value, false, false, true);
        CUnkCarouselAnimation* animation = carousel->m_animation;
        if (ref) {
            ref->m_animation = animation;
            animation->m_refs.Add(ref);
        }
    }
}

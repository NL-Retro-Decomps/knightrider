// The reference that a carousel keeps, made out of line. CDaviMenuControlCarouselSimple is the game's name (from its
// RTTI); the other names are ours.

#include "davi_rc.h"

class CDaviMenuControl {
public:
    virtual ~CDaviMenuControl();
};

class CDaviMenuControlCarouselSimple : public CDaviMenuControl {};

class CDaviMenuAnimationRef : public CDaviRC {
public:
    CDaviMenuAnimationRef(bool p_unk0x0c, bool p_unk0x0d, bool p_unk0x0e)
        : m_animation(0), m_unk0x0c(p_unk0x0c), m_unk0x0d(p_unk0x0d), m_unk0x0e(p_unk0x0e)
    {
    }

    void* m_animation; // 0x08
    bool m_unk0x0c;    // 0x0c
    bool m_unk0x0d;    // 0x0d
    bool m_unk0x0e;    // 0x0e
};

class CDaviMenuPropertyCarouselItem {
public:
    CDaviMenuControlCarouselSimple* Carousel() const
    {
        return dynamic_cast<CDaviMenuControlCarouselSimple*>(m_control);
    }

    char m_unk0x00[0x08];
    CDaviMenuControl* m_control; // 0x08
};

class CUnkItemRef : public CDaviMenuAnimationRef {
public:
    CUnkItemRef(CDaviMenuPropertyCarouselItem* p_item, int p_from, int p_to, bool p_unk0x0c, bool p_unk0x0d,
        bool p_unk0x0e);

    CDaviMenuPropertyCarouselItem* m_item;      // 0x10
    int m_value;                                // 0x14
    int m_from;                                 // 0x18
    int m_to;                                   // 0x1c
    int m_unk0x20;                              // 0x20
    CDaviMenuControlCarouselSimple* m_carousel; // 0x24
};

// Does not match yet: registers and the order of a few instructions differ.
// FUNCTION: KNIGHTRIDER 0x00493bc0
CUnkItemRef::CUnkItemRef(CDaviMenuPropertyCarouselItem* p_item, int p_from, int p_to, bool p_unk0x0c, bool p_unk0x0d,
    bool p_unk0x0e)
    : CDaviMenuAnimationRef(p_unk0x0c, p_unk0x0d, p_unk0x0e), m_item(p_item), m_value(p_to), m_from(p_from),
      m_to(p_to), m_unk0x20(0), m_carousel(0)
{
    m_carousel = p_item->Carousel();
}

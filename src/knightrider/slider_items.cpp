// The same as carousel_items.cpp, for a slider. CDaviMenuControl, CDaviMenuControlSlider and
// CDaviMenuAnimationSliderRef are the game's names (from its RTTI); the other names are ours.

#include "davi_array.h"
#include "davi_rc.h"

class CDaviMenuControl {
public:
    virtual ~CDaviMenuControl();
};

class CDaviMenuAnimationSliderRef;

// A row whose growing is put in place where it is used.
class CUnkSliderRefRow {
public:
    __forceinline void Add(CDaviMenuAnimationSliderRef* p_ref)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CDaviMenuAnimationSliderRef** items = (CDaviMenuAnimationSliderRef**) operator new(capacity * sizeof(CDaviMenuAnimationSliderRef*));
            CopyItems(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CDaviMenuAnimationSliderRef*(p_ref);
        m_count++;
    }

    CDaviMenuAnimationSliderRef** m_items; // 0x00
    int m_count;           // 0x04
    int m_capacity;        // 0x08
};

class CUnkSliderAnimation {
public:
    char m_unk0x00[0x1c];
    CUnkSliderRefRow m_refs; // 0x1c
};

class CDaviMenuControlSlider : public CDaviMenuControl {
public:
    char m_unk0x04[0x3cc - 0x04];
    CUnkSliderAnimation* m_animation; // 0x3cc
    char m_unk0x3d0[0x43c - 0x3d0];
    int m_unk0x43c; // 0x43c
};

class CUnkSliderItem;

// As CDaviMenuAnimationRef in davi_menu_animation.cpp.
class CDaviMenuAnimationRef : public CDaviRC {
public:
    CDaviMenuAnimationRef(bool p_unk0x0c, bool p_unk0x0d, bool p_unk0x0e);

    CUnkSliderAnimation* m_animation; // 0x08
    bool m_unk0x0c;                     // 0x0c
    bool m_unk0x0d;                     // 0x0d
    bool m_unk0x0e;                     // 0x0e
};

class CUnkSliderItem {
public:
    void Unk0x0049cb40(int p_value);
    void Unk0x0049cc60(int p_value);

    char m_unk0x00[0x08];
    CDaviMenuControlSlider* Slider() const
    {
        return dynamic_cast<CDaviMenuControlSlider*>(m_control);
    }

    CDaviMenuControl* m_control; // 0x08
};

class CDaviMenuAnimationSliderRef : public CDaviMenuAnimationRef {
public:
    CDaviMenuAnimationSliderRef(CUnkSliderItem* p_item, int p_unk0x14, int p_unk0x18, int p_unk0x1c, bool p_unk0x0c,
        bool p_unk0x0d, bool p_unk0x0e)
        : CDaviMenuAnimationRef(p_unk0x0c, p_unk0x0d, p_unk0x0e), m_item(p_item), m_unk0x14(p_unk0x14),
          m_unk0x18(p_unk0x18), m_unk0x1c(p_unk0x1c), m_unk0x20(0), m_slider(0)
    {
        m_slider = p_item->Slider();
    }

    CUnkSliderItem* m_item;      // 0x10
    int m_unk0x14;                              // 0x14
    int m_unk0x18;                              // 0x18
    int m_unk0x1c;                              // 0x1c
    int m_unk0x20;                              // 0x20
    CDaviMenuControlSlider* m_slider; // 0x24
};

// VTABLE: KNIGHTRIDER 0x00612090
// class CDaviMenuAnimationSliderRef

// Does not match yet: a few registers and the place of one push differ.
// FUNCTION: KNIGHTRIDER 0x0049cb40
void CUnkSliderItem::Unk0x0049cb40(int p_value)
{
    CDaviMenuControlSlider* slider = dynamic_cast<CDaviMenuControlSlider*>(m_control);
    if (slider) {
        CDaviMenuAnimationSliderRef* ref = new CDaviMenuAnimationSliderRef(this, p_value, p_value, p_value, true, true, false);
        CUnkSliderAnimation* animation = slider->m_animation;
        if (ref) {
            ref->m_animation = animation;
            animation->m_refs.Add(ref);
        }
    }
}

// Does not match yet: a few registers and the place of one push differ.
// FUNCTION: KNIGHTRIDER 0x0049cc60
void CUnkSliderItem::Unk0x0049cc60(int p_value)
{
    CDaviMenuControlSlider* slider = dynamic_cast<CDaviMenuControlSlider*>(m_control);
    if (slider) {
        CDaviMenuAnimationSliderRef* ref =
            new CDaviMenuAnimationSliderRef(this, p_value, slider->m_unk0x43c, p_value, false, false, true);
        CUnkSliderAnimation* animation = slider->m_animation;
        if (ref) {
            ref->m_animation = animation;
            animation->m_refs.Add(ref);
        }
    }
}

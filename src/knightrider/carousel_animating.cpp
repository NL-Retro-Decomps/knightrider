// A carousel makes the animation that turns it from one item to another. CDaviMenuAnimationCarouselRef and
// CDaviMenuAnimation are the game's names; the other names are ours.

#define DAVI_RC_CALLS_DELETE_THIS

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CDaviMenuObject : public CDaviRC {
public:
    virtual void* Unk0x00490a70();
};

class CDaviMenuAnimation : public CDaviMenuObject {
public:
    CDaviMenuAnimation(const DaviString& p_name, int p_first, int p_last, float p_duration); // sibling_shapes.cpp
    virtual ~CDaviMenuAnimation();

    // The release of the old animation when a new one is kept is put in place.
    void Drop()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    char m_unk0x08[0x2c - 8];
};

// A time that is read through a function: the original copies it through the floating-point unit.
struct CUnkSeconds {
    operator float() const { return m_value; }

    float m_value;
};

struct CUnkCarouselShape {
    char m_unk0x00[0x474];
    int m_spacing; // 0x474
    char m_unk0x478[0x4ac - 0x478];
    int m_count; // 0x4ac
    char m_unk0x4b0[0x4de - 0x4b0];
    bool m_wraps; // 0x4de
    char m_unk0x4df[0x544 - 0x4df];
    CUnkSeconds m_duration; // 0x544

    float Duration() const { return m_duration; }
    int Spacing() const { return m_spacing; }
};

// The same release, for the place where the carousel keeps its animation.
struct CUnkAnimationHold {
    void Set(CDaviMenuAnimation* p_animation)
    {
        if (p_animation) {
            p_animation->AddRef();
        }
        if (m_object) {
            m_object->Drop();
        }
        m_object = p_animation;
    }

    CDaviMenuAnimation* m_object;
};

class CDaviMenuAnimationCarouselRef {
public:
    CDaviMenuAnimation* Unk0x00493c90();

    char m_unk0x00[0x18];
    int m_from;                                 // 0x18
    int m_to;                                   // 0x1c
    CDaviRCPtr<CDaviMenuAnimation> m_animation; // 0x20
    CUnkCarouselShape* m_carousel;              // 0x24
};

// FUNCTION: KNIGHTRIDER 0x00493c90
CDaviMenuAnimation* CDaviMenuAnimationCarouselRef::Unk0x00493c90()
{
    m_animation = 0;
    if (m_carousel) {
        if (m_carousel->m_wraps) {
            if (m_from == 0 && m_to == m_carousel->m_count - 1) {
                m_from = m_carousel->m_count;
            }
            if (m_from == m_carousel->m_count - 1 && m_to == 0) {
                m_to = m_carousel->m_count;
            }
        }
        int first = m_from * m_carousel->Spacing();
        int last = m_to * m_carousel->Spacing();
        float duration = m_carousel->Duration();
        reinterpret_cast<CUnkAnimationHold&>(m_animation).Set(new CDaviMenuAnimation("", first, last, duration));
    }
    return m_animation.Get();
}

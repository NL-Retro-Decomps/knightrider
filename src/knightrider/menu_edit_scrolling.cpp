// The animation that turns an edit control from one character to another. That the characters are on a wheel is LIKELY
// (see menu_edit_field.h). The names beginning with CDaviMenu are the game's (from its RTTI); members, functions and
// the other names are ours.

#define DAVI_RC_CALLS_DELETE_THIS
#include "menu_edit_field.h"

class CDaviMenuAnimation : public CDaviMenuObject {
public:
    CDaviMenuAnimation(const DaviString& p_name, int p_first, int p_last, float p_duration); // sibling_shapes.cpp
    virtual ~CDaviMenuAnimation();

    char m_unk0x08[0x2c - 0x08];
};

class CDaviMenuPropertyEditItem;

// Its table is 0x006118b0. counted_deleting_destructors.cpp has the constructor.
class CDaviMenuAnimationEditRef : public CDaviMenuAnimationRef {
public:
    virtual CDaviMenuAnimation* Make(); // vtable+0x10

    CDaviMenuPropertyEditItem* m_property; // 0x10
    char m_value;                          // 0x14
    char m_unk0x15[0x18 - 0x15];
    char m_from;                           // 0x18
    char m_to;                             // 0x19
    CDaviRCPtr<CDaviMenuAnimation> m_made; // 0x1c: the animation that Make made
    CDaviMenuControlEdit* m_edit;          // 0x20
};

// Makes the animation: a character has the frame of its place in the row. On a wheel that goes round, the step between
// the last character and the first one goes through the frame after the last.
// FUNCTION: KNIGHTRIDER 0x004966f0
CDaviMenuAnimation* CDaviMenuAnimationEditRef::Make()
{
    m_made = 0;
    if (m_edit) {
        int from = m_edit->IndexOfHere(m_from);
        int to = m_edit->IndexOfHere(m_to);
        if (m_edit->m_looping) {
            if (from == 0 && to == m_edit->CountHere() - 1) {
                from = m_edit->Count();
            }
            if (from == m_edit->Count() - 1 && to == 0) {
                to = m_edit->Count();
            }
        }
        float time = m_edit->ScrollTime();
        m_made = new CDaviMenuAnimation("", from, to, time);
    }
    return m_made.Get();
}

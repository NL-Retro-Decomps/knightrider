// The commands for a carousel in a menu, and the turning of it. The names beginning with CDaviMenu are the game's (from
// its RTTI); members, functions and the other names are ours.

#include "int_property.h"
#include "menu_edit_controls.h"

// For the properties, the comments give the names that the constructor in widget_control_constructors.cpp gives them.
class CDaviMenuControlCarousel : public CDaviMenuControlInteractive {
public:
    virtual bool OnCommand(CUnkMenuCommand* p_command, int p_arg);

    void Unk0x004935c0(int p_place);

    // How far a place is from the current one, without going past the end.
    int Distance(int p_place) const
    {
        return m_current.m_shown > p_place ? m_current.m_shown - p_place : p_place - m_current.m_shown;
    }

    // Whether the way past the end is the shorter one.
    bool IsShorterAround(int p_place) const
    {
        int distance = Distance(p_place);
        return m_count.m_shown - distance < distance;
    }

    // Goes to a place through all the places between, LIKELY so that each step is animated (see 0x004935c0 below). This
    // is the work of that function, with calls for the setting.
    __forceinline void GoTo(int p_place)
    {
        int i;
        if (m_looping.Value() && IsShorterAround(p_place)) {
            if (p_place < m_current.m_shown) {
                for (i = m_current.m_shown + 1; i < m_count.m_shown; i++) {
                    m_current.Unk0x004a6ff0(i);
                }
                for (i = 0; i <= p_place; i++) {
                    m_current.Unk0x004a6ff0(i);
                }
            }
            if (p_place > m_current.m_shown) {
                for (i = m_current.m_shown - 1; i >= 0; i--) {
                    m_current.Unk0x004a6ff0(i);
                }
                for (i = m_count.m_shown - 1; i >= p_place; i--) {
                    m_current.Unk0x004a6ff0(i);
                }
            }
        }
        else {
            if (p_place > m_current.m_shown) {
                for (i = m_current.m_shown + 1; i <= p_place; i++) {
                    m_current.Unk0x004a6ff0(i);
                }
            }
            if (p_place < m_current.m_shown) {
                for (i = m_current.m_shown - 1; i >= p_place; i--) {
                    m_current.Unk0x004a6ff0(i);
                }
            }
        }
    }

    char m_unk0x24c[0x3cc - 0x24c];
    CUnkIntProperty m_current;        // 0x3cc: "CurrentItem"
    CUnkIntProperty m_count;          // 0x404: "ItemCount"
    CUnkByteProperty<bool> m_looping; // 0x43c: "Looping"
};

// Goes to the next or the previous place. Without looping, the last and the first place are the ends.
// FUNCTION: KNIGHTRIDER 0x00493380
bool CDaviMenuControlCarousel::OnCommand(CUnkMenuCommand* p_command, int p_arg)
{
    int place = m_current.m_shown;
    switch (p_command->m_info->m_id) {
    case 1002:
        place++;
        if (place >= m_count.m_shown) {
            if (m_looping.Value()) {
                place = 0;
            }
            else {
                place = m_count.m_shown - 1;
            }
        }
        Unk0x004935c0(place);
        return true;
    case 1001:
        place--;
        if (place < 0) {
            if (m_looping.Value()) {
                place = m_count.m_shown - 1;
            }
            else {
                place = 0;
            }
        }
        GoTo(place);
        return true;
    default:
        // The work of 0x0049a050 (OnCommandHere) and, for the other commands, of 0x00492220, put in place. Its cases
        // 1001 and 1002 never run here, because the switch above takes them; the original has that dead code too.
        switch (p_command->m_info->m_id) {
        case 1003:
            Window()->Unk0x004a6210();
            return true;
        case 1004:
            Window()->Unk0x004a63b0();
            return true;
        case 1001:
            Window()->Unk0x004a6550();
            return true;
        case 1002:
            Window()->Unk0x004a66f0();
            return true;
        default:
            if (Window() && (void*) Window() != this) {
                return Window()->OnCommand(p_command, p_arg);
            }
            return false;
        }
    }
}

// Goes to a place through all the places between. When the carousel loops and the way past the end is the shorter one,
// it goes that way. Set and SetHere do the same: the original has the body of 0x0043bd60 in place in some of the loops
// and a call of it in the others. LIKELY it goes step by step so that each step is animated: "CurrentItem" is a
// CDaviMenuPropertyInt (table 0x006110f4), and its function at +0x1c, 0x004a6ea0, adds a reference to the animations.
// int_property.h calls that function Refused and the flag that leads to it m_locked; menu_edit_controls.h calls the
// same two Animate and m_animated, which fits better here.
// FUNCTION: KNIGHTRIDER 0x004935c0
void CDaviMenuControlCarousel::Unk0x004935c0(int p_place)
{
    int i;
    if (m_looping.Value() && IsShorterAround(p_place)) {
        if (p_place < m_current.m_shown) {
            for (i = m_current.m_shown + 1; i < m_count.m_shown; i++) {
                m_current.SetHere(i);
            }
            for (i = 0; i <= p_place; i++) {
                m_current.Set(i);
            }
        }
        if (p_place > m_current.m_shown) {
            for (i = m_current.m_shown - 1; i >= 0; i--) {
                m_current.Set(i);
            }
            for (i = m_count.m_shown - 1; i >= p_place; i--) {
                m_current.Set(i);
            }
        }
    }
    else {
        if (p_place > m_current.m_shown) {
            for (i = m_current.m_shown + 1; i <= p_place; i++) {
                m_current.SetHere(i);
            }
        }
        if (p_place < m_current.m_shown) {
            for (i = m_current.m_shown - 1; i >= p_place; i--) {
                m_current.SetHere(i);
            }
        }
    }
}

// Choosing another target with the buttons of KITT. CONFIRMED: 0x0042fdb0 is a method of CKittVehicle: 0x0042d7f0, slot 1 of
// its vtable (0x0060f680), calls it with its own this pointer. That name is the game's (from its RTTI), the others are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CUnkWheelGroups {
public:
    bool Unk0x004c5ff0(); // wheel_group_queries.cpp: whether the action is on
};

// Release() of CDaviRC once more, as a member of a template. Found by trying variants: only with this one and the inline
// depth below, the first action is let go of with a call of CDaviRC::DeleteThis and the second completely in place. The
// <int> has no meaning: the class only has to be a template.
template <class T>
class CUnkCounted : public CDaviRC {
public:
    void Release()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }
};

// The real base is CDaviRC, as in the other files; CUnkCounted adds no members.
class CUnkNumberedB : public CUnkCounted<int> {};

class CUnkRoundRobinOwnerB {
public:
    CDaviRCPtr<CUnkNumberedB> Unk0x004c6f40(int p_number); // round_robin_rows.cpp: the action of this number
};

struct CUnkButtonOwner {
    char m_unk0x00[0x7c];
    CUnkRoundRobinOwnerB m_buttons; // 0x7c
};

struct CUnkButtonSource {
    char m_unk0x00[0x08];
    CUnkButtonOwner* m_owner; // 0x08
};

struct CUnkMessages {
    void Say(const DaviString& p_text) { m_lines.Add(p_text); }

    char m_unk0x00[0x08];
    DaviArray<DaviString> m_lines; // 0x08
};

class CUnkStringList {
public:
    void Unk0x0043b160(const DaviString& p_item); // string_list_appends.cpp: the same as Add of the row
};

class CLeaf0x00436cf0 {
public:
    void Unk0x00436cf0(); // leaf_getters_100.cpp
};

class CLeaf0x00436d10 {
public:
    void Unk0x00436d10(); // leaf_getters_100.cpp
};

// As in mission_compiler.cpp.
struct CUnkScriptTarget {
    char m_unk0x00[0x0c];
    void* m_marker; // 0x0c
    char m_unk0x10[0x25 - 0x10];
    bool m_active; // 0x25
};

// The CUnkScriptTargets of mission_compiler.cpp, with the same offsets; its items, count and capacity are a DaviArray here.
class CUnkScriptTargets {
public:
    __forceinline void HideMarker()
    {
        if (m_current >= 0 && m_current < m_items.Count() && m_items[m_current]->m_marker) {
            reinterpret_cast<CLeaf0x00436d10*>(m_items[m_current]->m_marker)->Unk0x00436d10();
        }
    }

    // Goes on to the next active target, if there is one.
    __forceinline void Advance()
    {
        if (m_items.Count()) {
            HideMarker();
            for (unsigned int tried = 0; tried < m_items.Count(); tried++) {
                m_current++;
                if (m_current < 0 || m_current >= m_items.Count()) {
                    m_current = 0;
                }
                if (m_items[m_current]->m_active) {
                    if (m_items[m_current]->m_marker) {
                        reinterpret_cast<CLeaf0x00436cf0*>(m_items[m_current]->m_marker)->Unk0x00436cf0();
                    }
                    return;
                }
            }
            m_current = -1;
        }
    }

    // Goes back to the active target before this one, if there is one.
    __forceinline void Retreat()
    {
        if (m_items.Count()) {
            HideMarker();
            for (unsigned int tried = 0; tried < m_items.Count(); tried++) {
                m_current--;
                if (m_current < 0 || m_current >= m_items.Count()) {
                    m_current = m_items.Count() - 1;
                }
                if (m_items[m_current]->m_active) {
                    if (m_items[m_current]->m_marker) {
                        reinterpret_cast<CLeaf0x00436cf0*>(m_items[m_current]->m_marker)->Unk0x00436cf0();
                    }
                    return;
                }
            }
            m_current = -1;
        }
    }

    char m_unk0x00[0x08];
    DaviArray<CUnkScriptTarget*> m_items; // 0x08
    int m_current; // 0x14
};

class CKittVehicle {
public:
    void Unk0x0042fdb0(CUnkButtonSource* p_source);

    char m_unk0x00[0x3cf];
    bool m_nextWasDown; // 0x3cf
    bool m_prevWasDown; // 0x3d0
    char m_unk0x3d1[0x494 - 0x3d1];
    CUnkMessages* m_messages;     // 0x494
    CUnkScriptTargets* m_targets; // 0x498
};

static inline bool IsDown(CUnkRoundRobinOwnerB* p_buttons, int p_action)
{
    return reinterpret_cast<CUnkWheelGroups*>(p_buttons->Unk0x004c6f40(p_action).Get())->Unk0x004c5ff0();
}

// See CUnkCounted. The depth is for the function below.
#pragma inline_depth(3)

// The numbers are those of the actions "LOCK_NEXT_TARGET" and "LOCK_PREV_TARGET" in application_action_binding.cpp.
// FUNCTION: KNIGHTRIDER 0x0042fdb0
void CKittVehicle::Unk0x0042fdb0(CUnkButtonSource* p_source)
{
    CUnkRoundRobinOwnerB* buttons = &p_source->m_owner->m_buttons;
    // The second button is written out below: there the original lets go of the action in place, here with a call.
    bool down = IsDown(buttons, 0x12);
    if ((m_nextWasDown ^ static_cast<char>(down)) && down) {
        // The original calls the Add of the row here, and has it in place for the second button: there it is Say().
        reinterpret_cast<CUnkStringList&>(m_messages->m_lines).Unk0x0043b160("CHANGE LOCK");
        m_targets->Advance();
    }
    m_nextWasDown = down;

    // prevDown is the variable down under another name. Found by trying variants: without the reference the compiler puts the
    // xor below in another order.
    bool& prevDown = down;
    prevDown = reinterpret_cast<CUnkWheelGroups*>(buttons->Unk0x004c6f40(0x13).Get())->Unk0x004c5ff0();
    if ((m_prevWasDown ^ static_cast<char>(prevDown)) && prevDown) {
        m_messages->Say("CHANGE LOCK");
        m_targets->Retreat();
    }
    m_prevWasDown = prevDown;
}

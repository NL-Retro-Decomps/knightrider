// The focus follower of a menu: it plays an animation for each move of the focus, named after the control that loses
// the focus and the one that gets it. The class names of the menu are the game's (from its RTTI); members, functions
// and the other names are ours.

#include "menu_focus_follower.h"

// The two functions of a counted pointer that the program folded into one each: the copy (0x004b4340) and the
// destructor (0x0043b940).
class CDaviGameState;
class CFixedProperty;

template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

    void* m_object;
};

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    CDaviRCPtr() {}
    ~CDaviRCPtr();

    void* m_object;
};

struct CUnkObjectUses {
    int m_unk0x00;
    int m_refs; // 0x04
};

// The control with the focus.
class CUnkFocusControl {
public:
    virtual void Delete(int p_flags);

    CUnkObjectUses* m_uses; // 0x04
    char m_unk0x08[0x70 - 0x08];
    DaviString m_name; // 0x70
};

struct CUnkFocusProxy {
    int m_unk0x00[2];
    CUnkFocusControl* m_object; // 0x08
};

// A pointer that is empty when its object is gone, and that has it deleted when only one other still keeps it.
class CUnkFocusPointer {
public:
    CUnkFocusPointer(const CUnkFocusPointer& p_other)
    {
        reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(&m_proxy)->CDaviRCPtr<CDaviGameState>::CDaviRCPtr<CDaviGameState>(
            reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_other));
    }
    ~CUnkFocusPointer()
    {
        CUnkFocusControl* object = Get();
        if (object && object->m_uses && object->m_uses->m_refs - 1 == 1) {
            object->Delete(object->m_uses->m_refs - 1);
        }
    }

    CUnkFocusProxy* Proxy() const { return static_cast<CUnkFocusProxy*>(m_proxy.m_object); }
    CUnkFocusControl* Get() const { return Proxy() ? Proxy()->m_object : 0; }

    CDaviRCPtr<CFixedProperty> m_proxy; // 0x00
};

class CDaviMenuWindow {
public:
    char m_unk0x00[0x260];
    CUnkFocusPointer m_focus; // 0x260
};

void Unk0x004a88a0(const DaviString* p_first, const DaviString* p_last, DaviString* p_to); // tiny_calls2.cpp
void Unk0x0043ba00(DaviString* p_first, DaviString* p_last);                               // tiny_calls.cpp

// The row as in davi_array.h, all of it put in place here.
class CUnkGrowingNames : public CUnkAnimationNames {
public:
    __forceinline int NextCapacity() const
    {
        int extra = m_count > 1 ? m_count : 1;
        int capacity = m_count + extra;
        if (capacity > 0x1fffffff) {
            capacity = 0x1fffffff;
        }
        return capacity;
    }
    __forceinline void Reserve(int p_capacity)
    {
        DaviString* items = (DaviString*) operator new(p_capacity * sizeof(DaviString));
        DaviString* to = items;
        DaviString* end = m_items + m_count;
        for (DaviString* from = m_items; from != end; from++) {
            new (to) DaviString(*from);
            DestroyItem(from);
            to++;
        }
        operator delete(m_items);
        m_items = items;
        m_capacity = p_capacity;
    }
    __forceinline void Add(const DaviString& p_name)
    {
        if (m_count + 1 > m_capacity) {
            Reserve(NextCapacity());
        }
        new (m_items + m_count) DaviString(p_name);
        m_count++;
    }
    void RemoveFirst()
    {
        Unk0x004a88a0(m_items + 1, m_items + m_count, m_items);
        Unk0x0043ba00(m_items + m_count - 1, m_items + m_count);
        m_count--;
    }
};

// The update of every menu node, declared under the name leaf_methods_three.cpp gives it.
class CDaviGameObjectGraphicalVehicle {
public:
    void Unk0x004b74a0(void* p_unk);
};

inline DaviString CDaviMenuFocusFollower::FocusName() const
{
    if (m_window) {
        CUnkFocusPointer focus = m_window->m_focus;
        CUnkFocusControl* control = focus.Get();
        if (control) {
            return control->m_name;
        }
    }
    return "";
}

// The focus has moved: the animation of the move has to wait for those before it.
// Does not match yet: the original keeps the focused control in esi while it reads its name, which gives the scratch
// registers after it another order, and calls the deleting destructor of the names that the row moves. An inline depth of
// 3 gives that call, but makes the rest differ more.
// FUNCTION: KNIGHTRIDER 0x0049e230
void CDaviMenuFocusFollower::Unk0x0049e230(void*)
{
    DaviString name = FocusName();
    if (m_focusName != name) {
        DaviString animation = m_focusName + "_TO_" + name;
        static_cast<CUnkGrowingNames&>(m_waiting).Add(animation);
        m_focusName = name;
    }
}

// Plays the next animation when the last one is done, or that of the control itself when none waits.
// FUNCTION: KNIGHTRIDER 0x0049e400
void CDaviMenuFocusFollower::Unk0x0049e400(void* p_time)
{
    if (!m_started) {
        Unk0x0049e070();
    }
    if (strcmp(m_playing.Text(), "") != 0) {
        Unk0x004a14d0(m_playing, p_time, false);
    }
    if (Animations()->IsFinished()) {
        if (m_waiting.m_count > 0) {
            m_playing = m_waiting.m_items[0];
            static_cast<CUnkGrowingNames&>(m_waiting).RemoveFirst();
        }
        else {
            Animations()->Stop();
            m_playing = m_focusName;
        }
    }
    reinterpret_cast<CDaviGameObjectGraphicalVehicle*>(this)->Unk0x004b74a0(p_time);
}

// The start of a focus follower: it finds the window it belongs to and asks to be told when the focus moves. The class
// names of the menu are the game's (from its RTTI); members, functions and the other names are ours. The file sorts
// after menu_window_focus.cpp, which has the copy of the pointer's destructor that matches.

// A pointer to a method takes two words here, as when a class can have more than one base.
#pragma pointers_to_members(full_generality, multiple_inheritance)

#define DAVI_RC_CALLS_DELETE_THIS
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

class CLeaf0x00401c60 {
public:
    int Unk0x00401c60(); // leaf_getters_100d.cpp: the number of uses
};

class CLeaf0x00528000 {
public:
    bool Unk0x00528000(); // leaf_getters_50e.cpp: true for a pointer without an object
};

class CDaviGameObject {
public:
    virtual void Delete(int p_flags);

    int m_unk0x04;
    char m_unk0x08[0x70 - 0x08];
    DaviString m_name; // 0x70
};

struct CUnkFocusProxy {
    int m_unk0x00[2];
    CDaviGameObject* m_object; // 0x08
};

// A pointer that is empty when its object is gone, and that has it deleted when only one other still keeps it.
template <class T>
class CDaviObjectPtr {
public:
    CDaviObjectPtr(const CDaviObjectPtr<T>& p_other)
    {
        reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(&m_proxy)->CDaviRCPtr<CDaviGameState>::CDaviRCPtr<CDaviGameState>(
            reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_other));
    }
    ~CDaviObjectPtr()
    {
        if (Proxy()) {
            T* object = Proxy()->m_object;
            if (object) {
                int uses = reinterpret_cast<CLeaf0x00401c60*>(object)->Unk0x00401c60();
                if (uses == 1) {
                    object->Delete(uses);
                }
            }
        }
    }

    CUnkFocusProxy* Proxy() const { return static_cast<CUnkFocusProxy*>(m_proxy.m_object); }
    bool IsEmpty() { return reinterpret_cast<CLeaf0x00528000*>(this)->Unk0x00528000(); }

    CDaviRCPtr<CFixedProperty> m_proxy; // 0x00
};

typedef void (CDaviMenuFocusFollower::*CUnkFocusHandler)(void* p_sender);

// What a control calls: a method of one object.
class CDaviMenuEvent : public CDaviRC {
public:
    CDaviMenuEvent(CDaviMenuFocusFollower* p_object, CUnkFocusHandler p_handler)
        : m_handler(p_handler), m_object(p_object)
    {
    }
    virtual ~CDaviMenuEvent()
    {
        m_object = 0;
        m_handler = 0;
    }

    CUnkFocusHandler m_handler;       // 0x08
    CDaviMenuFocusFollower* m_object; // 0x10
    int m_unk0x14;
};

// The rows of pointers that the linker kept one copy of.
struct IniSection;
class CUnkRowObject;

template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const; // ini_file.cpp
};

template <>
class DaviArray<CDaviRCPtr<CUnkRowObject> > {
public:
    void Reserve(int p_capacity); // row_growth_and_walks.cpp
};

// What a control calls when something happens.
class CUnkEventList {
public:
    void Add(CDaviMenuEvent* p_event) { Append(p_event); }
    void Append(const CDaviRCPtr<CDaviMenuEvent>& p_event)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<CDaviRCPtr<CUnkRowObject> >*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        new (m_items + m_count) CDaviRCPtr<CDaviGameState>(
            reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_event));
        m_count++;
    }

    CDaviRCPtr<CDaviMenuEvent>* m_items; // 0x00
    int m_count;                         // 0x04
    int m_capacity;                      // 0x08
};

class CDaviMenuWindow : public CDaviGameObject {
public:
    char m_unk0x74[0x260 - 0x74];
    CDaviObjectPtr<CDaviGameObject> m_focus; // 0x260
    char m_unk0x264[0x278 - 0x264];
    CUnkEventList m_focusMoved; // 0x278
};

class CUnkNode;
void* Unk0x004bac50(CUnkNode* p_node);            // leaf_methods_three.cpp: the object that belongs to a node
CDaviMenuWindow* Unk0x004a0fa0(CUnkNode* p_node); // animation_ref_forwards.cpp: the window above a node

// The window of a node, or else the one above it.
static inline CDaviMenuWindow* FindWindow(CUnkNode* p_node)
{
    if (p_node) {
        CDaviGameObject* object = static_cast<CDaviGameObject*>(Unk0x004bac50(p_node));
        CDaviMenuWindow* window = dynamic_cast<CDaviMenuWindow*>(object);
        if (!window) {
            window = Unk0x004a0fa0(p_node);
        }
        return window;
    }
    return 0;
}

struct CUnkNodeOwner;

class CUnk0x004b7660 {
public:
    void Unk0x004b7660(CUnkNodeOwner* p_owner); // list_member_owner.cpp
};

struct CUnkFollowerScene {
    char m_unk0x00[0x18];
    CUnkNode* m_node; // 0x18
};

inline DaviString CDaviMenuFocusFollower::FocusName() const
{
    if (m_window) {
        CDaviObjectPtr<CDaviGameObject> focus = m_window->m_focus;
        if (!focus.IsEmpty()) {
            return focus.Proxy()->m_object->m_name;
        }
    }
    return "";
}

// FUNCTION: KNIGHTRIDER 0x0049e070
void CDaviMenuFocusFollower::Unk0x0049e070()
{
    if (!m_started) {
        m_window = FindWindow(Scene()->m_node);
        if (m_window) {
            m_window->m_focusMoved.Add(new CDaviMenuEvent(this, &CDaviMenuFocusFollower::Unk0x0049e230));
            m_focusName = FocusName();
            reinterpret_cast<CUnk0x004b7660*>(this)->Unk0x004b7660(reinterpret_cast<CUnkNodeOwner*>(m_window));
        }
    }
    m_started = true;
}

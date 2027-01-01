#ifndef MENU_OBJECT_POINTERS_H
#define MENU_OBJECT_POINTERS_H

// The pointers to a menu control or window that the files about the menu level and its windows share. Such a pointer
// counts what stands for the object, and is empty when the object is gone. CDaviObjectPtr, CDaviRCPtr, CDaviGameObject
// and CDaviGameState are the game's names (from its RTTI and the names of its templates), the others are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CDaviGameState;
class CFixedProperty;

// The linker folded the copies of these pointers into one function (0x004b4340, game_state_tree.cpp) and their
// releases too (0x0043b940, ini_file_system.cpp). The types are those that the two have in our symbols.
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

    CDaviGameState* m_object;
};

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    CDaviRCPtr() {}
    ~CDaviRCPtr();

    CFixedProperty* m_object;
};

class CLeaf0x00401c60 {
public:
    int Unk0x00401c60(); // leaf_getters_100d.cpp: the number of pointers to an object
};

class CLeaf0x004a8580 {
public:
    int Unk0x004a8580(); // leaf_getters_100d.cpp: the object of a pointer
};

class CLeaf0x00528000 {
public:
    bool Unk0x00528000(); // leaf_getters_50e.cpp: true for a pointer without an object
};

class CUnkPointedAt;

// What stands for an object: the game's CDaviObjectRefProp (object_ref_prop.cpp).
struct CUnkPointedProxy {
    int m_unk0x00;
    int m_refs;              // 0x04: counts the object's own pointer too
    CUnkPointedAt* m_object; // 0x08
};

// What every object that such a pointer can have begins with: the game's CDaviObjectWithRefProp.
class CUnkPointedAt {
public:
    virtual void Delete(int p_flags); // the deleting destructor

    CUnkPointedProxy* m_proxy; // 0x04
};

// The pointer as the files have it in place. Its end also deletes an object that only one pointer still has.
// CDaviRefProxy and CUnkControlPtr of menu_edit_controls.h are the same two things, for a pointer to a control whose
// release is in place.
template <class T>
class CUnkMenuPtr {
public:
    CUnkMenuPtr(const CUnkMenuPtr<T>& p_other)
    {
        reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(this)->CDaviRCPtr<CDaviGameState>::CDaviRCPtr<CDaviGameState>(
            reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_other));
    }
    // From what stands for the object, or 0.
    explicit CUnkMenuPtr(CDaviRC* p_proxy)
    {
        m_proxy.m_object = reinterpret_cast<CFixedProperty*>(p_proxy);
        if (p_proxy) {
            p_proxy->AddRef();
        }
    }
    ~CUnkMenuPtr()
    {
        if (Proxy()) {
            CUnkPointedAt* object = Proxy()->m_object;
            if (object) {
                int uses = reinterpret_cast<CLeaf0x00401c60*>(object)->Unk0x00401c60();
                if (uses == 1) {
                    object->Delete(1);
                }
            }
        }
    }

    CUnkPointedProxy* Proxy() const { return reinterpret_cast<CUnkPointedProxy*>(m_proxy.m_object); }
    T* Object() const { return reinterpret_cast<T*>(Proxy()->m_object); }
    T* Get() const { return !Proxy() ? 0 : Object(); }
    T* operator->() const { return Object(); }
    // The same as calls.
    T* GetByCall() { return reinterpret_cast<T*>(reinterpret_cast<CLeaf0x004a8580*>(this)->Unk0x004a8580()); }
    bool IsEmpty() { return reinterpret_cast<CLeaf0x00528000*>(this)->Unk0x00528000(); }

    CDaviRCPtr<CFixedProperty> m_proxy; // 0x00
};

// The same pointer where the original also has the counting of the uses in place. STRONGLY SUPPORTED: the game has one
// class for both, and the compiler stops putting the counting in place after one or two pointers in a function
// (0x0049fdf0 and 0x0049f770 have both forms). One class was tried in eight forms: then it stops at another pointer.
// The condition is written out because 0x004a5a30 does not match with an inline function for the counting.
template <class T>
class CUnkMenuPtrCounting {
public:
    CUnkMenuPtrCounting(const CUnkMenuPtr<T>& p_other)
    {
        reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(this)->CDaviRCPtr<CDaviGameState>::CDaviRCPtr<CDaviGameState>(
            reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_other));
    }
    // From what stands for the object, or 0.
    explicit CUnkMenuPtrCounting(CDaviRC* p_proxy)
    {
        m_proxy.m_object = reinterpret_cast<CFixedProperty*>(p_proxy);
        if (p_proxy) {
            p_proxy->AddRef();
        }
    }
    ~CUnkMenuPtrCounting()
    {
        CUnkPointedProxy* proxy = Proxy();
        if (proxy && proxy->m_object && proxy->m_object->m_proxy && proxy->m_object->m_proxy->m_refs - 1 == 1) {
            proxy->m_object->Delete(1);
        }
    }

    CUnkPointedProxy* Proxy() const { return reinterpret_cast<CUnkPointedProxy*>(m_proxy.m_object); }
    T* Object() const { return reinterpret_cast<T*>(Proxy()->m_object); }
    T* Get() const { return !Proxy() ? 0 : Object(); }

    CDaviRCPtr<CFixedProperty> m_proxy; // 0x00
};

class CDaviGameObject;

template <class T>
class CDaviObjectPtr;

// The same pointer where the original calls its destructor (0x0043b680, menu_window_focus.cpp).
template <>
class CDaviObjectPtr<CDaviGameObject> {
public:
    template <class T>
    CDaviObjectPtr(const CUnkMenuPtr<T>& p_other)
    {
        reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(this)->CDaviRCPtr<CDaviGameState>::CDaviRCPtr<CDaviGameState>(
            reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_other));
    }
    ~CDaviObjectPtr();

    void* Object() const { return m_proxy->m_object; }
    void* GetByCall() { return reinterpret_cast<void*>(reinterpret_cast<CLeaf0x004a8580*>(this)->Unk0x004a8580()); }

    CUnkPointedProxy* m_proxy; // 0x00
};

#endif

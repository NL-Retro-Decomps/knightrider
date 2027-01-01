// Making all objects of a level at once. CDaviGameLevelStateCreateObjects, CDaviGameLevel, CDaviNiScene, CDaviRC and
// CDaviRCPtr are the game's names (from its RTTI and its templates), the others are ours.

#include "level_making_state.h"

class CFixedProperty;

// The counted pointer whose release is a call (0x0043b940).
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr();

    void* m_object; // 0x00
};

// Only what is called here (ini_file.cpp).
struct IniEntry;

template <class T>
class DaviArray;

template <>
class DaviArray<IniEntry*> {
public:
    void Clear(bool p_free);
};

template <class T>
inline void DestroyItems(T* p_from, T* p_end)
{
    for (; p_from != p_end; p_from++) {
        p_from->~T();
    }
}

struct CUnkPhysicsLevel;
void Unk0x004b5f10(CUnkPhysicsLevel* p_level); // game_level_physics_loading.cpp

class CLeaf0x004a6a80 {
public:
    int* Unk0x004a6a80(int p_index); // leaf_getters_50.cpp: the item of a row
};

// An object of the engine.
class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: releases
};

struct CUnkEnginePointer {
    ~CUnkEnginePointer()
    {
        if (m_object) {
            m_object->Unk0x00403d90();
        }
    }

    CUnkOwnCounted* m_object;
};

struct CUnkEntryCount {
    int m_unk0x00;
    int m_count; // 0x04
};

class CUnkShared {
public:
    virtual void Unk0x00(int p_flags);

    CUnkEntryCount* m_uses; // 0x04
};

struct CUnkSharer {
    int m_unk0x00[2];
    CUnkShared* m_used; // 0x08
};

// Deletes what it refers to when only this and one other still use it. The original passes the number of uses, which is 1
// there, as the flag of the deleting destructor (push edx at 0x004b69b5).
struct CUnkLastUserRef {
    ~CUnkLastUserRef()
    {
        if (m_user && m_user->m_used && m_user->m_used->m_uses && m_user->m_used->m_uses->m_count - 1 == 1) {
            m_user->m_used->Unk0x00(m_user->m_used->m_uses->m_count - 1);
        }
        reinterpret_cast<CDaviRCPtr<CFixedProperty>*>(this)->CDaviRCPtr<CFixedProperty>::~CDaviRCPtr();
    }

    CUnkSharer* m_user;
};

// A CUnkTextObjectMaker of level_making_state.h, as its end is in place in the second loop, where both releases are
// calls. This and the next description are here only for the match: the class of the header does not describe the end.
struct CUnkCreatedObject {
    CUnkEnginePointer m_object; // 0x00
    int m_unk0x04;
    CUnkLastUserRef m_ref; // 0x08
    int m_unk0x0c;
};

// The same with the two releases in place, as in the deleting destructor (0x004b6290) that the first loop calls.
// release_destructors.cpp has that function, under this class name.
class CUnkEngineObject {
public:
    virtual ~CUnkEngineObject();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkEngineHold {
    ~CUnkEngineHold()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkEngineObject* m_object;
};

class CUnkSharedUser : public CDaviRC {
public:
    CUnkShared* m_used; // 0x08
};

struct CUnkLastUserHold {
    ~CUnkLastUserHold()
    {
        if (m_user.Get() && m_user->m_used && m_user->m_used->m_uses && m_user->m_used->m_uses->m_count - 1 == 1) {
            m_user->m_used->Unk0x00(1);
        }
    }

    CDaviRCPtr<CUnkSharedUser> m_user;
};

struct CUnkObjectToCreate {
    CUnkEngineHold m_object; // 0x00
    int m_unk0x04;
    CUnkLastUserHold m_ref; // 0x08
    int m_unk0x0c;
};

// The row m_makers of the state, with the two descriptions of its items.
struct CUnkMakers {
    void ClearHere()
    {
        DestroyItems(m_items, m_items + m_count);
        m_count = 0;
    }
    CUnkCreatedObject* Created(int p_index) { return reinterpret_cast<CUnkCreatedObject*>(m_items[p_index]); }

    CUnkObjectToCreate** m_items; // 0x00
    int m_count;                  // 0x04
    int m_capacity;               // 0x08
};

// As in ni_scene.h, which has the group at the same place. That the level has one at 0x60 is STRONGLY SUPPORTED.
class CDaviNiScene {
public:
    char m_unk0x00[0x08];
    CUnkSceneGroup* m_scene; // 0x08
};

// The level: CDaviGameLevel of game_level_constructor.cpp, where 0x60 is m_view.
class CUnkMadeLevel : public CUnkLevelObjects {
public:
    char m_unk0x08[0x60 - 0x08];
    CDaviNiScene* m_scene; // 0x60
};

// Never called, but without it the deleting destructor (0x004b6290) no longer matches (found by trying). LIKELY the
// compiler writes that one with the inline depth of the first delete in the file, which would be the 0 below, and the
// linker takes the copy of this file.
static inline void DeleteMaker(CUnkObjectToCreate* p_maker)
{
    delete p_maker;
}

// The body of 0x004b6200 (shadow_entries.cpp), which 0x004b6310 calls at the same point; LIKELY one inline function in the
// original. The depth keeps the deleting destructor a call, as the original has it here, while the second loop below has
// it in place. Found by trying.
#pragma inline_depth(0)
static inline void DeleteMakers(CDaviGameLevelStateCreateObjects* p_state)
{
    for (int i = 0; i < p_state->m_makers.m_count; i++) {
        delete reinterpret_cast<CUnkMakers&>(p_state->m_makers).m_items[i];
    }
    reinterpret_cast<DaviArray<IniEntry*>&>(p_state->m_makers).Clear(false);
}
#pragma inline_depth()

// Takes the physics of the level, collects what there is to make, makes it all, and attaches the objects to each other.
// FUNCTION: KNIGHTRIDER 0x004b68e0
void CDaviGameLevelStateCreateObjects::Unk0x004b68e0(CUnkNodeKind* p_kind)
{
    Unk0x004b5f10(reinterpret_cast<CUnkPhysicsLevel*>(m_level.Get()));
    DeleteMakers(this);
    Unk0x004b6670(static_cast<CUnkMadeLevel*>(m_level.Get())->m_scene->m_scene, 0);
    m_total = m_makers.Count();
    m_sinceStep = 0;
    for (int j = 0; j < m_makers.Count(); j++) {
        (*reinterpret_cast<CUnkTextObjectMaker**>(reinterpret_cast<CLeaf0x004a6a80*>(&m_makers)->Unk0x004a6a80(j)))
            ->Unk0x004b6560(p_kind, m_level);
    }
    Unk0x004b6a00();
    for (int k = 0; k < m_makers.Count(); k++) {
        delete reinterpret_cast<CUnkMakers&>(m_makers).Created(k);
    }
    reinterpret_cast<CUnkMakers&>(m_makers).ClearHere();
}

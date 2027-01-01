// One step of the state in which a level makes its objects. CDaviGameLevelStateCreateObjects and CDaviIniFileSystem are
// the game's names (from its RTTI), the others are ours.

#include "ini_file.h"
#include "level_making_state.h"

class CUnkHeld : public CDaviRC {};

class CUnkCallee0x004be8a0 {
public:
    void Unk0x004be8a0(int p_unk, CDaviRCPtr<CUnkHeld> p_held); // small_methods2.cpp: to another state
};

struct CUnkPhysicsLevel;
void Unk0x004b5f10(CUnkPhysicsLevel* p_level); // game_level_physics_loading.cpp

class CUnkShadowEntries {
public:
    void Unk0x004b6200(); // shadow_entries.cpp: empties the row of makers
};

class CLeaf0x004a6a80 {
public:
    int* Unk0x004a6a80(int p_index); // leaf_getters_50.cpp: the item of a row
};

// What the types of the level are told, as CUnkStepEvent in game_level_updating.cpp.
struct CUnkLevelStep {
    CUnkNodeKind m_time;                       // 0x00
    CUnkLevelObjects* m_level;                 // 0x0c
    CDaviGameLevelStateCreateObjects* m_state; // 0x10
};

// A type of game objects: CDaviGameObjectType of object_types.h, STRONGLY SUPPORTED, because the row at 0x18 of the level
// is the one in which 0x004b6670 looks up the types by name. The function is VUnk0x08 there; that of the sky box type
// (0x004bd2c0) reads 0x08 and 0x0c of the step.
class CUnkSteppedType {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08(int p_step); // vtable+0x08
};

class CUnkHolderList {
public:
    void Unk0x004b4e80(); // leaf_methods_three.cpp
};

class CUnkCountedRow {
public:
    void Unk0x004ddaf0(); // leaf_methods_three.cpp
};

// As in ni_scene.h, which has the group at the same place. That the level has one at 0x60 is STRONGLY SUPPORTED.
class CDaviNiScene {
public:
    char m_unk0x00[0x08];
    CUnkSceneGroup* m_scene; // 0x08
};

// The level: CDaviGameLevel of game_level_constructor.cpp, where 0x60 is m_view and 0x68 is m_unk0x68. It has this name
// because the symbols of the functions that it calls use it (keyed_action_dropping.cpp).
class CUnkObjectKeeper {
public:
    void Unk0x004b4970(int p_unused); // keyed_action_dropping.cpp
    void Unk0x004b4a30();             // kept_row_compacting.cpp

    // The same steps as 0x004b4d60, with two of them as calls.
    void Update(int p_step)
    {
        for (int i = 0; i < m_typeCount; i++) {
            m_types[i]->V08(p_step);
        }
        reinterpret_cast<CUnkHolderList*>(this)->Unk0x004b4e80();
        Unk0x004b4970(p_step);
        if (m_removed > 0) {
            Unk0x004b4a30();
        }
        m_rows.Unk0x004ddaf0();
        CDaviIniFileSystem::Default()->RemoveUnused();
        m_updated = true;
    }

    char m_unk0x00[0x14];
    int m_removed;             // 0x14
    CUnkSteppedType** m_types; // 0x18
    int m_typeCount;           // 0x1c
    char m_unk0x20[0x4a - 0x20];
    bool m_updated; // 0x4a
    char m_unk0x4b[0x60 - 0x4b];
    CDaviNiScene* m_scene; // 0x60
    char m_unk0x64[0x68 - 0x64];
    CUnkCountedRow m_rows; // 0x68
};

// First it collects what there is to make, then it makes ten objects in every step, then it attaches them to each other
// and updates the level for the first time.
// FUNCTION: KNIGHTRIDER 0x004b6310
void CDaviGameLevelStateCreateObjects::Unk0x004b6310(CUnkNodeKind* p_time)
{
    switch (m_state) {
    case 2: {
        for (int i = 0; i < 10; i++) {
            if (m_next >= m_makers.m_count) {
                reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(3, 0);
                return;
            }
            (*reinterpret_cast<CUnkTextObjectMaker**>(
                 reinterpret_cast<CLeaf0x004a6a80*>(&m_makers)->Unk0x004a6a80(m_next)))
                ->Unk0x004b6560(p_time, m_level);
            m_sinceStep++;
            // At every 25th part of the objects the counter starts again (0x004b6381), and nothing else happens.
            // SPECULATIVE: a progress bar was drawn here once.
            if (m_sinceStep > m_total * 0.04f) {
                m_sinceStep = 0;
            }
            m_next++;
        }
        break;
    }
    case 3: {
        Unk0x004b6a00();
        CUnkLevelStep step;
        step.m_level = m_level.Get();
        step.m_state = this;
        step.m_time.m_first = p_time->First();
        step.m_time.m_second = p_time->Second();
        step.m_time.m_unk0x08 = p_time->m_unk0x08;
        reinterpret_cast<CUnkObjectKeeper*>(m_level.Get())->Update(reinterpret_cast<int>(&step));
        m_ready = true;
        break;
    }
    case 4:
        m_ready = true;
        break;
    case 0:
    case 1:
        ; // the empty statement gives the jump table of the original; found by trying
    default:
        Unk0x004b5f10(reinterpret_cast<CUnkPhysicsLevel*>(m_level.Get()));
        reinterpret_cast<CUnkShadowEntries*>(this)->Unk0x004b6200();
        Unk0x004b6670(reinterpret_cast<CUnkObjectKeeper*>(m_level.Get())->m_scene->m_scene, 0);
        m_total = m_makers.m_count;
        m_sinceStep = 0;
        reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(2, 0);
        m_next = 0;
        break;
    }
}

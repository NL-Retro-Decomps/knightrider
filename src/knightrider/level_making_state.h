#ifndef LEVEL_MAKING_STATE_H
#define LEVEL_MAKING_STATE_H

// The state in which a level makes its objects, as level_node_collecting.cpp, level_object_attaching.cpp,
// level_making_step.cpp and level_objects_making.cpp use it. CDaviGameLevelStateCreateObjects, CDaviGameLevel,
// CDaviGameObjectType, CDaviRC and CDaviRCPtr are the game's names (from its RTTI and its templates), the others are
// ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

struct CUnkNodeKind;
class CUnkNamedItem; // a type of game objects, STRONGLY SUPPORTED as CDaviGameObjectType; see game_level_type_adding.cpp
class CUnkMadeObject;
class CUnkSceneGroup; // the group of the engine that is the scene, as in scene_file_loading.cpp

// The level: CDaviGameLevel of game_level_constructor.cpp. It has this name because the symbol of 0x004b6560 uses it.
class CUnkLevelObjects : public CDaviRC {};

// A node of the engine, as far as it is counted.
class CUnkMakerNode {
public:
    virtual ~CUnkMakerNode();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// What the counted pointers to a made object count.
struct CUnkMadeProperty {
    int m_unk0x00[2];
    CUnkMadeObject* m_object; // 0x08
};

// A reference to a made object, which its constructor (0x004c5860) leaves empty.
class CUnk0x004c5860 {
public:
    CUnk0x004c5860(); // small_methods2.cpp

    CUnkMadeObject* Object() const { return m_property->m_object; }
    CUnkMadeObject* Get() const { return !m_property ? 0 : Object(); }

    CUnkMadeProperty* m_property; // 0x00
};

// What an object is made from, and then a reference to the object.
class CUnkTextObjectMaker {
public:
    CUnkTextObjectMaker(CUnkMakerNode* p_node, CUnkNamedItem* p_type, CUnkTextObjectMaker* p_above)
        : m_node(p_node), m_type(p_type), m_above(p_above)
    {
    }

    void Unk0x004b6560(CUnkNodeKind* p_kind, CDaviRCPtr<CUnkLevelObjects> p_level); // text_object_maker.cpp

    CDaviRCPtr<CUnkMakerNode> m_node; // 0x00
    CUnkNamedItem* m_type;            // 0x04
    CUnk0x004c5860 m_object;          // 0x08
    CUnkTextObjectMaker* m_above;     // 0x0c: that of the closest node above this one
};

struct CUnkMakerRow {
    int Count() const { return m_count; }

    CUnkTextObjectMaker** m_items; // 0x00
    int m_count;                   // 0x04
    int m_capacity;                // 0x08
};

// What a state is told of every frame. One object under two names: CUnkStartTime in mission_compiler_start.cpp, where
// 0x0041a260 puts the application at 0x08, and CUnkNodeKind in text_object_maker.cpp, where 0x004b6560 passes that
// member on. It has the second name here, because the symbol of 0x004b6560 uses it.
struct CUnkNodeKind {
    float First() const { return m_first; }
    float Second() const { return m_second; }

    float m_first;  // 0x00
    float m_second; // 0x04
    int m_unk0x08;  // 0x08
};

struct CUnkTextRow {
    void* m_items;  // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

// game_state_constructors.cpp has the constructor, game_level_create_state_end.cpp the destructor.
class CDaviGameLevelStateCreateObjects {
public:
    void Unk0x004b6310(CUnkNodeKind* p_time); // level_making_step.cpp, vtable+0x04 of 0x00612cec
    void Unk0x004b6670(CUnkSceneGroup* p_node, CUnkTextObjectMaker* p_above); // level_node_collecting.cpp
    void Unk0x004b68e0(CUnkNodeKind* p_kind);                                 // level_objects_making.cpp
    void Unk0x004b6a00();                                                     // level_object_attaching.cpp

    char m_unk0x00[0x10];
    int m_state;  // 0x10
    bool m_ready; // 0x14
    char m_unk0x15[0x28 - 0x15];
    CDaviRCPtr<CUnkLevelObjects> m_level; // 0x28
    CUnkMakerRow m_makers;                // 0x2c
    int m_unk0x38;
    int m_total;         // 0x3c
    int m_sinceStep;     // 0x40
    bool m_allChildren;  // 0x44
    int m_next;          // 0x48
    CUnkTextRow m_errors; // 0x4c
};

#endif

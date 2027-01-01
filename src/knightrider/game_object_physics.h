#ifndef GAME_OBJECT_PHYSICS_H
#define GAME_OBJECT_PHYSICS_H

// The physics of an object of the game, as far as its making and its constraint use it. CDaviGameObjectPhysics,
// CDaviGameObject and CPhysicalObject are the game's names (from its RTTI); the other names are ours.

#include "davi_rc_ptr.h"
#include "davi_string.h"

DaviString Unk0x0048dda0(void* p_node); // small_forwards.cpp: the name of a node
DaviString Unk0x0048df10(void* p_from); // hundred_byte_methods.cpp: the text a node carries

extern const int g_unk0x00612cb8; // game_object_physics_constraint.cpp

struct CUnkPhysicsVector {
    void Set(float p_x, float p_y, float p_z)
    {
        m_x = p_x;
        m_y = p_y;
        m_z = p_z;
    }

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkPhysicsTurn {
    float m_values[9];
};

// The node of an object in the scene.
class CUnkPhysicsNode {
public:
    virtual ~CUnkPhysicsNode();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0x28 - 0x08];
    float m_radius;         // 0x28: half the width of a box in 0x004bb510
    CUnkPhysicsTurn m_turn; // 0x2c
};

class CDaviGameObject {
public:
    CUnkPhysicsNode* Node() const { return m_hasNode ? m_node : 0; }

    char m_unk0x00[0x94]; // begins with the table
    bool m_hasNode;          // 0x94
    CUnkPhysicsNode* m_node; // 0x98
};

// What the engine keeps of a body, as far as it is used here.
struct CUnkPhysicsCore {
    unsigned int m_unk0x00 : 2;
    unsigned int m_kind : 2;
};

struct CUnkPhysicsBody {
    char m_unk0x00[0x98];
    CUnkPhysicsCore* m_core; // 0x98
};

class CUnkConstraintTemplate;

class CPhysicalObject {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10(CUnkConstraintTemplate* p_template); // 0x004cc7c0: makes the constraint

    char m_unk0x04[0x0c - 0x04];
    CUnkPhysicsBody* m_body; // 0x0c
};

struct CUnkWheelLevel;
class CPhysicalObjectTemplate;
class CUnkShapeHolder;

class CDaviGameObjectPhysics {
public:
    virtual void V00(CUnkWheelLevel* p_level);
    // 0x004bb510. p_unk1 is a CDaviIniFile*; it is an int as in physical_vehicle_making.cpp.
    virtual void V04(CDaviGameObject* p_owner, int p_unk1, CUnkWheelLevel* p_level, int p_unk3, int p_unk4);
    virtual void V08(); // the parameters and the result of these two are not shown here
    virtual void V0c();

    void Unk0x004bc0c0();

    CDaviGameObject* m_owner;            // 0x04
    bool m_debug;                        // 0x08: "debug"
    CPhysicalObjectTemplate* m_template; // 0x0c
    CUnkShapeHolder* m_shape;            // 0x10
    CPhysicalObject* m_object;           // 0x14
};

#endif

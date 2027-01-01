// Fixing an object of the physics in its place or to an axis, as the section "Constraint" in the text of its node says.
// The names of the settings are the program's; game_object_physics.h says which other names are.

#include "davi_setting.h"
#include "game_object_physics.h"
#include "ini_file.h"

#include <string.h>

// The number of corners above which 0x004bb510 counts a solid as large. It is here because that function reads it from
// memory: in its own file the compiler would put the number itself in the code.
// GLOBAL: KNIGHTRIDER 0x00612cb8
extern const int g_unk0x00612cb8 = 50;

class CUnkBase0x005f5db0 {
public:
    CUnkBase0x005f5db0();
};

class CUnk0x004cc140 : public CUnkBase0x005f5db0 {
public:
    CUnk0x004cc140(); // small_methods2.cpp
};

// A point of the engine has room for four numbers; the last one is not set here.
struct CUnkConstraintPoint {
    float m_x;
    float m_y;
    float m_z;
    float m_unk0x0c;
};

// What the engine makes a constraint from. Its size is that of the local in 0x004bc0c0.
class CUnkConstraintTemplate : public CUnk0x004cc140 {
public:
    void Unk0x005f5ec0(CUnkPhysicsBody* p_body, const CUnkConstraintPoint* p_place, const CUnkConstraintPoint* p_axis,
                       int p_heldMoves, int p_heldTurns, void* p_other, void* p_unk);

    // For each of the six directions.
    void SetBreakForce(float p_force)
    {
        for (int i = 0; i < 6; i++) {
            m_breakKinds[i] = 2;
            m_breakForces[i] = p_force;
        }
    }

    char m_unk0x000[0x11c - 0x01];
    int m_breakKinds[6];    // 0x11c
    float m_breakForces[6]; // 0x134
};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x005f5ec0
// CUnkConstraintTemplate::Unk0x005f5ec0

void CUnkConstraintTemplate::Unk0x005f5ec0(CUnkPhysicsBody* p_body, const CUnkConstraintPoint* p_place,
                                           const CUnkConstraintPoint* p_axis, int p_heldMoves, int p_heldTurns, void* p_other,
                                           void* p_unk)
{
}
#pragma auto_inline(on)

static inline int Flag(float p_value)
{
    return p_value != 0.0f ? 1 : 0;
}

// One step more than the call itself, as in cheap_traffic_vehicle_making.cpp.
static __forceinline DaviString NodeText(void* p_node)
{
    return Unk0x0048df10(p_node);
}

// Does nothing without a node, or for a body whose core has 4 under the mask 0x0c (LIKELY at rest or not movable: Rests()
// in physics_object_maker.cpp makes the same test). With the type "fixed"
// the object cannot turn; with "rotator" the number of limits that are not zero decides which form the constraint gets,
// and with two of them the axis becomes the direction that has none. That "fixed" and three limits hold all turns, and one
// limit one of them, is LIKELY: the engine
// gets 3 and 1 there, and 0x005f5ec0 sets that many of three numbers to 1. With another type no constraint is made.
// Quirks of the original: "refobject" and the three "limit?trans" are read, but not used.
// Found by trying: the count that starts at zero and adds the flags one by one.
// FUNCTION: KNIGHTRIDER 0x004bc0c0
void CDaviGameObjectPhysics::Unk0x004bc0c0()
{
    if (!m_owner || m_object->m_body->m_core->m_kind == 1) {
        return;
    }
    CUnkPhysicsNode* found = m_owner->Node();
    if (!found) {
        return;
    }
    CDaviRCPtr<CUnkPhysicsNode> node(found);
    DaviString name = Unk0x0048dda0(node.Get());
    DaviString text = NodeText(node.Get());
    CDaviIniFakeFile file(name, text);
    CDaviSettingCategory* settings = reinterpret_cast<CDaviSettingList&>(file).Unk0x004dc210("Constraint");
    DaviString other = settings->Unk0x004dca10("refobject", "")->Unk0x004dd850();
    CUnkConstraintPoint place;
    place.m_x = settings->Unk0x004dca10("posx", "0.0")->Unk0x004dd850().ToFloat();
    place.m_y = settings->Unk0x004dca10("posy", "0.0")->Unk0x004dd850().ToFloat();
    place.m_z = settings->Unk0x004dca10("posz", "0.0")->Unk0x004dd850().ToFloat();
    CUnkConstraintPoint axis;
    axis.m_x = settings->Unk0x004dca10("limitxrot", "0")->Unk0x004dd850().ToFloat();
    axis.m_y = settings->Unk0x004dca10("limityrot", "0")->Unk0x004dd850().ToFloat();
    axis.m_z = settings->Unk0x004dca10("limitzrot", "0")->Unk0x004dd850().ToFloat();
    int limits = 0;
    limits += Flag(axis.m_x);
    limits += Flag(axis.m_y);
    limits += Flag(axis.m_z);
    settings->Unk0x004dca10("limitxtrans", "0")->Unk0x004dd850().ToInt();
    settings->Unk0x004dca10("limitytrans", "0")->Unk0x004dd850().ToInt();
    settings->Unk0x004dca10("limitztrans", "0")->Unk0x004dd850().ToInt();
    float breakForce = settings->Unk0x004dca10("breakforce", "0.0")->Unk0x004dd850().ToFloat();
    CUnkConstraintTemplate constraint;
    DaviString type = settings->Unk0x004dca10("type", "")->Unk0x004dd850();
    bool known = true;
    if (strcmp(type.Text(), "fixed") == 0) {
        constraint.Unk0x005f5ec0(m_object->m_body, &place, 0, 3, 3, 0, 0);
    }
    else if (strcmp(type.Text(), "rotator") == 0) {
        switch (limits) {
        case 0:
            constraint.Unk0x005f5ec0(m_object->m_body, &place, 0, 3, 0, 0, 0);
            break;
        case 1:
            constraint.Unk0x005f5ec0(m_object->m_body, &place, &axis, 3, 1, 0, 0);
            break;
        case 2:
            axis.m_x = axis.m_x == 0.0f ? 1.0f : 0.0f;
            axis.m_y = axis.m_y == 0.0f ? 1.0f : 0.0f;
            axis.m_z = axis.m_z == 0.0f ? 1.0f : 0.0f;
            constraint.Unk0x005f5ec0(m_object->m_body, &place, &axis, 3, 2, 0, 0);
            break;
        case 3:
            constraint.Unk0x005f5ec0(m_object->m_body, &place, 0, 3, 3, 0, 0);
            break;
        }
    }
    else {
        known = false;
    }
    if (known) {
        if (breakForce > 0.0) {
            constraint.SetBreakForce(breakForce);
        }
        m_object->V10(&constraint);
    }
}

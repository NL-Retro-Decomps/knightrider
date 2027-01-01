// Letting go of an object that waits until something happens to it. CDaviGameObjectSPOSimWait and CDaviGameObject are
// the game's names (from its RTTI); the other names are ours.

#include "davi_string.h"

#include <stdlib.h>

struct CUnkVector3 {
    CUnkVector3() {}
    CUnkVector3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x;
    float m_y;
    float m_z;
};

class CDaviGameObject {
public:
    void Unk0x004b7570(void* p_from, const DaviString& p_text); // scene_children.cpp: passes a message on
};

// The engine's body. This name and CUnkMadeBody are what the files of the three functions call its class.
class CUnkWheelTarget {
public:
    int Unk0x00449c90();          // small_forwards.cpp
    void Unk0x00449b10(int p_unk); // effect_factory_methods.cpp
};

class CUnkMadeBody {
public:
    void Unk0x0044b1f0(); // physvehicle_body_making.cpp
};

// The object around the body of the engine. LIKELY the class that body_refresh.cpp calls CUnkFollowedBody: both give what
// they have at 0x0c to 0x0044a800 (0x004cccc2 here).
class CUnkPushedObject {
public:
    // vectors_and_motions.cpp: pushes the body at a place
    void Unk0x004cccb0(const CUnkVector3& p_place, const CUnkVector3& p_push);

    CUnkWheelTarget* EngineBody() const { return m_engineBody; }

    char m_unk0x00[0x0c];
    CUnkWheelTarget* m_engineBody; // 0x0c
};

class CUnk0x0052ac20 {
public:
    void Unk0x0052ac20(int p_index); // small_methods2.cpp: plays a sound where the object is
};

class CDaviGameObjectSPOSimWait {
public:
    void Unk0x0052aab0(void* p_from, const DaviString& p_text);

    char m_unk0x00[0xd8];
    CUnkPushedObject* m_body; // 0xd8
    DaviString m_identifier;  // 0xdc
    float m_force;            // 0xe0
    float m_forceDelta;       // 0xe4
    CUnkVector3 m_direction;  // 0xe8
    bool m_released;          // 0xf4
    char m_unk0xf5[0xf8 - 0xf5];
    int m_collisionSound; // 0xf8: "ColSound" (0x0052a6e0)
    int m_triggerSound;   // 0xfc: "TriggerSound" (0x0052a6e0)
};

// The first message lets the object go: the force, which can differ by half of the delta to either side, pushes it.
// The original does not guard against a "forcedelta" between 0 and 1: that becomes 0 as a whole number, and the
// remainder is then a division by zero (0x0052ab36 and on).
// FUNCTION: KNIGHTRIDER 0x0052aab0
void CDaviGameObjectSPOSimWait::Unk0x0052aab0(void* p_from, const DaviString& p_text)
{
    if (!m_released) {
        m_body->EngineBody()->Unk0x00449b10(0);
        m_body->EngineBody()->Unk0x00449c90();
        reinterpret_cast<CUnkMadeBody*>(m_body->EngineBody())->Unk0x0044b1f0();
        if (m_force > 0.0f) {
            float force;
            if (m_forceDelta > 0.0f) {
                force = rand() % static_cast<int>(m_forceDelta) + (m_force - m_forceDelta * 0.5f);
            }
            else {
                force = m_force;
            }
            if (force < 0.0f) {
                force = 0.0f;
            }
            // Declared first and then assigned: that form serves the match.
            CUnkVector3 place;
            place = CUnkVector3(0.0f, 0.0f, 0.0f);
            CUnkVector3 push;
            push = CUnkVector3(force * m_direction.m_x, force * m_direction.m_y, force * m_direction.m_z);
            m_body->Unk0x004cccb0(place, push);
        }
        reinterpret_cast<CUnk0x0052ac20*>(this)->Unk0x0052ac20(m_triggerSound);
        m_released = true;
    }
    reinterpret_cast<CDaviGameObject*>(this)->Unk0x004b7570(p_from, p_text);
}

// A mine pushes an object away when it bursts. CGOMine, CDaviGameObject, CDaviGameObjectEntity, CVehicle, CKittVehicle and
// CPlayerVehicle are the game's names (from its RTTI), the others are ours.

#include <math.h>

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

struct CUnkVector {
    CUnkVector() {}
    CUnkVector(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkVector operator-(const CUnkVector& p_other) const
    {
        return CUnkVector(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    void operator*=(float p_scale)
    {
        m_x *= p_scale;
        m_y *= p_scale;
        m_z *= p_scale;
    }
    float Length() const { return static_cast<float>(sqrt(m_x * m_x + m_y * m_y + m_z * m_z)); }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkTurn {
    float m_entries[9];
};

CUnkVector operator*(const CUnkVector& p_vector, const CUnkTurn& p_turn); // body_state_copying.cpp

// The same under the name that vectors_and_motions.cpp gives it.
struct CUnkVector3 {
    CUnkVector3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkWorldState {
    char m_unk0x00[0x98];
    int m_step; // 0x98
};

class CUnkPushedObject {
public:
    void Unk0x004cccb0(const CUnkVector3& p_place, const CUnkVector3& p_push); // vectors_and_motions.cpp
};

class CUnkFollowedBody {
public:
    void Unk0x004ccf60(); // body_refresh.cpp

    const CUnkTurn& Turn()
    {
        if (m_step != m_world->m_step) {
            Unk0x004ccf60();
        }
        return m_turn;
    }

    char m_unk0x00[0x68];
    CUnkTurn m_turn; // 0x68
    char m_unk0x8c[0xa4 - 0x8c];
    int m_step; // 0xa4
    char m_unk0xa8[0xc0 - 0xa8];
    CUnkWorldState* m_world; // 0xc0
};

struct CUnkBodyHolder {
    char m_unk0x00[0x14];
    CUnkFollowedBody* m_body; // 0x14
};

struct CUnkMineNode {
    char m_unk0x00[0x50];
    CUnkVector m_place; // 0x50
};

struct CUnkMineNodeRef {
    CUnkMineNode* Get() const { return m_unk0x00 ? m_unk0x04 : 0; }

    bool m_unk0x00;
    CUnkMineNode* m_unk0x04; // 0x04
};

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();

    char m_unk0x04[0x94 - 0x04];
    CUnkMineNodeRef m_node; // 0x94
};

// GLOBAL: KNIGHTRIDER 0x00634808
// ??_R0?AVCDaviGameObjectEntity@@@8

class CDaviGameObjectEntity : public CDaviGameObject {
public:
    char m_unk0x9c[0xc4 - 0x9c];
    CUnkBodyHolder* m_holder; // 0xc4
};

class CVehicle : public CDaviGameObjectEntity {};
class CKittVehicle : public CVehicle {};
class CPlayerVehicle : public CVehicle {};

class CUnk0x0050a740 {
public:
    void Unk0x0050a740(int p_unk); // small_methods.cpp
    float Unk0x0050a760();         // driver_states.cpp
};

class CUnk0x004310c0 {
public:
    void Unk0x004310c0(); // leaf_methods_choosing.cpp
};

class CGOMine {
public:
    void Unk0x004248b0(void* p_object, float p_time);

    char m_unk0x00[0x94];
    CUnkMineNodeRef m_node; // 0x94
    char m_unk0x9c[0xdc - 0x9c];
    float m_strength; // 0xdc
    float m_reach;    // 0xe0
    char m_unk0xe4[0xfc - 0xe4];
    float m_damage; // 0xfc: LIKELY the damage: added to what 0x0050a760 gives of a player's vehicle
};

// Does not match yet: the original reads m_holder again for the turn, and here it stays in a register. That changes the
// registers of the whole function, and the vectors have other places on the stack.
// FUNCTION: KNIGHTRIDER 0x004248b0
void CGOMine::Unk0x004248b0(void* p_object, float p_time)
{
    CDaviGameObject* object = static_cast<CDaviGameObject*>(p_object);
    CDaviGameObjectEntity* entity = dynamic_cast<CDaviGameObjectEntity*>(object);
    if (entity && entity->m_holder) {
        CUnkVector way = entity->m_node.Get()->m_place - m_node.Get()->m_place;
        CUnkVector push = way;
        CUnkVector place = way;
        float distance = way.Length();
        if (distance > m_reach) {
            return;
        }
        place.m_z = 10.0f;
        push *= g_unk0x0060e420 / way.Length();
        push *= (m_reach - distance) / m_reach * m_strength;
        push.m_z = static_cast<float>(fabs(push.m_z) * 0.003f);
        place.m_x = way.m_x * -20.0f;
        place.m_y *= -20.0f;
        place = place * entity->m_holder->m_body->Turn();
        push *= g_unk0x0060e420 / p_time;
        CUnkVector pushed = push;
        CUnkVector3 at(place.m_x, place.m_y, place.m_z);
        reinterpret_cast<CUnkPushedObject*>(entity->m_holder->m_body)->Unk0x004cccb0(at, reinterpret_cast<const CUnkVector3&>(pushed));
        CPlayerVehicle* player = dynamic_cast<CPlayerVehicle*>(object);
        if (player) {
            CUnk0x0050a740* damaged = reinterpret_cast<CUnk0x0050a740*>(player);
            (damaged->*reinterpret_cast<void (CUnk0x0050a740::*)(float)>(&CUnk0x0050a740::Unk0x0050a740))(
                damaged->Unk0x0050a760() + m_damage);
        }
        CKittVehicle* kitt = dynamic_cast<CKittVehicle*>(object);
        if (kitt) {
            reinterpret_cast<CUnk0x004310c0*>(kitt)->Unk0x004310c0();
        }
    }
}

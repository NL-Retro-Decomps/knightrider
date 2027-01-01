// Pushes KITT to the road, or off it. CKITTDownForceSystem is the game's name (from its RTTI), the others are ours.

float Unk0x004cbad0(float p_value, float p_low, float p_high); // mission_compiler.cpp
extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

// float_constants.cpp: -1.0
struct CUnkVector3 {
    CUnkVector3(float p_x, float p_y, float p_z) : x(p_x), y(p_y), z(p_z) {}
    CUnkVector3 operator*(float p_by) const { return CUnkVector3(x * p_by, y * p_by, z * p_by); }

    float x;
    float y;
    float z;
};

struct CUnkPushedForce {
    void Set(const CUnkVector3& p_force)
    {
        m_on = true;
        m_force = p_force;
    }

    int m_unk0x00[3];
    CUnkVector3 m_force; // 0x0c
    char m_unk0x18[0xa8 - 0x18];
    bool m_on; // 0xa8
};

struct CUnkPushedCore {
    char m_unk0x00[0x20];
    float m_mass; // 0x20
};

struct CUnkPushedBody {
    char m_unk0x00[0x98];
    CUnkPushedCore* m_core; // 0x98
};

struct CUnkPushedVehicle {
    char m_unk0x00[0x3b4];
    int m_mode; // 0x3b4
};

struct CUnkPushedCar {
    char m_unk0x00[0x0c];
    CUnkPushedBody* m_body; // 0x0c
    char m_unk0x10[0x30 - 0x10];
    CUnkPushedVehicle* m_vehicle; // 0x30
    char m_unk0x34[0x120 - 0x34];
    float Speed() const { return m_speed; }
    float TopSpeed() const { return m_topSpeed; }

    float m_speed; // 0x120
    float m_topSpeed; // 0x124
};

class CKITTDownForceSystem {
public:
    void Unk0x004281b0();

    int m_unk0x00;
    CUnkPushedCar* m_car; // 0x04
    CUnkPushedForce* m_force; // 0x08
    char m_unk0x0c[0x40 - 0x0c];
    float m_from; // 0x40
    float m_scale; // 0x44
};

// The factor 3.6 makes kilometres per hour of metres per second.
// FUNCTION: KNIGHTRIDER 0x004281b0
void CKITTDownForceSystem::Unk0x004281b0()
{
    float factor = 1.0f;
    CUnkPushedCar* car = m_car;
    switch (car->m_vehicle->m_mode) {
    case 2:
    
    {
        float over = Unk0x004cbad0(car->Speed() * 3.6f / car->TopSpeed(), 0.0f, 1.0f) - m_from;
        if (over > g_unk0x0060e420) {
            return;
        }
        if (over > 0.0f) {
            factor = g_unk0x0060e420 - over / (g_unk0x0060e420 - m_from);
        }
        break;
    }
    case 3:
        if (car->Speed() * 3.6f <= car->TopSpeed()) {
            return;
        }
        factor = -1.0f;
        break;
    default:
        return;
    }
    m_force->m_on = true;
    m_force->m_force = CUnkVector3(0.0f, car->m_body->m_core->m_mass * m_scale * factor, 0.0f);
}

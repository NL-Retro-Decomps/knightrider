// KITT's body gets two values that follow its speed. The names are ours, except CKittVehicle (from the RTTI).

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

struct CUnkKittPart {
    char m_unk0x00[0x10];
    float m_unk0x10; // 0x10
};

struct CUnkKittForces {
    char m_unk0x00[0x38];
    CUnkKittPart m_part; // 0x38
};

struct CUnkKittBody {
    void Set(float p_value)
    {
        m_unk0x160 = p_value;
        CUnkKittPart* part = &m_forces->m_part;
        float value = m_unk0x160;
        if (!(value < 5000.0f)) {
            value = 5000.0f;
        }
        part->m_unk0x10 = value;
        m_unk0x160 = value;
    }

    char m_unk0x00[0x118];
    CUnkKittForces* m_forces; // 0x118
    char m_unk0x11c[0x160 - 0x11c];
    float m_unk0x160; // 0x160
    char m_unk0x164[0x1c0 - 0x164];
    float m_unk0x1c0; // 0x1c0
};

struct CUnkKittPhysics {
    char m_unk0x00[0x14];
    CUnkKittBody* m_body; // 0x14
};

class CUnkSpeedCurve {
public:
    float Unk0x00430150(float p_from, float p_to, float p_low, float p_high) const; // sibling_shapes.cpp
};

class CKittVehicle {
public:
    void Unk0x00430040();

    char m_unk0x00[0xc4];
    CUnkKittPhysics* m_physics; // 0xc4
    char m_unk0xc8[0xdc - 0xc8];
    float m_unk0xdc; // 0xdc
    char m_unk0xe0[0x240 - 0xe0];
    float m_speed; // 0x240
    char m_unk0x244[0x3b4 - 0x244];
    int m_unk0x3b4; // 0x3b4
    char m_unk0x3b8[0x4c0 - 0x3b8];
    float m_from;    // 0x4c0
    float m_to;      // 0x4c4
    float m_low;     // 0x4c8
    float m_high;    // 0x4cc
    float m_unk0x4d0; // 0x4d0
    char m_unk0x4d4[0x580 - 0x4d4];
    float m_unk0x580; // 0x580
    float m_unk0x584; // 0x584
};

// Does not match yet: the original keeps a value in memory that is in a register here.
// FUNCTION: KNIGHTRIDER 0x00430040
void CKittVehicle::Unk0x00430040()
{
    if (!m_unk0x3b4) {
        if (m_speed > 0.0f) {
            float low = (g_unk0x0060e420 - m_unk0x4d0) * m_unk0xdc;
            low = g_unk0x0060e420 - low;
            const CUnkSpeedCurve* curve = reinterpret_cast<const CUnkSpeedCurve*>(this);
            float first = curve->Unk0x00430150(m_from, m_to, m_low, m_high);
            float second = curve->Unk0x00430150(m_from, m_to, low, 1.0f);
            CUnkKittBody* body = m_physics->m_body;
            second = (second * second) * m_unk0x584;
            body->Set(first * m_unk0x580);
            m_physics->m_body->m_unk0x1c0 = second;
        }
        else {
            m_physics->m_body->m_unk0x1c0 = m_unk0x584 + m_unk0x584;
        }
    }
}

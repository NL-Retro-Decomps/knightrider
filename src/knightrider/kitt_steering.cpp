// How fast the steering wheel of KITT turns. CONFIRMED: this is a method of CKITTSteeringStrategy (the game's name, from
// its RTTI): 0x0042aa80, slot 1 of its vtable (0x0060f604), calls it with its own this pointer. CUnkSteering is that class
// under the name that physics_and_race_steps.cpp gives it; derived_classes.cpp has its constructor, with the same members
// from 0x0c to 0x40. All other names are ours.

#include <math.h>

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

int Unk0x004c5070(float p_first, float p_second, float p_tolerance, float* p_difference); // leaf_methods_eleven.cpp
float Unk0x004cbad0(float p_value, float p_low, float p_high); // mission_compiler.cpp: keeps a value between two limits

class CUnkSignedPower {
public:
    float Unk0x0042aac0(float p_base, float p_power); // partner_vehicle_and_fills.cpp
};

class CUnkRevCurve {
public:
    float Unk0x0042ab00() const; // sibling_shapes.cpp: a factor that depends on the speed of the engine
};

struct CUnkSteeringTick {
    float Step() const { return m_step; }

    float m_time; // 0x00
    float m_step; // 0x04: LIKELY the time since the last step, as in CUnkDrawContext of vehicle_lighting.h
};

class CUnkSteering {
public:
    void Unk0x0042ab80(const CUnkSteeringTick* p_tick, float* p_angle);

    char m_unk0x00[0x0c];
    float m_fastest;   // 0x0c: the highest speed of turning
    float m_deadZone;  // 0x10: a wish nearer to the middle than this counts only while it changes
    float m_tolerance; // 0x14
    float m_backRate;  // 0x18: the factor for turning back to the middle
    float m_power;     // 0x1c
    char m_unk0x20[0x30 - 0x20];
    float m_way; // 0x30: -1, 0 or 1, of the last step
    char m_unk0x34[0x38 - 0x34];
    float m_speed;    // 0x38: of turning
    float m_lastWish; // 0x3c: the last wish inside the dead zone; one outside it is not kept
    float m_angle;    // 0x40: from -1 to 1
};

// As macros, which write the division below twice: with functions, or with the quotient in a variable first, the compiler
// compares in another way. Found by trying variants.
#define SMALLEST(a, b) ((a) < (b) ? (a) : (b))
#define LARGEST(a, b) ((a) > (b) ? (a) : (b))

static inline float Size(float p_value)
{
    return (float) fabs(p_value);
}

// Takes the angle that the driver wishes, and gives the one that the steering has reached in this step. A wish inside the
// dead zone becomes 0 only when it is also within 0.001 of the last one there: a small wish that changes still counts.
// FUNCTION: KNIGHTRIDER 0x0042ab80
void CUnkSteering::Unk0x0042ab80(const CUnkSteeringTick* p_tick, float* p_angle)
{
    float change = 0.0f;
    float difference = 0.0f;
    float wish = *p_angle;
    if (Unk0x004c5070(wish, 0.0f, m_deadZone, &change) == 0) {
        int moved = Unk0x004c5070(wish, m_lastWish, 0.001f, &change);
        m_lastWish = wish;
        if (moved == 0) {
            wish = 0.0f;
        }
    }

    int order = Unk0x004c5070(wish, m_angle, m_tolerance, &difference);
    float way;
    if (order == 0) {
        way = 0.0f;
    }
    else if (order > 0) {
        way = 1.0f;
    }
    else {
        way = -1.0f;
    }
    if (way != m_way) {
        m_speed = 0.0f;
    }

    float speed = SMALLEST(difference / p_tick->Step(), m_fastest);
    speed = LARGEST(m_speed, speed);
    m_speed = speed;
    if (Size(wish) < Size(m_angle) || wish * m_angle < 0.0f) {
        speed *= m_backRate;
    }

    float angle = p_tick->Step() * speed * way + m_angle;
    if ((way == g_unk0x0060e420 && angle > wish) || (way == -1.0f && angle < wish)) {
        angle = wish;
    }
    angle = Unk0x004cbad0(angle, -1.0f, 1.0f);
    m_angle = angle;
    m_way = way;
    *p_angle = angle;
    *p_angle = reinterpret_cast<CUnkSignedPower*>(this)->Unk0x0042aac0(angle, m_power);
    *p_angle *= reinterpret_cast<CUnkRevCurve*>(this)->Unk0x0042ab00();
}

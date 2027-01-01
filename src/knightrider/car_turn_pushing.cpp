// Pushes a car in its ski mode (LIKELY: on the two wheels of one side): first along m_axis, which stops its slide to
// that side and steers it, then along its own second axis, which drives or brakes it. CSkiModeController is the game's
// name (from its RTTI), the others are ours.
// CUnkRevSound is CSkiModeController (STRONGLY SUPPORTED: slot 4 of its vtable 0x0060f51c is 0x00429470, which leads
// here by 0x00429290, 0x00429220 and 0x004294b0, and the offsets agree with ski_mode_constructor.cpp). It keeps the
// name that leaf_methods_three.cpp uses.

#include <math.h>

float Unk0x004cbad0(float p_value, float p_low, float p_high); // mission_compiler.cpp: keeps a value between two limits

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

// The physics library's vectors have a fourth number.
class CUnkEngineAxis {
public:
    CUnkEngineAxis() {}
    CUnkEngineAxis(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}
    void Unk0x00444e20(); // the library's: makes its length 1
    float Dot(const CUnkEngineAxis& p_other) const { return m_x * p_other.m_x + m_y * p_other.m_y + m_z * p_other.m_z; }

    float m_x;
    float m_y;
    float m_z;
    float m_unk0x0c;
};

struct CUnkEngineMatrix {
    float At(int p_row, int p_index) const { return m_rows[p_row][p_index]; }
    void Column(int p_index, CUnkEngineAxis& p_to) const
    {
        p_to.m_x = At(0, p_index);
        p_to.m_y = At(1, p_index);
        p_to.m_z = At(2, p_index);
    }

    float m_rows[4][4];
};

// What moves in the engine, as in body_refresh.cpp.
class CUnkEngineCore {
public:
    // The library's: adds p_axis * p_push * [0x40] to the vector at 0xa0, so it pushes along the axis.
    void Unk0x00443560(const CUnkEngineAxis& p_axis, float p_push);

    char m_unk0x00[0x20];
    float m_mass; // 0x20
    char m_unk0x24[0xc0 - 0x24];
    CUnkEngineAxis m_going; // 0xc0: how fast it goes
    char m_unk0xd0[0x110 - 0xd0];
    CUnkEngineMatrix m_matrix; // 0x110
};

struct CUnkTurningVehicle {
    float Speed() const { return m_speed; }
    float TopSpeed() const { return m_topSpeed; }
    float Direction() const { return m_direction; }

    char m_unk0x00[0x240];
    float m_speed;    // 0x240
    float m_topSpeed; // 0x244
    char m_unk0x248[0x564 - 0x248];
    // STRONGLY SUPPORTED that it is the brake: in the ski mode 0x00429af0 stores the value of the action "BRAKE" here and
    // gives 0 to the brake call 0x0050b950; outside it, it stores 0 here and that call gets the value (0 while 0x56c is set).
    float m_brake;     // 0x564
    float m_direction; // 0x568
};

struct CUnkTurningCar {
    char m_unk0x00[0x30];
    CUnkTurningVehicle* m_vehicle; // 0x30
    char m_unk0x34[0x15c - 0x34];
    float m_steering; // 0x15c
};

struct CUnkThreeFloats {
    float m_x;
    float m_y;
    float m_z;
};

class CUnkRevSound {
public:
    void Unk0x004295a0(int p_second, int p_third);

    char m_unk0x00[0x5c];
    CUnkEngineCore* m_core; // 0x5c
    char m_unk0x60[0x7c - 0x60];
    float m_drivePush; // 0x7c
    char m_unk0x80[0x90 - 0x80];
    float m_speedPart; // 0x90
    float m_steerPush; // 0x94
    char m_unk0x98[0x9c - 0x98];
    CUnkTurningCar* m_car; // 0x9c
    char m_unk0xa0[0x11c - 0xa0];
    CUnkThreeFloats m_axis; // 0x11c: a direction to the side of the car (car_turn_axes.cpp)
};

// The library's functions are empty here; only the calls to them count.
#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x00444e20
// CUnkEngineAxis::Unk0x00444e20

void CUnkEngineAxis::Unk0x00444e20()
{
}

// LIBRARY: KNIGHTRIDER 0x00443560
// CUnkEngineCore::Unk0x00443560

void CUnkEngineCore::Unk0x00443560(const CUnkEngineAxis& p_axis, float p_push)
{
}

// The factor 3.6 makes kilometres per hour of metres per second. With the brake on, the car is slowed down to a stop:
// against its speed, and below 5.5 by taking away what is left of the speed.
// FUNCTION: KNIGHTRIDER 0x004295a0
void CUnkRevSound::Unk0x004295a0(int p_second, int p_third)
{
    CUnkEngineAxis own;
    m_core->m_matrix.Column(1, own);
    CUnkEngineAxis axis(m_axis.m_x, m_axis.m_y, m_axis.m_z);
    axis.Unk0x00444e20();
    CUnkTurningVehicle* vehicle = m_car->m_vehicle;
    float steering = m_car->m_steering;
    float turn = Unk0x004cbad0(steering, -1.0f, 1.0f) * m_steerPush;
    // The order of this sum was found by searching.
    m_core->Unk0x00443560(axis,
        (-turn - (axis.m_x * m_core->m_going.m_x + axis.m_z * m_core->m_going.m_z + axis.m_y * m_core->m_going.m_y))
            * m_core->m_mass);

    float speed = vehicle->Speed() * 3.6f;
    float wanted = vehicle->m_direction;
    float direction = Unk0x004cbad0(wanted, -1.0f, 1.0f);
    if (vehicle->m_brake > 0.001f) {
        if (static_cast<float>(fabs(speed)) < 5.5f) {
            float against = -own.Dot(m_core->m_going);
            m_core->Unk0x00443560(own, against * m_core->m_mass);
            return;
        }
        direction = speed > 0.0f ? -1.0f : g_unk0x0060e420;
    }
    float limit = vehicle->m_topSpeed * m_speedPart;
    if (direction >= 0.0f) {
        if (speed > limit) {
            return;
        }
    }
    else if (limit * -0.3f > speed) {
        return;
    }
    if (direction != 0.0f) {
        m_core->Unk0x00443560(own, m_core->m_mass * m_drivePush * direction);
    }
}
#pragma auto_inline(on)

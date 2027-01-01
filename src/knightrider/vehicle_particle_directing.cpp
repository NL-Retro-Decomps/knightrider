// Steers a particle system of a vehicle: on or off, how strong, and which way. CVehicleParticleSystemAdapter,
// CParticleSystemDirector and CVehicleParticleSystemDirector are the game's names (from its RTTI); the others are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x;
    float m_y;
    float m_z;
};

// What a vehicle shows. Each row has one for every wheel. What a row stands for is LIKELY: it comes from the kind of effect
// that 0x00513cd0 uses it for.
struct CUnkDirectedGraphics {
    char m_unk0x00[0x1d5];
    bool m_unk0x1d5[4]; // LIKELY the wheel is in water
    bool m_unk0x1d9[4]; // LIKELY on a ground that gives dust
    bool m_unk0x1dd[4];
    bool m_unk0x1e1[4]; // LIKELY on grass
    bool m_unk0x1e5[4]; // LIKELY on tarmac
};

// The CUnkShownWheel of wheel_state_copying.cpp.
struct CUnkDirectedWheel {
    char m_unk0x00[0x38];
    float m_noise; // 0x38: half the slip, without its sign, and half a value of the axle; 0 below 0.15 (0x004ce370)
    char m_unk0x3c[0x40 - 0x3c];
};

struct CUnkDirectedVehicle {
    char m_unk0x00[0xd0];
    CUnkDirectedGraphics* m_graphics; // 0xd0
    char m_unk0xd4[0xe8 - 0xd4];
    bool m_turboOn; // 0xe8: LIKELY: it starts the sound of the turbo (0x0050eb50) and allows the "turbosparks" below
    char m_unk0xe9[0xf8 - 0xe9];
    CUnkDirectedWheel m_wheels[4]; // 0xf8
    char m_unk0x1f8[0x228 - 0x1f8]; // the place and the turn of the body (body_state_copying.cpp)
    CUnkTriple3 m_velocity;         // 0x228
};

class CUnk0x0050a740 {
public:
    float Unk0x0050a760(); // driver_states.cpp: the damage, as a part of 1 (LIKELY, as in submission_steps.cpp)
};

// Tells if a wheel touches the ground: it calls vtable+0x14 of the wheel, the IsTouching of wheel_forces.h. It is declared
// here as leaf_methods_one.cpp writes it, with an int, but only the low byte of the result counts.
struct CUnkScreenUser;
int Unk0x00513cb0(CUnkScreenUser* p_user, int p_part);

struct CUnkMovingThing;
float Unk0x00513fd0(const CUnkMovingThing* p_thing); // vector_small_helpers.cpp: the speed, 1 at 200 km/h

class CUnkFraction {
public:
    void Unk0x004e7b30(float p_value); // menu_sound_settings.cpp
};

class CUnkPositive {
public:
    void Unk0x004e7b70(float p_value); // tiny_methods2.cpp
};

class CUnkTwiceUser {
public:
    void Unk0x004e73d0(const CUnkTriple3& p_value); // small_vectors.cpp
};

struct CUnkDirectedParticles {
    char m_unk0x00[0x1d8];
    float m_unk0x1d8;
    char m_unk0x1dc[0x3e0 - 0x1dc];
    float m_strength[2]; // 0x3e0
};

struct CUnkDirectedProxy {
    char m_unk0x00[0x08];
    CUnkDirectedParticles* m_object; // 0x08
};

struct CUnkDirectedRef {
    CUnkDirectedParticles* Get() const { return !m_proxy ? 0 : m_proxy->m_object; }

    CUnkDirectedProxy* m_proxy; // 0x00
};

class CUnkSwitched {
public:
    void Unk0x0050a800(bool p_on); // leaf_methods_elements.cpp
};

class CUnkPusher {
public:
    void Unk0x00514080(const CUnkTriple3& p_direction, float p_strength); // small_vectors.cpp
};

class CVehicleParticleSystemAdapter {
public:
    void Switch(bool p_on) { reinterpret_cast<CUnkSwitched*>(this)->Unk0x0050a800(p_on); }
    void Push(const CUnkTriple3& p_direction, float p_strength)
    {
        reinterpret_cast<CUnkPusher*>(this)->Unk0x00514080(p_direction, p_strength);
    }

    char m_unk0x00[0x10];
    int m_kind; // 0x10, of effect_names.cpp
    char m_unk0x14[0x18 - 0x14];
    int m_wheel;              // 0x18
    CUnkDirectedRef m_system; // 0x1c
};

class CParticleSystemDirector : public CDaviRC {};

class CVehicleParticleSystemDirector : public CParticleSystemDirector {
public:
    CVehicleParticleSystemDirector(class CDaviObjectWithRefProp* p_object, void* p_adapter); // counted_pair_copies.cpp
    virtual void Unk0x00513cd0(int p_system, int p_step);

    CUnkDirectedVehicle* Vehicle() const
    {
        return m_object == 0 ? 0 : reinterpret_cast<CUnkDirectedVehicle*>(m_object->m_object);
    }

    CUnkDirectedProxy* m_object;              // 0x08
    CVehicleParticleSystemAdapter* m_adapter; // 0x0c
};

// Pushes the particles along with the vehicle, or switches the system off, as the kind of effect asks. Only the kinds 8 and
// 9 are also switched on here. The kinds are those of effect_names.cpp: 0 skidsmoke, 1 turbosparks, 2 watersplash, 3 grass,
// 4 tarmac, 5 dust, 6 damagesparks, 7 scratchsparks, 8 enginefire, 9 enginesmoke.
// The only caller found is the particle system (0x004e64d3), which gives itself and its step; neither is used here.
// FUNCTION: KNIGHTRIDER 0x00513cd0
void CVehicleParticleSystemDirector::Unk0x00513cd0(int p_system, int p_step)
{
    CUnkDirectedVehicle* vehicle = Vehicle();
    CUnkDirectedGraphics* graphics = vehicle->m_graphics;
    int kind = m_adapter->m_kind;
    if (kind == 0) {
        // The rows m_unk0x1d5, m_unk0x1d9, m_unk0x1e1 and m_unk0x1dd of the graphics, at this wheel. Found by trying: the
        // original adds the number of the wheel once, and tests the last row apart from the others.
        const char* rows = m_adapter->m_wheel + reinterpret_cast<const char*>(graphics);
        if (rows[0x1d5] || rows[0x1d9] || rows[0x1e1]) {
            m_adapter->Switch(false);
        }
        else if (rows[0x1dd]) {
            m_adapter->Push(vehicle->m_velocity, 5.0f);
        }
        else {
            m_adapter->Switch(false);
        }
    }
    else if (kind == 1) {
        if (vehicle->m_turboOn) {
            m_adapter->Push(vehicle->m_velocity, 10.0f);
        }
        else {
            m_adapter->Switch(false);
        }
    }
    else if (kind == 2) {
        if (graphics->m_unk0x1d5[m_adapter->m_wheel]) {
            m_adapter->Push(vehicle->m_velocity, 5.0f);
        }
        else {
            m_adapter->Switch(false);
        }
    }
    else if (kind == 5 || kind == 4 || kind == 3) {
        int wheel = m_adapter->m_wheel;
        bool on;
        bool needsNoise = false;
        // Found by trying: the original still counts down for 5, so 5 and the rest are written apart.
        switch (kind) {
        case 3:
            on = graphics->m_unk0x1e1[wheel];
            break;
        case 4:
            on = graphics->m_unk0x1e5[wheel];
            needsNoise = true;
            break;
        case 5:
            on = graphics->m_unk0x1d9[wheel] && !graphics->m_unk0x1d5[wheel];
            break;
        default:
            on = graphics->m_unk0x1d9[wheel] && !graphics->m_unk0x1d5[wheel];
            break;
        }
        // From here on the original sets the strength and pushes even when it then switches the system off.
        if (on) {
            if (!static_cast<char>(Unk0x00513cb0(reinterpret_cast<CUnkScreenUser*>(vehicle), wheel))) {
                on = false;
            }
            float speed = Unk0x00513fd0(reinterpret_cast<const CUnkMovingThing*>(vehicle));
            bool noisy = vehicle->m_wheels[wheel].m_noise > 0.2f;
            if (speed < 0.1f) {
                if (!noisy) {
                    on = false;
                }
            }
            else if (needsNoise && !noisy) {
                on = false;
            }
            float strength = speed * 4.0f;
            if (noisy) {
                strength += 0.25f;
            }
            // Found by trying: with the product in a statement of its own it stays in the floating-point unit.
            if ((strength *= strength) > g_unk0x0060e420) {
                strength = 1.0f;
            }
            reinterpret_cast<CUnkFraction*>(m_adapter->m_system.Get()->m_strength)->Unk0x004e7b30(strength);
            reinterpret_cast<CUnkPositive*>(m_adapter->m_system.Get()->m_strength)->Unk0x004e7b70(strength);
            m_adapter->Push(vehicle->m_velocity, speed * 5.0f);
        }
        if (!on) {
            m_adapter->Switch(false);
        }
    }
    else if (kind == 6 || kind == 7) {
        m_adapter->Push(vehicle->m_velocity, 3.5f);
    }
    else if (kind == 8 || kind == 9) {
        m_adapter->Push(vehicle->m_velocity, 10.0f);
        if (reinterpret_cast<CUnk0x0050a740*>(vehicle)->Unk0x0050a760() < 0.5f) {
            m_adapter->Switch(false);
        }
        else {
            m_adapter->Switch(true);
            float part = (reinterpret_cast<CUnk0x0050a740*>(vehicle)->Unk0x0050a760() - 0.5f) * 2.0f;
            m_adapter->m_system.m_proxy->m_object->m_unk0x1d8 = part * 1.25f + 0.75f;
            if (m_adapter->m_kind == 9) {
                float rest = g_unk0x0060e420 - part;
                reinterpret_cast<CUnkTwiceUser*>(m_adapter->m_system.m_proxy->m_object)
                    ->Unk0x004e73d0(CUnkTriple3(rest, rest, rest));
            }
        }
    }
}

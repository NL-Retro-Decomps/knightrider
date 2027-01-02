// The braking with anti-lock: the strategy is CABSBrakingStrategy (from its RTTI) and likely this is its step; the
// names here are ours.

float Unk0x004cbad0(float p_value, float p_low, float p_high); // mission_compiler.cpp

extern const float g_unk0x00614928; // nothing
extern const float g_unk0x0061492c; // all

struct CUnkTyres {
    char m_unk0x00[0x14];
    char* m_data; // 0x14
};

struct CUnkDrivenCar {
    char m_unk0x00[0xc4];
    CUnkTyres* m_tyres; // 0xc4
};

struct CUnkDrivenHolder {
    char m_unk0x00[8];
    CUnkDrivenCar* m_car; // 0x08
};

// A brake value that is read through a function: the original copies it through the floating-point unit.
struct CUnkBrakeValue {
    CUnkBrakeValue(float p_value) : m_value(p_value) {}
    operator float() const { return m_value; }

    float m_value;
};

// The controller: CVehicleControllerStrategy of vehicle_controller_strategy.h.
struct CUnkBrakingController {
    char m_unk0x00[0x14];
    CUnkBrakeValue m_brake; // 0x14
    char m_unk0x18[0x10];
    CUnkDrivenHolder* m_holder; // 0x28
    char m_unk0x2c[0x1c];
    float m_brakes[4]; // 0x48
};

class CUnkAntiLock {
public:
    void Unk0x004fb7e0(int p_unk);

    char m_unk0x00[8];
    CUnkBrakingController* m_controller; // 0x08
    char m_unk0x0c;
    bool m_active; // 0x0d
};

// FUNCTION: KNIGHTRIDER 0x004fb7e0
void CUnkAntiLock::Unk0x004fb7e0(int p_unk)
{
    m_active = false;
    float brake = m_controller->m_brake;
    if (brake > 0.0f) {
        float least = brake * 0.2f;
        for (int i = 0; i < 4; i++) {
            CUnkBrakingController* controller = m_controller;
            float slip = *reinterpret_cast<float*>(controller->m_holder->m_car->m_tyres->m_data + 0x1e0 + i * 4);
            if (slip < 0.0f) {
                m_active = true;
                brake *= slip + 1.0f;
                if (brake < least) {
                    brake = least;
                }
                if (brake > 1.0f) {
                    brake = 1.0f;
                }
                controller->m_brakes[i] = Unk0x004cbad0(CUnkBrakeValue(brake), g_unk0x00614928, g_unk0x0061492c);
            }
        }
    }
    else {
        for (int i = 0; i < 4; i++) {
            CUnkBrakingController* controller = m_controller;
            controller->m_brakes[i] = Unk0x004cbad0(CUnkBrakeValue(brake), g_unk0x00614928, g_unk0x0061492c);
        }
    }
}

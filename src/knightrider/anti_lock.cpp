// The braking with anti-lock: the strategy is CABSBrakingStrategy (from its RTTI) and likely this is its step; the
// names here are ours.

float Unk0x004cbad0(float p_value, float p_low, float p_high); // mission_compiler.cpp

extern const float g_unk0x0060e420; // one
extern const float g_unk0x00614928; // nothing
extern const float g_unk0x0061492c; // all

struct CUnkTyre {
    char m_unk0x00[0x198];
    float m_slip[4]; // 0x198
};

struct CUnkTyres {
    char m_unk0x00[0x14];
    char* m_data; // 0x14
};

struct CUnkWheelBody {
    char m_unk0x00[0xc4];
    CUnkTyres* m_tyres; // 0xc4
};

struct CUnkWheelOwner {
    char m_unk0x00[8];
    CUnkWheelBody* m_body; // 0x08
};

struct CUnkBrakedCar {
    char m_unk0x00[0x14];
    float m_pedal; // 0x14
    char m_unk0x18[0x10];
    CUnkWheelOwner* m_wheels; // 0x28
    char m_unk0x2c[0x1c];
    float m_brakes[4]; // 0x48
};

class CUnkAntiLock {
public:
    void Unk0x004fb7e0(int p_unk);

    char m_unk0x00[8];
    CUnkBrakedCar* m_car; // 0x08
    char m_unk0x0c;
    bool m_active; // 0x0d
};

// FUNCTION: KNIGHTRIDER 0x004fb7e0
void CUnkAntiLock::Unk0x004fb7e0(int p_unk)
{
    m_active = false;
    float brake = m_car->m_pedal;
    if (brake > 0.0f) {
        float least = brake * 0.2f;
        for (int i = 0; i < 4; i++) {
            CUnkBrakedCar* car = m_car;
            float slip = *reinterpret_cast<float*>(car->m_wheels->m_body->m_tyres->m_data + 0x1e0 + i * 4);
            if (slip < 0.0f) {
                m_active = true;
                brake *= slip + g_unk0x0060e420;
                if (brake < least) {
                    brake = least;
                }
                if (brake > g_unk0x0060e420) {
                    brake = 1.0f;
                }
                car->m_brakes[i] = Unk0x004cbad0(brake, g_unk0x00614928, g_unk0x0061492c);
            }
        }
    }
    else {
        for (int i = 0; i < 4; i++) {
            m_car->m_brakes[i] = Unk0x004cbad0(brake, g_unk0x00614928, g_unk0x0061492c);
        }
    }
}

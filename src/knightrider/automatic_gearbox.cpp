// How the automatic gearbox picks its gear and, when a car is too fast for it, holds the throttle back.
// CAutomaticGearboxStrategy and CGearboxStrategy are the game's names (from its RTTI); members and the other
// names are ours.

extern const float g_unk0x00613b5c; // -1.0f
extern const float g_unk0x0060f610; // 0.2777778f, from km/h to m/s

// A shift that is busy for a while (leaf_methods_nine.cpp).
class CUnkSlide {
public:
    bool Unk0x004ff740(float p_step);

    void Start(float p_length)
    {
        m_length = p_length;
        m_time = g_unk0x00613b5c;
        m_fraction = 1.0f;
        m_changed = true;
    }

    float m_length;   // 0x00
    float m_time;     // 0x04
    float m_fraction; // 0x08
    bool m_changed;   // 0x0c
};

struct CUnkEngineData {
    char m_unk0x00[0x128];
    float m_topSpeed; // 0x128
    char m_unk0x12c[0x164 - 0x12c];
    float m_shiftUp;   // 0x164
    float m_shiftDown; // 0x168
    int m_gears;       // 0x16c
};

struct CUnkEngineHolder {
    char m_unk0x00[0x14];
    CUnkEngineData* m_data; // 0x14
};

struct CUnkDrivenCar {
    char m_unk0x00[0xc4];
    CUnkEngineHolder* m_engine; // 0xc4
    char m_unk0xc8[0x240 - 0xc8];
    float m_speed;       // 0x240
    float m_speedWanted; // 0x244
    char m_unk0x248[0x24c - 0x248];
    float m_revs; // 0x24c
};

struct CUnkDriveTrain {
    char m_unk0x00[0x08];
    CUnkDrivenCar* m_car; // 0x08
};

class CUnkGearBox {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void SetThrottle(float p_throttle); // vtable+0x10
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void SetGear(int p_gear); // vtable+0x20

    char m_unk0x04[0x10 - 4];
    float m_maxThrottle; // 0x10
    char m_unk0x14[0x20 - 0x14];
    int m_gear;                // 0x20
    char m_unk0x24[0x28 - 0x24];
    CUnkDriveTrain* m_train; // 0x28
};

class CGearboxStrategy {
public:
    virtual ~CGearboxStrategy();

    int m_unk0x04;
    CUnkGearBox* m_box; // 0x08
};

class CAutomaticGearboxStrategy : public CGearboxStrategy {
public:
    void Unk0x004ff550(const float* p_time);

    bool m_unk0x0c;
    CUnkSlide m_shift; // 0x10
};

// FUNCTION: KNIGHTRIDER 0x004ff550
void CAutomaticGearboxStrategy::Unk0x004ff550(const float* p_time)
{
    CUnkDrivenCar* car = m_box->m_train->m_car;
    float revs = car->m_revs;
    int gear = static_cast<float>(m_box->m_gear);
    int maxThrottle = m_box->m_maxThrottle;
    CUnkEngineData* data = car->m_engine->m_data;
    float shiftUp = data->m_shiftUp - 200.0f;
    int gears = data->m_gears;
    float shiftDown = data->m_shiftDown;
    float topSpeed = data->m_topSpeed;
    topSpeed *= g_unk0x0060f610;
    if (gear >= 2) {
        float wanted = car->m_speedWanted;
        wanted *= g_unk0x0060f610;
        if (car->m_speed > wanted - 3.0f) {
            float throttle = (wanted - car->m_speed) / 3.0f * maxThrottle;
            if (throttle < 0.0f) {
                throttle = 0.0f;
            }
            m_box->SetThrottle(throttle);
        }
        if (revs > shiftUp) {
            if (gear < gears - 1) {
                if (!m_shift.Unk0x004ff740(*p_time)) {
                    gear++;
                    m_shift.Start(0.75f);
                }
            }
            else {
                m_box->SetThrottle(0.0f);
            }
        }
        else if (revs < shiftDown) {
            if (!m_shift.Unk0x004ff740(*p_time) && gear > 2) {
                gear--;
                m_shift.Start(0.75f);
            }
        }
        m_box->SetGear(gear);
    }
    else if (gear == 0) {
        if (car->m_speed > topSpeed + 3.0f) {
            float throttle = -(topSpeed - car->m_speed) / 3.0f * maxThrottle;
            if (throttle < 0.0f) {
                throttle = 0.0f;
            }
            m_box->SetThrottle(throttle);
        }
    }
}

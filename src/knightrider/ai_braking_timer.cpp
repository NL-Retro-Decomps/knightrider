// How long an AI driver keeps doing something. CAIVehicleDriver is the game's name (from its RTTI); the other names
// are ours.

extern const float g_unk0x00613b5c; // -1.0

class CHumanVehicleDriver {
public:
    void Unk0x0050ddf0(int p_step); // list_makers_and_dispatch.cpp
};

class CUnkDriverSound {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void Unk0x0c(int p_unk);

    char m_unk0x04[0x2c - 4];
    bool m_on; // 0x2c
};

struct CUnkDriverCar {
    char m_unk0x00[0x14];
    CUnkDriverSound* m_sound; // 0x14
};

struct CUnkDriverBody {
    char m_unk0x00[0xc4];
    CUnkDriverCar* m_car; // 0xc4
};

struct CUnkDriverOwner {
    char m_unk0x00[8];
    CUnkDriverBody* m_body; // 0x08
};

struct CUnkDriverStep {
    float m_now; // 0x00
};

class CAIVehicleDriver {
public:
    void Unk0x0051a5a0(const CUnkDriverStep* p_step);

    char m_unk0x00[0xdc];
    CUnkDriverOwner* m_owner; // 0xdc
    char m_unk0xe0[0x154 - 0xe0];
    float m_length; // 0x154
    float m_end;    // 0x158
    float m_left;   // 0x15c
    bool m_done;    // 0x160
};

// FUNCTION: KNIGHTRIDER 0x0051a5a0
void CAIVehicleDriver::Unk0x0051a5a0(const CUnkDriverStep* p_step)
{
    CUnkDriverSound* sound = m_owner->m_body->m_car->m_sound;
    if (!sound->m_on) {
        sound->Unk0x0c(1);
    }
    float now = p_step->m_now;
    bool done = true;
    if (m_length != g_unk0x00613b5c) {
        if (m_end == g_unk0x00613b5c) {
            m_end = now + m_length;
            m_left = 1.0f;
        }
        else if (now > m_end) {
            m_left = 0.0f;
            done = false;
        }
        else if (m_length > 0.0f) {
            m_left = (m_end - now) / m_length;
        }
        else {
            m_left = 0.0f;
        }
    }
    m_done = done;
    reinterpret_cast<CHumanVehicleDriver*>(this)->Unk0x0050ddf0(reinterpret_cast<int>(p_step));
}

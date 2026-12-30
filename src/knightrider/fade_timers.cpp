// Two objects that count a fade down against the time. The class names CFormSplash and CAIVehicleDriverOpponent
// are the game's (from its RTTI); members and the other names are ours.

extern const float g_unk0x00613b5c; // -1: no time

struct CUnkClock {
    float m_now;
};

struct CUnkFadeTimer {
    // Sets the share that is left, and says whether the fade still runs.
    __forceinline bool Update(const CUnkClock& p_now)
    {
        CUnkClock now = p_now;
        bool running = true;
        if (m_duration != g_unk0x00613b5c) {
            if (m_end == g_unk0x00613b5c) {
                m_end = now.m_now + m_duration;
                m_share = 1.0f;
            }
            else if (now.m_now > m_end) {
                m_share = 0.0f;
                running = false;
            }
            else if (m_duration > 0.0f) {
                m_share = (m_end - now.m_now) / m_duration;
            }
            else {
                m_share = 0.0f;
            }
        }
        m_running = running;
        return running;
    }

    float m_duration; // 0x00
    float m_end;      // 0x04
    float m_share;    // 0x08
    bool m_running;   // 0x0c
};

class CUnk0x00546f50 {
public:
    void Unk0x0053df70(int p_unk); // small_families.cpp
};

class CUnk0x0054a450 {
public:
    void Unk0x0054a450(int p_unk); // method_forwards2.cpp
};

class CUnk0x0054a4d0 {
public:
    void Unk0x0054a4d0(int p_value); // twin_copies.cpp
};

class CUnk0x0054a530 {
public:
    void Unk0x0054a530(int p_value); // twin_copies.cpp
};

class CUnk0x0054a5d0 {
public:
    void Unk0x0054a5d0(int p_value);
};

class CFormSplash {
public:
    void Unk0x0054a0e0(const float* p_now);

    char m_unk0x00[0x2f4];
    CUnkFadeTimer m_fade; // 0x2f4
    char m_unk0x304;
    bool m_held;  // 0x305
    int m_stage;  // 0x308
};

// FUNCTION: KNIGHTRIDER 0x0054a0e0
void CFormSplash::Unk0x0054a0e0(const float* p_now)
{
    int now = reinterpret_cast<int>(p_now);
    reinterpret_cast<CUnk0x00546f50*>(this)->Unk0x0053df70(now);
    if (!m_held) {
        m_fade.Update(*reinterpret_cast<const CUnkClock*>(p_now));
        switch (m_stage) {
        case 0:
            reinterpret_cast<CUnk0x0054a450*>(this)->Unk0x0054a450(now);
            break;
        case 2:
            reinterpret_cast<CUnk0x0054a530*>(this)->Unk0x0054a530(now);
            break;
        case 1:
            reinterpret_cast<CUnk0x0054a4d0*>(this)->Unk0x0054a4d0(now);
            break;
        case 3:
            reinterpret_cast<CUnk0x0054a5d0*>(this)->Unk0x0054a5d0(now);
            break;
        }
    }
}

class CUnk0x0051e640 {
public:
    void Unk0x0051e640(void* p_unk); // small_leaves2.cpp
};

class CUnkDriverVehicle {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5c();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6c();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void Flash(int p_unk0, int p_unk1, int p_unk2); // 0x7c
};

struct CUnkDriverSeat {
    char m_unk0x00[0x08];
    CUnkDriverVehicle* m_vehicle; // 0x08
};

class CAIVehicleDriverOpponent {
public:
    void Unk0x00527720(const float* p_now);

    char m_unk0x00[0xc4];
    float m_limit; // 0xc4
    char m_unk0xc8[0xdc - 0xc8];
    CUnkDriverSeat* m_seat; // 0xdc
    char m_unk0xe0[0xf4 - 0xe0];
    float m_damage; // 0xf4
    char m_unk0xf8[0x1b8 - 0xf8];
    CUnkFadeTimer m_fade; // 0x1b8
};

// FUNCTION: KNIGHTRIDER 0x00527720
void CAIVehicleDriverOpponent::Unk0x00527720(const float* p_now)
{
    bool running = m_fade.Update(*reinterpret_cast<const CUnkClock*>(p_now));
    if (m_damage > m_limit) {
        if (!running) {
            m_fade.m_duration = 0.4f;
            m_fade.m_end = g_unk0x00613b5c;
            m_fade.m_share = 1.0f;
            m_fade.m_running = true;
            m_seat->m_vehicle->Flash(-1, 1, 1);
        }
    }
    else if (!running) {
        reinterpret_cast<CUnk0x0051e640*>(this)->Unk0x0051e640(const_cast<float*>(p_now));
    }
}

// The fade of the window with the legal text. CAppLegalTextWindow is the game's name (from its RTTI); the rest
// is ours.

extern const float g_unk0x00613b5c; // -1, in form_constants.cpp

class CAppMenuWindowInGame {
public:
    void Unk0x004a5d60(void* p_unk); // object_factories.cpp
};

class CAppLegalTextWindow {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4c();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5c();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6c();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7c();
    virtual void V80(); virtual void V84(); virtual void V88();
    virtual void V8c(int p_unk);

    void Unk0x00419730(const float* p_time);

    char m_unk0x04[0x2ac - 0x04];
    int m_state;    // 0x2ac
    float m_length; // 0x2b0
    float m_end;    // 0x2b4
    float m_part;   // 0x2b8
    bool m_running; // 0x2bc
};

// FUNCTION: KNIGHTRIDER 0x00419730
void CAppLegalTextWindow::Unk0x00419730(const float* p_time)
{
    reinterpret_cast<CAppMenuWindowInGame*>(this)->Unk0x004a5d60(const_cast<float*>(p_time));
    float time = *p_time;
    bool running = true;
    if (m_length != g_unk0x00613b5c) {
        if (m_end == g_unk0x00613b5c) {
            m_end = time + m_length;
            m_part = 1.0f;
        }
        else if (time > m_end) {
            m_part = 0;
            running = false;
        }
        else if (m_length > 0) {
            m_part = (m_end - time) / m_length;
        }
        else {
            m_part = 0;
        }
    }
    m_running = running;
    if (!running) {
        V8c(0);
        m_state = 5;
    }
}

// What the fading effect below shows.
class CUnkFadeShown {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Unk0x60(float p_time, bool p_on);
};

// The same fade as above, on an object that runs while it is switched on.
class CUnkFadingShown {
public:
    void Unk0x0052d840(float p_time);

    char m_unk0x00[0x98];
    CUnkFadeShown* m_shown; // 0x98
    char m_unk0x9c[0xd0 - 0x9c];
    bool m_on;       // 0xd0
    bool m_fading;   // 0xd1
    float m_length;  // 0xd4
    float m_end;     // 0xd8
    float m_part;    // 0xdc
    bool m_running;  // 0xe0
};

// FUNCTION: KNIGHTRIDER 0x0052d840
void CUnkFadingShown::Unk0x0052d840(float p_time)
{
    if (m_on) {
        if (m_fading) {
            float time = p_time;
            bool running = true;
            if (m_length != g_unk0x00613b5c) {
                if (m_end == g_unk0x00613b5c) {
                    m_end = time + m_length;
                    m_part = 1.0f;
                }
                else if (time > m_end) {
                    m_part = 0;
                    running = false;
                }
                else if (m_length > 0) {
                    m_part = (m_end - time) / m_length;
                }
                else {
                    m_part = 0;
                }
            }
            m_running = running;
            if (!running) {
                float none = g_unk0x00613b5c;
                m_length = none;
                m_end = g_unk0x00613b5c;
                m_part = 1.0f;
                m_running = true;
                m_on = false;
                m_fading = false;
            }
        }
        m_shown->Unk0x60(p_time, true);
    }
}

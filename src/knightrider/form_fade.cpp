// The fading of a form. The names are ours.

// -1, a duration that never runs out. The other files that use it only declare it.
extern const float g_unk0x00613b5c;

// What the form is built on, for the one function of it that is called here.
class CUnk0x00546f50 {
public:
    virtual void V000();
    virtual void V004();
    virtual void V008();
    virtual void V00c();
    virtual void V010();
    virtual void V014();
    virtual void V018();
    virtual void V01c();
    virtual void V020();
    virtual void V024();
    virtual void V028();
    virtual void V02c();
    virtual void V030();
    virtual void V034();
    virtual void V038();
    virtual void V03c();
    virtual void V040();
    virtual void V044();
    virtual void V048();
    virtual void V04c();
    virtual void V050();
    virtual void V054();
    virtual void V058();
    virtual void V05c();
    virtual void V060();
    virtual void V064();
    virtual void V068();
    virtual void V06c();
    virtual void V070();
    virtual void V074();
    virtual void V078();
    virtual void V07c();
    virtual void V080();
    virtual void V084();
    virtual void V088();
    virtual void V08c();
    virtual void V090();
    virtual void V094();
    virtual void V098();
    virtual void V09c();
    virtual void V0a0();
    virtual void V0a4();
    virtual void V0a8();
    virtual void V0ac();
    virtual void V0b0();
    virtual void V0b4();
    virtual void Unk0xb8();
    virtual void V0bc();
    virtual void V0c0();
    virtual void V0c4();
    virtual void V0c8();
    virtual void V0cc();
    virtual void V0d0();
    virtual void V0d4();
    virtual void V0d8();
    virtual void V0dc();
    virtual void V0e0();
    virtual void V0e4();
    virtual void V0e8();
    virtual void V0ec();
    virtual void V0f0();
    virtual void V0f4();
    virtual void V0f8();
    virtual void V0fc();
    virtual void V100();
    virtual void V104();
    virtual void V108();
    virtual float Unk0x10c();

    void Unk0x0053df70(int p_unk); // small_families.cpp

    char m_unk0x04[0x458];
};

// A time that runs out, and how much of it is left, from one down to nothing. A duration of -1 never does.
struct CUnkFade {
    bool Update(float p_time)
    {
        bool running = true;
        if (m_duration != g_unk0x00613b5c) {
            if (m_end == g_unk0x00613b5c) {
                m_alpha = 1.0f;
                m_end = p_time + m_duration;
            }
            else if (p_time > m_end) {
                m_alpha = 0.0f;
                running = false;
            }
            else if (m_duration > 0.0f) {
                m_alpha = (m_end - p_time) / m_duration;
            }
            else {
                m_alpha = 0.0f;
            }
        }
        return m_running = running;
    }
    void Start(float p_duration)
    {
        m_duration = p_duration;
        m_end = g_unk0x00613b5c;
        m_alpha = 1.0f;
        m_running = true;
    }

    float m_duration; // 0x00
    float m_end;      // 0x04
    float m_alpha;    // 0x08
    bool m_running;   // 0x0c
};

class CUnkFadingForm : public CUnk0x00546f50 {
public:
    void Unk0x00545c80(float* p_time);

    CUnkFade m_fade; // 0x45c
};

// FUNCTION: KNIGHTRIDER 0x00545c80
void CUnkFadingForm::Unk0x00545c80(float* p_time)
{
    Unk0x0053df70(reinterpret_cast<int>(p_time));
    if (m_fade.m_duration != g_unk0x00613b5c) {
        if (!m_fade.Update(*p_time)) {
            if (Unk0x10c() < 0.0f) {
                m_fade.Start(g_unk0x00613b5c);
            }
            else {
                m_fade.Start(Unk0x10c());
            }
            Unk0xb8();
        }
    }
}

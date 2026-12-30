// How a skid mark fades away. CDaviGameObjectSkidMark is the game's name (from its RTTI); members and the other
// names are ours.

extern const float g_unk0x00613b5c; // -1.0f
extern const float g_unk0x0060e420; // 1.0f

class CUnkMarker {
public:
    void Unk0x005012a0(); // sibling_shapes.cpp
};

class CUnkResetUser {
public:
    void Unk0x00501310(bool p_unk); // twin_copies.cpp
};

class CUnk0x00501550 {
public:
    void Unk0x00501550(); // leaf_methods_forms.cpp
};

// A countdown, as in sibling_shapes.cpp: the time to run, when it ends and what is left of it.
struct CUnkFadeCountdown {
    float m_time;     // 0x00
    float m_previous; // 0x04
    float m_speed;    // 0x08
    bool m_running;   // 0x0c

    __forceinline bool Step(float p_now)
    {
        bool running = true;
        if (m_time != g_unk0x00613b5c) {
            if (m_previous == g_unk0x00613b5c) {
                m_previous = p_now + m_time;
                m_speed = 1.0f;
            }
            else if (p_now > m_previous) {
                m_speed = 0.0f;
                running = false;
            }
            else if (m_time > 0.0f) {
                m_speed = (m_previous - p_now) / m_time;
            }
            else {
                m_speed = 0.0f;
            }
        }
        m_running = running;
        return running;
    }
};

struct CUnkMarkColor {
    float m_red;
    float m_green;
    float m_blue;
    float m_alpha;
};

struct CUnkMarkData {
    char m_unk0x00[0x24];
    CUnkMarkColor* m_colors; // 0x24
    char m_unk0x28[0x2e - 0x28];
    unsigned short m_changed; // 0x2e
};

struct CUnkMarkHolder {
    char m_unk0x00[0xe8];
    CUnkMarkData* m_data; // 0xe8
};

class CDaviGameObjectSkidMark {
public:
    void Unk0x00501340(const float* p_time);

    void Remove()
    {
        reinterpret_cast<CUnk0x00501550*>(this)->Unk0x00501550();
        reinterpret_cast<CUnkResetUser*>(this)->Unk0x00501310(false);
    }

    char m_unk0x00[0xc4];
    CUnkMarkHolder* m_holder; // 0xc4
    char m_unk0xc8[0xcc - 0xc8];
    int m_colorCount;          // 0xcc
    CUnkFadeCountdown m_fade;  // 0xd0
    char m_unk0xe0[0xf0 - 0xe0];
    float m_laid; // 0xf0
};

// FUNCTION: KNIGHTRIDER 0x00501340
void CDaviGameObjectSkidMark::Unk0x00501340(const float* p_time)
{
    if (m_fade.m_time != g_unk0x00613b5c) {
        float before = m_fade.m_speed;
        if (!m_fade.Step(*p_time)) {
            Remove();
            return;
        }
        float left = m_fade.m_speed;
        if (left < 0.7f) {
            CUnkMarkColor* colors = m_holder->m_data->m_colors;
            float scale;
            if (before < 0.01f || left < 0.01f) {
                scale = 0.0f;
            }
            else if (before > 0.7f) {
                scale = left * 1.4285715f;
            }
            else {
                scale = g_unk0x0060e420 / (before * 1.4285715f) * (left * 1.4285715f);
            }
            for (int i = 0; i < m_colorCount; i++) {
                colors[i].m_alpha *= scale;
            }
            m_holder->m_data->m_changed = 0xffff;
            if (scale < 0.01f) {
                reinterpret_cast<CUnk0x00501550*>(this)->Unk0x00501550();
            }
        }
    }
    else if (m_laid != -1.0f && *p_time - m_laid > 0.1f) {
        reinterpret_cast<CUnkMarker*>(this)->Unk0x005012a0();
    }
    reinterpret_cast<CUnkResetUser*>(this)->Unk0x00501310(false);
}

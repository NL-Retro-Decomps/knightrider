// A sound in the world is started and stopped by how far away it is, and a lighting property keeps its sounds
// going. CVoice3d and CDaviGameObjectLightingProperty are the game's names; the other names are ours.

extern "C" __declspec(dllimport) int __stdcall AIL_3D_sample_status(void* p_sample);

class CUnkCornerWatcher {
public:
    float Unk0x004d8420(); // corner_direction.cpp
};

class CVoice3d {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void Start(bool p_loop);
    virtual void v10();
    virtual void Stop();

    void Unk0x004d8500(int p_unk);

    float Distance() { return reinterpret_cast<CUnkCornerWatcher*>(this)->Unk0x004d8420(); }

    char m_unk0x04[0x0c - 4];
    bool m_on;   // 0x0c
    bool m_loop; // 0x0d
    char m_unk0x0e[0x1c - 0x0e];
    void* m_sample; // 0x1c
    char m_unk0x20[0x54 - 0x20];
    float m_reach;    // 0x54
    float m_distance; // 0x58
};

// FUNCTION: KNIGHTRIDER 0x004d8500
void CVoice3d::Unk0x004d8500(int p_unk)
{
    bool on = m_on;
    if (on) {
        if (m_sample && AIL_3D_sample_status(m_sample) == 4) {
            m_distance = Distance();
            if (m_distance > m_reach) {
                Stop();
            }
            else if (!m_loop && m_sample && AIL_3D_sample_status(m_sample) != 4) {
                Stop();
            }
        }
        else {
            m_distance = Distance();
            if (m_loop && m_distance <= m_reach) {
                Start(m_loop);
            }
            else if (!m_loop) {
                Stop();
            }
        }
    }
    else {
        m_distance = -1.0f;
    }
}

class CUnkTwoVoices {
public:
    void Unk0x004ba8c0(void* p_sound, float p_passed); // voices_updating.cpp
};

#pragma auto_inline(off)

class CUnkHeardShape {
public:
    bool Unk0x00602aa0(void* p_listener);
};

class CUnkLit {
public:
    void Unk0x00578ab0(void* p_listener);
};

struct CUnkLitSound {
    char m_unk0x00[0x0c];
    CUnkLit* m_lit; // 0x0c
    char m_unk0x10[4];
    bool m_on; // 0x14
};

union CUnkLitItem {
    CUnkHeardShape* m_shape;
    CUnkLitSound* m_sound;
};

struct CUnkLitNode {
    CUnkLitItem m_item;  // 0x00
    CUnkLitNode* m_next; // 0x04
};

class CUnkLitMaker {
public:
    void Unk0x00605e20(void* p_listener, float p_level);

    char m_unk0x00[0x10];
    CUnkLitNode m_sounds; // 0x10
    char m_unk0x18[0x24 - 0x18];
    CUnkLit* m_lits[9]; // 0x24, the first is not used
    int m_flags;        // 0x48
};

struct CUnkLitSoundData {
    char m_unk0x00[0x0c];
    void* m_data; // 0x0c
};

struct CUnkLitFrame {
    int m_unk0x00;
    float m_passed;           // 0x04
    CUnkLitSoundData* m_data; // 0x08

    float Passed() const { return m_passed; }
};

class CDaviGameObjectLightingProperty {
public:
    void Unk0x004ba790(CUnkLitFrame* p_frame);

    char m_unk0x00[0x0c];
    CUnkLitMaker* m_maker; // 0x0c
    void* m_listener;      // 0x10
    char m_unk0x14[0x34 - 0x14];
    bool m_on;    // 0x34
    bool m_shown; // 0x35
    char m_unk0x36[2];
    float m_level; // 0x38
};

// FUNCTION: KNIGHTRIDER 0x004ba790
void CDaviGameObjectLightingProperty::Unk0x004ba790(CUnkLitFrame* p_frame)
{
    if (m_shown && m_on) {
        m_maker->Unk0x00605e20(m_listener, m_level);
        CUnkLitNode* node = &m_maker->m_sounds;
        if (node->m_next || node->m_item.m_shape) {
            for (; node; node = node->m_next) {
                if (node->m_item.m_shape->Unk0x00602aa0(m_listener) && node->m_item.m_sound->m_on) {
                    node->m_item.m_sound->m_lit->Unk0x00578ab0(m_listener);
                }
            }
        }
    }
    reinterpret_cast<CUnkTwoVoices*>(this)->Unk0x004ba8c0(p_frame->m_data->m_data, p_frame->Passed());
}

extern const float g_unk0x0060e3cc;

struct CUnkHeardPoint {
    float m_x;
    float m_y;
    float m_z;

    CUnkHeardPoint() {}
    CUnkHeardPoint(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}
    CUnkHeardPoint operator-(const CUnkHeardPoint& p_other) const
    {
        return CUnkHeardPoint(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    float SquaredLength() const { return m_x * m_x + m_y * m_y + m_z * m_z; }
};

struct CUnkHeardNode {
    char m_unk0x00[0x28];
    float m_radius; // 0x28
    char m_unk0x2c[0x84 - 0x2c];
    CUnkHeardPoint m_place; // 0x84
};

struct CUnkHeardReach {
    char m_unk0x00[8];
    float m_radius;        // 0x08
    CUnkHeardNode* m_node; // 0x0c
};

// Whether two spheres touch; a radius of nothing is heard everywhere.
// Does not match yet: the original keeps the difference in memory and not on the floating-point stack.
// FUNCTION: KNIGHTRIDER 0x00602aa0
bool CUnkHeardShape::Unk0x00602aa0(void* p_listener)
{
    const CUnkHeardReach* reach = reinterpret_cast<const CUnkHeardReach*>(this);
    if (reach->m_radius == 0.0f) {
        return true;
    }
    const CUnkHeardNode* listener = static_cast<const CUnkHeardNode*>(p_listener);
    float radius = listener->m_radius + reach->m_radius;
    CUnkHeardPoint away = listener->m_place - reach->m_node->m_place;
    if (radius * radius > away.SquaredLength()) {
        return true;
    }
    return false;
}

// Only its name is needed here.
// STUB: KNIGHTRIDER 0x00578ab0
void CUnkLit::Unk0x00578ab0(void* p_listener)
{
}

// FUNCTION: KNIGHTRIDER 0x00605e20
void CUnkLitMaker::Unk0x00605e20(void* p_listener, float p_level)
{
    if (m_lits[1] && (m_flags & 0x80000)) {
        int index = static_cast<int>(p_level * 8.0f);
        if (index) {
            m_lits[index]->Unk0x00578ab0(p_listener);
        }
    }
}

// How an animation controller fades in and out. The class name CEffectAnimationController is the game's (from its
// RTTI); the other names are ours.

extern const float g_unk0x00613b5c;

class CEffectAnimationController {
public:
    void Unk0x004ea370();
    void Unk0x004ea3a0();
    void Unk0x004ea450(); // sibling_shapes.cpp
    void Unk0x004ea500();

    void Set(float p_value)
    {
        m_value = p_value;
        m_rate = g_unk0x00613b5c;
        m_scale = 1.0f;
        m_fresh = true;
    }

    char m_unk0x00[0xc4];
    bool m_fading; // 0xc4
    char m_unk0xc5[0xe3 - 0xc5];
    bool m_running; // 0xe3
    int m_state;    // 0xe4
    float m_value;  // 0xe8
    float m_rate;   // 0xec
    float m_scale;  // 0xf0
    bool m_fresh;   // 0xf4
    float m_down;   // 0xf8
    float m_up;     // 0xfc
    char m_unk0x100[0x108 - 0x100];
    int m_unk0x108; // 0x108
};

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x004ea370
void CEffectAnimationController::Unk0x004ea370()
{
    if (m_fading) {
        if (m_running) {
            Unk0x004ea3a0();
        }
    }
    else if (m_running) {
        Unk0x004ea500();
    }
}

// FUNCTION: KNIGHTRIDER 0x004ea3a0
void CEffectAnimationController::Unk0x004ea3a0()
{
    if (m_state >= 2 && m_state <= 3) {
        float left = m_up;
        if (left > 0.0f) {
            if (m_state == 2) {
                left *= m_scale;
            }
            if (left > 0.0f) {
                m_state = 0;
                Set(left);
                return;
            }
        }
        m_state = 1;
        m_unk0x108 = 0;
        Set(g_unk0x00613b5c);
    }
}

// FUNCTION: KNIGHTRIDER 0x004ea500
void CEffectAnimationController::Unk0x004ea500()
{
    switch (m_state) {
    case 1:
    case 2:
        break;
    default:
        Unk0x004ea450();
        break;
    }
}

// A shadow that fades in, stays and fades out. The names are ours.

extern const float g_unk0x0060e3cc; // float_constants.cpp: 0.0
extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

class CLeaf0x005ff3d0 {
public:
    int Unk0x005ff3d0(); // leaf_getters_50.cpp: what is shown now
};

struct CUnkShadowMaker {
    float FadeIn() const { return m_fadeIn; }
    float FadeOut() const { return m_fadeOut; }

    char m_unk0x00[0x84];
    char m_light[0x100 - 0x84]; // 0x84
    char m_place[0x164 - 0x100]; // 0x100
    float m_fadeIn;              // 0x164: a second
    float m_fadeOut;             // 0x168: a second
    bool m_tested;               // 0x16c
    int m_kind;                  // 0x170
    int m_unk0x174;              // 0x174
    float m_reach;               // 0x178
};

struct CUnkSharedPair {
    bool Unk0x00606d30(const void* p_light, float p_reach, void* p_node, const void* p_place); // not written yet
};

extern CUnkSharedPair* g_unk0x00675754; // shared_pair.cpp

class CUnkCoronaPart {
public:
    void Unk0x005ffe20(); // leaf_methods_three.cpp: lets go of it
};

class CUnkShadowLayer {
public:
    void Unk0x005ffb10(float p_delta);

    int m_shown;              // 0x00
    CUnkShadowMaker* m_maker; // 0x04
    void* m_node;             // 0x08
    char m_unk0x0c[0x18 - 0x0c];
    float m_strength; // 0x18
    int m_state;      // 0x1c: 0 free, 1 fading in, 2 there, 3 fading out
    char m_unk0x20[0x274 - 0x20];
    bool m_visible; // 0x274
};

// Does not match yet: two instructions of the arguments stand in another order.
// FUNCTION: KNIGHTRIDER 0x005ffb10
void CUnkShadowLayer::Unk0x005ffb10(float p_delta)
{
    if (m_state == 0) {
        return;
    }
    if (m_shown != reinterpret_cast<CLeaf0x005ff3d0*>(m_maker)->Unk0x005ff3d0()) {
        reinterpret_cast<CUnkCoronaPart*>(this)->Unk0x005ffe20();
        return;
    }
    if (m_maker->m_tested && m_maker->m_kind == 2) {
        float reach = m_maker->m_reach;
        void* node = m_node;
        m_visible = g_unk0x00675754->Unk0x00606d30(m_maker->m_light, reach, node, m_maker->m_place);
    }
    else {
        m_visible = true;
    }
    if (m_visible) {
        if (m_state == 3) {
            m_state = 1;
        }
    }
    else {
        m_state = 3;
    }
    if (m_state == 1) {
        m_strength += m_maker->FadeIn() * p_delta;
        if (m_strength >= g_unk0x0060e420) {
            m_state = 2;
        }
    }
    else if (m_state == 3) {
        m_strength -= m_maker->FadeOut() * p_delta;
        if (m_strength <= g_unk0x0060e3cc) {
            reinterpret_cast<CUnkCoronaPart*>(this)->Unk0x005ffe20();
        }
    }
}

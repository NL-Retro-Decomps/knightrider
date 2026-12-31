// An animated light moves on, and the textures that lights hold are checked. CEffectAnimatedLight is the game's
// name; the other names are ours.

extern int g_unk0x00675750; // forwards_by_member.cpp

struct CUnkTextureNode {
    void Unk0x00578d40(); // texture_change_check.cpp
};

struct CUnkHeldTexture {
    char m_unk0x00[0x0c];
    CUnkTextureNode* m_node; // 0x0c
};

struct CUnkHeldNode {
    CUnkHeldTexture* m_item; // 0x00
    CUnkHeldNode* m_next;    // 0x04
};

class CUnkTexturePool {
public:
    void Unk0x00605a10();

    char m_unk0x00[0x08];
    CUnkHeldNode m_held; // 0x08
    char m_unk0x10[0x28 - 0x10];
    CUnkTextureNode* m_shared[8]; // 0x28
};

// FUNCTION: KNIGHTRIDER 0x00605a10
void CUnkTexturePool::Unk0x00605a10()
{
    g_unk0x00675750 = 0;
    CUnkHeldNode* node = &m_held;
    if (node->m_next || node->m_item) {
        for (; node; node = node->m_next) {
            node->m_item->m_node->Unk0x00578d40();
        }
    }
    if (m_shared[0]) {
        for (int i = 0; i < 8; i++) {
            m_shared[i]->Unk0x00578d40();
        }
    }
}

class CUnkPowered {
public:
    void Unk0x004b83d0(float p_time); // effect_updates.cpp
};

class CUnk0x004e99b0 {
public:
    void Unk0x004e99a0();
};

class CUnkCurveDriven {
public:
    void Unk0x004eb7d0(); // curve_driven_parts.cpp
};

class CUnkStep {
public:
    int m_unk0x00;
    float m_time; // 0x04

    float Time() const { return m_time; }
};

class CEffectAnimatedLight {
public:
    void Unk0x004eb370(const CUnkStep* p_step);

    char m_unk0x00[0xc4];
    bool m_on; // 0xc4
    char m_unk0xc5[0xd4 - 0xc5];
    CUnkPowered* m_first;  // 0xd4
    CUnkPowered* m_second; // 0xd8
};

// FUNCTION: KNIGHTRIDER 0x004eb370
void CEffectAnimatedLight::Unk0x004eb370(const CUnkStep* p_step)
{
    if (m_on) {
        if (m_first) {
            m_first->Unk0x004b83d0(p_step->Time());
        }
        if (m_second) {
            m_second->Unk0x004b83d0(p_step->Time());
        }
        reinterpret_cast<CUnkCurveDriven*>(this)->Unk0x004eb7d0();
    }
    reinterpret_cast<CUnk0x004e99b0*>(this)->Unk0x004e99a0();
}

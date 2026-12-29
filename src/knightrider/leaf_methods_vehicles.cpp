// Small methods of vehicles, forms, effects and others. The class names that are not the game's RTTI names, and
// all member names, are ours.

class CUnkChoice {
public:
    void Unk0x004210c0();
};

class CUnk0x00421290 {
public:
    bool Unk0x00421290(unsigned int p_index);

    char m_unk0x00[0x9c];
    unsigned int m_count; // 0x9c
    int m_unk0xa0;
    unsigned int m_chosen; // 0xa4
};

// FUNCTION: KNIGHTRIDER 0x00421290
bool CUnk0x00421290::Unk0x00421290(unsigned int p_index)
{
    if (p_index < m_count && m_chosen != p_index) {
        m_chosen = p_index;
        reinterpret_cast<CUnkChoice*>(this)->Unk0x004210c0();
        return true;
    }
    return false;
}

class CUnkUsedList {
public:
    void Unk0x0051e3b0();
};

struct CUnkCollision0x0051e1e0 {
    int m_unk0x00;
    float m_amount;
};

class CAppAIVehicleCollisionHandler {
public:
    void Unk0x0051e1e0(CUnkCollision0x0051e1e0* p_collision);

    char m_unk0x00[8];
    float m_total; // 0x08
    float m_limit; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x0051e1e0
void CAppAIVehicleCollisionHandler::Unk0x0051e1e0(CUnkCollision0x0051e1e0* p_collision)
{
    m_total = p_collision->m_amount + m_total;
    if (m_total > m_limit) {
        reinterpret_cast<CUnkUsedList*>(this)->Unk0x0051e3b0();
        m_total = 0.0f;
    }
}

extern const float g_unk0x0060e420;

class CUnk0x0050a740 {
public:
    float Unk0x0050a760();
};

struct CUnkHeld0x0050df10 {
    char m_unk0x00[0x224];
    float m_unk0x224;
};

struct CUnkRef0x0050df10 {
    int m_unk0x00[2];
    CUnkHeld0x0050df10* m_object; // 0x08
};

class CUnk0x0050df10 {
public:
    bool Unk0x0050df10();
    bool Unk0x0050d550(int p_unused);

    char m_unk0x00[0xdc];
    CUnkRef0x0050df10* m_unk0xdc;
};

// FUNCTION: KNIGHTRIDER 0x0050df10
bool CUnk0x0050df10::Unk0x0050df10()
{
    if (m_unk0xdc) {
        return m_unk0xdc->m_object->m_unk0x224 < 0.0f;
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x0050d550
bool CUnk0x0050df10::Unk0x0050d550(int p_unused)
{
    if (m_unk0xdc) {
        return reinterpret_cast<CUnk0x0050a740*>(m_unk0xdc->m_object)->Unk0x0050a760() >= g_unk0x0060e420;
    }
    return false;
}

struct RaceMenuResult;

class CUnk0x00547230 {
public:
    void Unk0x0053e670(RaceMenuResult* p_result);
};

class CFormSplash : public CUnk0x00547230 {
public:
    void Unk0x0054a420(RaceMenuResult* p_result);

    char m_unk0x000[0x284];
    int m_unk0x284;
    char m_unk0x288[0x7c];
    bool m_unk0x304;
};

// FUNCTION: KNIGHTRIDER 0x0054a420
void CFormSplash::Unk0x0054a420(RaceMenuResult* p_result)
{
    if (m_unk0x304 && m_unk0x284 == 4) {
        *reinterpret_cast<int*>(p_result) = 5;
    }
    else {
        Unk0x0053e670(p_result);
    }
}

class CUnkFormSound {
public:
    void Unk0x004d36b0();
    void Unk0x004d3680(int p_unk);
};

struct CUnkSoundBank0x004ff340 {
    char m_unk0x00[0x1c];
    CUnkFormSound** m_sounds; // 0x1c

    CUnkFormSound* Get(int p_index) const { return m_sounds[p_index]; }
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4;

class CUnk0x004ff340 {
public:
    void Unk0x004ff340();
    void Unk0x004ff370();

    char m_unk0x00[0x14];
    int m_sound;     // 0x14
    int m_stopSound; // 0x18
    bool m_on;     // 0x1c
    int m_playing; // 0x20
};

// FUNCTION: KNIGHTRIDER 0x004ff340
void CUnk0x004ff340::Unk0x004ff340()
{
    if (m_on && !m_playing) {
        m_playing = 1;
        CUnkSoundBank0x004ff340* bank = reinterpret_cast<CUnkSoundBank0x004ff340*>(g_unk0x0065b5f4);
        bank->Get(m_sound)->Unk0x004d3680(0);
    }
}

static inline CUnkSoundBank0x004ff340* Unk0x004ff370Bank()
{
    return reinterpret_cast<CUnkSoundBank0x004ff340*>(g_unk0x0065b5f4);
}

// FUNCTION: KNIGHTRIDER 0x004ff370
void CUnk0x004ff340::Unk0x004ff370()
{
    if (m_on) {
        switch (m_playing) {
        case 2:
            m_playing = 0;
            Unk0x004ff370Bank()->Get(m_stopSound)->Unk0x004d36b0();
            break;
        case 1:
            m_playing = 0;
            Unk0x004ff370Bank()->Get(m_sound)->Unk0x004d36b0();
            break;
        }
    }
}

class CLeaf0x004f0090 {
public:
    bool Unk0x004f0090();
};

class CUnkChecked0x004f8f50 {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual bool Unk0x0c();
};

class CEffectPhysics {
public:
    int Unk0x004f8f50();

    char m_unk0x00[0xc4];
    CUnkChecked0x004f8f50 m_unk0xc4;
    char m_unk0xc8[0x18];
    CLeaf0x004f0090 m_unk0xe0;
};

// FUNCTION: KNIGHTRIDER 0x004f8f50
int CEffectPhysics::Unk0x004f8f50()
{
    CUnkChecked0x004f8f50* checked = &m_unk0xc4;
    if (checked->Unk0x0c() || m_unk0xe0.Unk0x004f0090()) {
        return 1;
    }
    return 0;
}

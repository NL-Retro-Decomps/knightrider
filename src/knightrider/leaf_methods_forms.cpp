// Small methods of forms, effects and others. The class names that are not the game's RTTI names, and all member
// names, are ours.

class CUnkNumberedOwner {
public:
    float Unk0x004c6980(int p_number);
    void Unk0x004c9320(float* p_first, float* p_second);
};

// FUNCTION: KNIGHTRIDER 0x004c9320
void CUnkNumberedOwner::Unk0x004c9320(float* p_first, float* p_second)
{
    *p_first = Unk0x004c6980(0);
    *p_second = Unk0x004c6980(1);
}

// What plays a sound; slot 24 stops it. name guessed
class CUnkSoundSlots {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void Unk0x60(float p_value, int p_unk);
};

class CUnk0x004e5240Copy {
public:
    void Unk0x00500510();

    char m_unk0x00[0x38];
    bool m_on;                // 0x38
    CUnkSoundSlots* m_sound;  // 0x3c
};

// FUNCTION: KNIGHTRIDER 0x00500510
void CUnk0x004e5240Copy::Unk0x00500510()
{
    if (m_on) {
        if (m_sound) {
            m_sound->Unk0x60(-1.0f, 1);
        }
        m_on = false;
    }
}

class CUnkModeUser {
public:
    int Unk0x004e9980() const;
};

class CUnk0x004eaa20 : public CUnkModeUser {
public:
    bool Unk0x004eaa20();

    char m_unk0x00[0xe0];
    bool m_unk0xe0;
    char m_unk0xe1[2];
    bool m_unk0xe3;
};

// FUNCTION: KNIGHTRIDER 0x004eaa20
bool CUnk0x004eaa20::Unk0x004eaa20()
{
    if (static_cast<char>(Unk0x004e9980())) {
        return true;
    }
    if (!m_unk0xe3) {
        return false;
    }
    return m_unk0xe0;
}

class CAppGameObjectDedicated {
public:
    void Unk0x004b7b40(bool p_value);
};

class CUnkPlainItemB;

class CUnkPlainRowOwnerB {
public:
    void Unk0x00500470(CUnkPlainItemB* p_item);
};

class CUnk0x00501550 : public CAppGameObjectDedicated {
public:
    void Unk0x00501550();

    char m_unk0x00[0x6c];
    CUnkPlainRowOwnerB* m_rows; // 0x6c
    char m_unk0x70[0x88];
    bool m_unk0xf8;
};

// FUNCTION: KNIGHTRIDER 0x00501550
void CUnk0x00501550::Unk0x00501550()
{
    if (!m_unk0xf8) {
        Unk0x004b7b40(false);
        m_rows->Unk0x00500470(reinterpret_cast<CUnkPlainItemB*>(this));
        m_unk0xf8 = true;
    }
}

struct CUnkValue0x00509ce0 {
    int m_value;
};

class CUnk0x00509ce0 {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void Unk0x10(float p_value);
    virtual void Unk0x14(CUnkValue0x00509ce0 p_value);

    void Unk0x00509ce0();

    char m_unk0x04[0xc];
    CUnkValue0x00509ce0 m_unk0x10;
    float m_unk0x14;
};

// FUNCTION: KNIGHTRIDER 0x00509ce0
void CUnk0x00509ce0::Unk0x00509ce0()
{
    CUnkValue0x00509ce0 value = m_unk0x10;
    Unk0x10(m_unk0x14);
    Unk0x14(value);
}

class CUnkTwoSliderForm {
public:
    void Unk0x0054b7d0(int p_percent);
    void Unk0x0054b970(int p_percent);
};

class CUnk0x0054ba70 {
public:
    void Select(int p_value);
};

class CUnk0x0054bb30 {
public:
    void Select(int p_value);
};

class CUnk0x0054bd50 {
public:
    bool Unk0x0054bd50();
};

// FUNCTION: KNIGHTRIDER 0x0054bd50
bool CUnk0x0054bd50::Unk0x0054bd50()
{
    reinterpret_cast<CUnkTwoSliderForm*>(this)->Unk0x0054b7d0(75);
    reinterpret_cast<CUnkTwoSliderForm*>(this)->Unk0x0054b970(75);
    reinterpret_cast<CUnk0x0054ba70*>(this)->Select(0);
    reinterpret_cast<CUnk0x0054bb30*>(this)->Select(1);
    return false;
}

class CUnkClearList {
public:
    void Unk0x004c6a40();
};

class CUnkCallee0x004c7580 {
public:
    void Unk0x004c7580();

    char m_unk0x00[0x10];
    CUnkClearList** m_items; // 0x10
    int m_count;             // 0x14
};

// FUNCTION: KNIGHTRIDER 0x004c7580
void CUnkCallee0x004c7580::Unk0x004c7580()
{
    int count = m_count;
    for (int i = 0; i < count; i++) {
        if (m_items[i]) {
            m_items[i]->Unk0x004c6a40();
        }
    }
}

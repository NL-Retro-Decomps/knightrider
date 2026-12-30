// Small methods of the form requesters, the option forms and others. The class names that are not the game's RTTI
// names, and all member names, are ours.

class CUnkCallee0x0053b9a0 {
public:
    void Unk0x0053b9a0();
};

class CUnk0x0053bb90 : public CUnkCallee0x0053b9a0 {
public:
    void Unk0x0053bb90();
};

class CUnk0x0053bb80 : public CUnkCallee0x0053b9a0 {
public:
    void Unk0x0053bb80();
};

class CUnk0x0053ebd0 {
public:
    void Unk0x0053ebd0(int p_unk);
};

// The forms; slot 35 takes a flag. name guessed
class CUnkFormSlots {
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
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void Unk0x8c(int p_value);
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void Unk0xa8();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual void Unk0xec(int p_value);
};

// The function is private where it is defined, and that is part of its linker name.
class CFormDifficulty {
    friend class CUnk0x005471f0;
    friend class CUnk0x005522e0;

    bool Unk0x0053e320();
};

class CUnk0x005471f0 : public CUnkFormSlots {
public:
    bool Unk0x005471f0();
};

// FUNCTION: KNIGHTRIDER 0x005471f0
bool CUnk0x005471f0::Unk0x005471f0()
{
    Unk0xec(0);
    bool result = reinterpret_cast<CFormDifficulty*>(this)->Unk0x0053e320();
    Unk0xa8();
    return result;
}

class CUnk0x005522e0 : public CUnkFormSlots {
public:
    bool Unk0x005522e0();

    char m_unk0x004[0x280];
    int m_unk0x284;
};

// FUNCTION: KNIGHTRIDER 0x005522e0
bool CUnk0x005522e0::Unk0x005522e0()
{
    bool result = reinterpret_cast<CFormDifficulty*>(this)->Unk0x0053e320();
    m_unk0x284 = 3;
    Unk0x8c(0);
    return result;
}

class CUnk0x0053ef50 : public CUnkFormSlots {
public:
    bool Unk0x0053ef50();
    bool Unk0x0053f4b0();

    char m_unk0x004[0x2a8];
    void* m_requester; // 0x2ac
};

// FUNCTION: KNIGHTRIDER 0x0053ef50
bool CUnk0x0053ef50::Unk0x0053ef50()
{
    static_cast<CUnk0x0053bb90*>(m_requester)->Unk0x0053bb90();
    reinterpret_cast<CUnk0x0053ebd0*>(this)->Unk0x0053ebd0(1);
    Unk0x8c(0);
    return true;
}

// FUNCTION: KNIGHTRIDER 0x0053f4b0
bool CUnk0x0053ef50::Unk0x0053f4b0()
{
    static_cast<CUnk0x0053bb80*>(m_requester)->Unk0x0053bb80();
    reinterpret_cast<CUnk0x0053ebd0*>(this)->Unk0x0053ebd0(2);
    Unk0x8c(0);
    return true;
}

// What the two states below ask; slot 9 or slot 11 chooses. name guessed
class CUnkChoiceSlots {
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
    virtual bool Unk0x24();
    virtual void V10();
    virtual bool Unk0x2c();
};

class CUnk0x00533da0 {
public:
    void Unk0x00533da0();
};

class CUnk0x00532ff0 {
public:
    void Unk0x00533ad0();
};

class CUnk0x00533ef0 {
public:
    void Unk0x00533ef0();
};

class CUnk0x00533850 {
public:
    void Unk0x00533b20();
};

struct CUnkFlagged0x00533520 {
    char m_unk0x00[0x14];
    bool m_on;
};

class CUnk0x00533520 {
public:
    void Unk0x00533520();
    void Unk0x00533250();

    char m_unk0x00[0x34];
    CUnkFlagged0x00533520* m_unk0x34;
    CUnkChoiceSlots* m_unk0x38;
};

// FUNCTION: KNIGHTRIDER 0x00533520
void CUnk0x00533520::Unk0x00533520()
{
    if (m_unk0x34->m_on) {
        if (m_unk0x38->Unk0x24()) {
            reinterpret_cast<CUnk0x00533da0*>(this)->Unk0x00533da0();
        }
        else {
            reinterpret_cast<CUnk0x00532ff0*>(this)->Unk0x00533ad0();
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x00533250
void CUnk0x00533520::Unk0x00533250()
{
    if (m_unk0x38->Unk0x2c()) {
        reinterpret_cast<CUnk0x00533ef0*>(this)->Unk0x00533ef0();
    }
    else {
        reinterpret_cast<CUnk0x00533850*>(this)->Unk0x00533b20();
    }
}

class CUnkModeUser {
public:
    int Unk0x004e9980() const;
};

class CUnk0x004f69c0 {
public:
    int Unk0x004f69c0();
};

class CUnk0x004f4d70 : public CUnkModeUser {
public:
    int Unk0x004f4d70();

    char m_unk0x00[0xe0];
    CUnk0x004f69c0* m_unk0xe0;
};

// FUNCTION: KNIGHTRIDER 0x004f4d70
int CUnk0x004f4d70::Unk0x004f4d70()
{
    if (static_cast<char>(Unk0x004e9980()) || static_cast<char>(m_unk0xe0->Unk0x004f69c0())) {
        return 1;
    }
    return 0;
}

class CUnk0x004fd140 {
public:
    void Unk0x004fd140(char p_unk);
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4;

struct CUnkSwitched0x0050a7b0 {
    char m_unk0x00[0x38];
    bool m_on;
};

class CUnk0x0050a7b0 {
public:
    void Unk0x0050a7b0(char p_value);

    char m_unk0x000[0x278];
    CUnk0x004fd140* m_unk0x278;
    char m_unk0x27c[0x98];
    char m_unk0x314;
};

// FUNCTION: KNIGHTRIDER 0x0050a7b0
void CUnk0x0050a7b0::Unk0x0050a7b0(char p_value)
{
    m_unk0x314 = p_value;
    if (reinterpret_cast<CUnkSwitched0x0050a7b0*>(g_unk0x0065b5f4)->m_on) {
        m_unk0x278->Unk0x004fd140(p_value);
    }
}

class CAICheapTrafficGenerator {
public:
    int Unk0x0051f3f0(int p_unk0, int p_unk1, int p_unk2); // name guessed
    bool Unk0x0051f640(int p_unk0, int p_unk1); // name guessed
    float Unk0x0051f8d0();

    char m_unk0x00[0x38];
    int m_unk0x38;
    char m_unk0x3c[8];
    int m_unk0x44;
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0051f3f0
int CAICheapTrafficGenerator::Unk0x0051f3f0(int p_unk0, int p_unk1, int p_unk2) // name guessed
{
    return 0;
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0051f640
bool CAICheapTrafficGenerator::Unk0x0051f640(int p_unk0, int p_unk1) // name guessed
{
    return Unk0x0051f3f0(p_unk0, p_unk1, 0) != 0;
}

// FUNCTION: KNIGHTRIDER 0x0051f8d0
float CAICheapTrafficGenerator::Unk0x0051f8d0()
{
    float first = static_cast<float>(m_unk0x38);
    float total = m_unk0x44 + first;
    if (total > 0.0f) {
        return first / total;
    }
    return 0.0f;
}

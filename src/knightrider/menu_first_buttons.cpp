// Which button of a menu has the focus first. CFormDifficulty and CFormMainMenu are the game's names (from its RTTI),
// the others are ours.

class CUnk0x0051e0a0;
// name_links.cpp
struct CUnkControlType {
    const char* m_name;
    const CUnkControlType* m_base;
};

extern CUnk0x0051e0a0 g_unk0x0065a898;

class CUnkControl {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual const CUnkControlType* V3c() const;
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5c();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6c();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7c();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8c();
    virtual void V90();
    virtual void V94(bool p_on);
    bool IsKindOf(const void* p_type) const
    {
        for (const CUnkControlType* type = V3c(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }
};

inline CUnkControl* Cast(CUnkControl* p_control)
{
    return p_control ? (p_control->IsKindOf(&g_unk0x0065a898) ? p_control : 0) : 0;
}

struct CUnkChoice {
    char m_unk0x00[0xb4];
    int m_level;
    char m_unk0xb8[8];
    int m_chosen;
};

class CFormDifficulty {
public:
    void Unk0x005424b0();
    char m_unk0x00[0x28c];
    int m_unk0x28c;
    char m_unk0x290[0x2c4 - 0x290];
    CUnkChoice* m_choice;
    char m_unk0x2c8[0x2d4 - 0x2c8];
    CUnkControl* m_easy;
    char m_unk0x2d8[0x10];
    CUnkControl* m_normal;
    char m_unk0x2ec[0x10];
    CUnkControl* m_hard;
};

// FUNCTION: KNIGHTRIDER 0x005424b0
void CFormDifficulty::Unk0x005424b0()
{
    if (m_unk0x28c) {
        switch (m_choice->m_level) {
        case 0:
            Cast(m_easy)->V94(true);
            break;
        case 1:
            Cast(m_normal)->V94(true);
            break;
        case 2:
            Cast(m_hard)->V94(true);
            break;
        }
    }
    else {
        Cast(m_normal)->V94(true);
    }
}

class CFormMainMenu {
public:
    void Unk0x00544900();
    char m_unk0x00[0x2c4];
    CUnkChoice* m_choice;
    char m_unk0x2c8[0x2e8 - 0x2c8];
    CUnkControl* m_first;
    char m_unk0x2ec[0x10];
    CUnkControl* m_second;
    char m_unk0x300[0x10];
    CUnkControl* m_third;
    char m_unk0x314[0x10];
    CUnkControl* m_fourth;
};

// FUNCTION: KNIGHTRIDER 0x00544900
void CFormMainMenu::Unk0x00544900()
{
    switch (m_choice->m_chosen) {
    case 0:
        Cast(m_first)->V94(true);
        break;
    case 1:
        Cast(m_second)->V94(true);
        break;
    case 3:
        Cast(m_fourth)->V94(true);
        break;
    case 2:
        Cast(m_third)->V94(true);
        break;
    }
}

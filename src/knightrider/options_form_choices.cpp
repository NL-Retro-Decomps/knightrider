// Choices of the option forms. CFormOptions and CFormOptionsGraphics are the game's names (from its RTTI); the CUnk
// names and all members and functions are ours.

#pragma auto_inline(off)

class CUnk0x0051e0a0 {
public:
    const char* m_name;           // 0x00
    const CUnk0x0051e0a0* m_base; // 0x04
};

extern CUnk0x0051e0a0 g_unk0x0065aa20;
extern CUnk0x0051e0a0 g_unk0x0065a898;

class CUnkControl {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual const CUnk0x0051e0a0* GetType() const; // vtable+0x3c
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void Unk0x94(int p_on);

    bool IsKindOf(const CUnk0x0051e0a0* p_type) const
    {
        for (const CUnk0x0051e0a0* type = GetType(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }
};

struct CUnkChoiceSettings {
    char m_unk0x00[0x7c];
    bool m_changed; // 0x7c
    int m_choice;   // 0x80
};

class CFormOptions {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void Unk0x8c(int p_unk);

    void Unk0x005470d0(int p_key);

    char m_unk0x04[0x284 - 4];
    int m_page; // 0x284
    char m_unk0x288[0x2c4 - 0x288];
    CUnkChoiceSettings* m_settings; // 0x2c4
    char m_unk0x2c8[0x344 - 0x2c8];
    int m_row; // 0x344
};

// FUNCTION: KNIGHTRIDER 0x005470d0
void CFormOptions::Unk0x005470d0(int p_key)
{
    if (m_row == 1) {
        if (p_key == 1) {
            m_settings->m_changed = true;
            m_settings->m_choice = 1;
            m_page = 0xf;
            Unk0x8c(0);
        }
    } else if (p_key == 1) {
        m_settings->m_changed = true;
        m_settings->m_choice = 2;
        m_page = 0x10;
        Unk0x8c(0);
    }
}

class CUnk0x00531590 {
public:
    void Unk0x00531590(const int& p_value); // small_methods.cpp
};

struct CUnkPickedControl : public CUnkControl {
    char m_unk0x04[0x43c - 4];
    int m_picked; // 0x43c
};

struct CUnkGraphicsSettings {
    char m_unk0x00[0xcc];
    char m_values[4]; // 0xcc
};

int __stdcall Unk0x0054ce80(int p_index); // table_lookups.cpp

class CFormOptionsGraphics {
public:
    void Unk0x0054d600();

    char m_unk0x00[0x2c4];
    CUnkGraphicsSettings* m_settings; // 0x2c4
    char m_unk0x2c8[0x324 - 0x2c8];
    CUnkControl* m_control; // 0x324
};

// FUNCTION: KNIGHTRIDER 0x0054d600
void CFormOptionsGraphics::Unk0x0054d600()
{
    CUnkControl* control = m_control;
    CUnkControl* kind = control ? (control->IsKindOf(&g_unk0x0065aa20) ? control : 0) : 0;
    int value = Unk0x0054ce80(static_cast<CUnkPickedControl*>(kind)->m_picked);
    reinterpret_cast<CUnk0x00531590*>(m_settings->m_values)->Unk0x00531590(value);
}

struct CUnkShownPart {
    char m_unk0x00[0x8c];
    bool m_shown; // 0x8c
};

class CUnkOptionsPage {
public:
    void Unk0x0054f790(int p_unk);

    char m_unk0x00[0x34];
    CUnkShownPart* m_part; // 0x34
    char m_unk0x38[0x284 - 0x38];
    int m_page; // 0x284
    char m_unk0x288[0x2e8 - 0x288];
    CUnkControl* m_control; // 0x2e8
    char m_unk0x2ec[0x88c - 0x2ec];
    bool m_busy; // 0x88c
};

// FUNCTION: KNIGHTRIDER 0x0054f790
void CUnkOptionsPage::Unk0x0054f790(int p_unk)
{
    m_part->m_shown = true;
    m_part->m_shown = false;
    CUnkControl* control = m_control;
    m_page = 0xc;
    m_busy = false;
    (control ? (control->IsKindOf(&g_unk0x0065a898) ? control : 0) : 0)->Unk0x94(1);
}

// The method of the options form that says which controls the arrows of the keyboard go to, and that shows how
// loud the music is. CFormOptionsControls is the game's name; the other names are ours.

extern const unsigned short g_unk0x006133fc;

class CUnk0x0051e0a0;
extern CUnk0x0051e0a0 g_unk0x0065aa78;

struct CUnkTypeRecord {
    const char* m_name;
    const CUnkTypeRecord* m_base; // 0x04
};

class CUnkFormSetting {
public:
    void Unk0x00531740(const int* p_value);
};

class CUnk0x00530f70 {
public:
    void Unk0x00530f70(const short& p_value);
};

class CUnk0x00530970 {
public:
    void Unk0x00530970(const int& p_value);
};

class CUnk0x00530fb0 {
public:
    void Unk0x00530fb0(const short& p_value);
};

class CUnk0x00530950 {
public:
    void Unk0x00530950(const int& p_value);
};

class CUnk0x00530f90 {
public:
    void Unk0x00530f90(const short& p_value);
};

class CUnk0x005309b0 {
public:
    void Unk0x005309b0(const int& p_value);
};

class CUnk0x00530fd0 {
public:
    void Unk0x00530fd0(const short& p_value);
};

class CUnk0x005309f0 {
public:
    void Unk0x005309f0(const int& p_value);
};

class CUnk0x00530ff0 {
public:
    void Unk0x00530ff0(const short& p_value);
};

class CUnk0x00531030 {
public:
    void Unk0x00531030(const int& p_value);
};

class CUnk0x00531010 {
public:
    void Unk0x00531010(const short& p_value);
};

class CUnk0x005311f0 {
public:
    void Unk0x005311f0(const int& p_value);
};

class CUnk0x005311d0 {
public:
    void Unk0x005311d0(const short& p_value);
};

class CUnk0x00531230 {
public:
    void Unk0x00531230(const int& p_value);
};

class CUnk0x00531210 {
public:
    void Unk0x00531210(const short& p_value);
};

class CUnk0x00531070 {
public:
    void Unk0x00531070(const int& p_value);
};

class CUnk0x00531050 {
public:
    void Unk0x00531050(const short& p_value);
};

class CUnk0x005311b0 {
public:
    void Unk0x005311b0(const int& p_value);
};

class CUnk0x00531190 {
public:
    void Unk0x00531190(const short& p_value);
};

class CUnk0x005310b0 {
public:
    void Unk0x005310b0(const int& p_value);
};

class CUnk0x00531090 {
public:
    void Unk0x00531090(const short& p_value);
};

class CUnk0x00531130 {
public:
    void Unk0x00531130(const int& p_value);
};

class CUnk0x00531110 {
public:
    void Unk0x00531110(const short& p_value);
};

class CUnk0x00531170 {
public:
    void Unk0x00531170(const int& p_value);
};

class CUnk0x00531150 {
public:
    void Unk0x00531150(const short& p_value);
};

class CUnk0x005310f0 {
public:
    void Unk0x005310f0(const int& p_value);
};

class CUnk0x005310d0 {
public:
    void Unk0x005310d0(const short& p_value);
};

class CUnk0x00531600 {
public:
    void Unk0x00531600(const int& p_value);
};

class CUnkControlsForm {
public:
    void Unk0x00551260();
    void Unk0x00551070(short p_key, int p_value);

    char m_unk0x00[0x2c4];
    struct CUnkOptions* m_options; // 0x2c4
    char m_unk0x2c8[0x888 - 0x2c8];
    unsigned int m_row; // 0x888
};

struct CUnkSliderStyle {
    char m_unk0x00[0x8c];
    bool m_unk0x8c; // 0x8c
};

struct CUnkSliderLook {
    char m_unk0x00[0x34];
    CUnkSliderStyle* m_unk0x34; // 0x34
};

// The value of a slider: it remembers the value before the present one.
class CUnkSliderValue {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual bool Unk0x14(int p_value);
    virtual void Unk0x18(int p_value);
    virtual void Unk0x1c(int p_value);

    void Change(int p_value)
    {
        if (Unk0x14(p_value)) {
            m_previous = m_value;
            m_value = p_value;
        }
        Unk0x18(p_value);
    }

    bool Set(int p_value)
    {
        if (p_value != m_shown) {
            if (m_bound && !m_look->m_unk0x34->m_unk0x8c) {
                Unk0x1c(p_value);
                Unk0x18(p_value);
            } else {
                Change(p_value);
            }
            m_shown = p_value;
        }
        return false;
    }

    char m_unk0x04[0x08 - 0x04];
    CUnkSliderLook* m_look; // 0x08
    char m_unk0x0c[0x10 - 0x0c];
    bool m_bound; // 0x10
    char m_unk0x11[0x2c - 0x11];
    int m_previous; // 0x2c
    int m_value;    // 0x30
    int m_shown;    // 0x34
};

class CUnkControl {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V0a();
    virtual void V0b();
    virtual void V0c();
    virtual void V0d();
    virtual void V0e();
    virtual const CUnkTypeRecord* GetType() const; // vtable+0x3c

    bool IsKindOf(const CUnkTypeRecord* p_type) const
    {
        const CUnkTypeRecord* type = GetType();
        while (type) {
            if (type == p_type) {
                return true;
            }
            type = type->m_base;
        }
        return false;
    }
};

class CUnkSlider : public CUnkControl {
public:
    char m_unk0x04[0x404 - 0x04];
    int m_range;             // 0x404
    CUnkSliderValue m_value; // 0x408
};

struct CUnkOptions {
    char m_unk0x00[0xcc];
    char m_unk0xcc[0xe0 - 0xcc];    // 0xcc
    char m_unk0xe0[0x194 - 0xe0];   // 0xe0
    int m_volume;                   // 0x194: of a hundred
};

class CFormOptionsControls {
public:
    bool Unk0x00552310();

    CUnkSlider* Slider() const
    {
        CUnkControl* control = m_control;
        return static_cast<CUnkSlider*>(control
                ? (control->IsKindOf(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa78)) ? control : 0)
                : 0);
    }

    char m_unk0x00[0x2c4];
    CUnkOptions* m_options; // 0x2c4
    char m_unk0x2c8[0x2d4 - 0x2c8];
    CUnkControl* m_control; // 0x2d4
};

// FUNCTION: KNIGHTRIDER 0x00552310
bool CFormOptionsControls::Unk0x00552310()
{
    char* settings = m_options->m_unk0xe0;
    reinterpret_cast<CUnkFormSetting*>(settings)->Unk0x00531740(&static_cast<const int&>(94));
    reinterpret_cast<CUnk0x00530f70*>(settings)->Unk0x00530f70(reinterpret_cast<const short&>(g_unk0x006133fc));
    reinterpret_cast<CUnk0x00530970*>(settings)->Unk0x00530970(28);
    reinterpret_cast<CUnk0x00530fb0*>(settings)->Unk0x00530fb0(reinterpret_cast<const short&>(g_unk0x006133fc));
    reinterpret_cast<CUnk0x00530950*>(settings)->Unk0x00530950(99);
    reinterpret_cast<CUnk0x00530f90*>(settings)->Unk0x00530f90(reinterpret_cast<const short&>(g_unk0x006133fc));
    reinterpret_cast<CUnk0x005309b0*>(settings)->Unk0x005309b0(96);
    reinterpret_cast<CUnk0x00530fd0*>(settings)->Unk0x00530fd0(reinterpret_cast<const short&>(g_unk0x006133fc));
    reinterpret_cast<CUnk0x005309f0*>(settings)->Unk0x005309f0(97);
    reinterpret_cast<CUnk0x00530ff0*>(settings)->Unk0x00530ff0(reinterpret_cast<const short&>(g_unk0x006133fc));
    reinterpret_cast<CUnk0x00531030*>(settings)->Unk0x00531030(56);
    reinterpret_cast<CUnk0x00531010*>(settings)->Unk0x00531010(reinterpret_cast<const short&>(g_unk0x006133fc));
    reinterpret_cast<CUnk0x005311f0*>(settings)->Unk0x005311f0(43);
    reinterpret_cast<CUnk0x005311d0*>(settings)->Unk0x005311d0(reinterpret_cast<const short&>(g_unk0x006133fc));
    reinterpret_cast<CUnk0x00531230*>(settings)->Unk0x00531230(44);
    reinterpret_cast<CUnk0x00531210*>(settings)->Unk0x00531210(reinterpret_cast<const short&>(g_unk0x006133fc));
    reinterpret_cast<CUnk0x00531070*>(settings)->Unk0x00531070(30);
    reinterpret_cast<CUnk0x00531050*>(settings)->Unk0x00531050(reinterpret_cast<const short&>(g_unk0x006133fc));
    reinterpret_cast<CUnk0x005311b0*>(settings)->Unk0x005311b0(31);
    reinterpret_cast<CUnk0x00531190*>(settings)->Unk0x00531190(reinterpret_cast<const short&>(g_unk0x006133fc));
    reinterpret_cast<CUnk0x005310b0*>(settings)->Unk0x005310b0(29);
    reinterpret_cast<CUnk0x00531090*>(settings)->Unk0x00531090(reinterpret_cast<const short&>(g_unk0x006133fc));
    reinterpret_cast<CUnk0x00531130*>(settings)->Unk0x00531130(16);
    reinterpret_cast<CUnk0x00531110*>(settings)->Unk0x00531110(reinterpret_cast<const short&>(g_unk0x006133fc));
    reinterpret_cast<CUnk0x00531170*>(settings)->Unk0x00531170(15);
    reinterpret_cast<CUnk0x00531150*>(settings)->Unk0x00531150(reinterpret_cast<const short&>(g_unk0x006133fc));
    reinterpret_cast<CUnk0x005310f0*>(settings)->Unk0x005310f0(17);
    reinterpret_cast<CUnk0x005310d0*>(settings)->Unk0x005310d0(reinterpret_cast<const short&>(g_unk0x006133fc));
    reinterpret_cast<CUnkControlsForm*>(this)->Unk0x00551260();
    reinterpret_cast<CUnk0x00531600*>(m_options->m_unk0xcc)->Unk0x00531600(50);
    float volume = m_options->m_volume * 0.01f;
    int value = static_cast<int>(Slider()->m_range * volume + 0.5f);
    return Slider()->m_value.Set(value);
}

// Gives the key and its value to the row that is being set.
// FUNCTION: KNIGHTRIDER 0x00551070
void CUnkControlsForm::Unk0x00551070(short p_key, int p_value)
{
    char* settings = m_options->m_unk0xe0;
    switch (m_row) {
    case 0:
        reinterpret_cast<CUnk0x00530f70*>(settings)->Unk0x00530f70(p_key);
        reinterpret_cast<CUnkFormSetting*>(settings)->Unk0x00531740(&p_value);
        break;
    case 1:
        reinterpret_cast<CUnk0x00530fb0*>(settings)->Unk0x00530fb0(p_key);
        reinterpret_cast<CUnk0x00530970*>(settings)->Unk0x00530970(p_value);
        break;
    case 2:
        reinterpret_cast<CUnk0x00530f90*>(settings)->Unk0x00530f90(p_key);
        reinterpret_cast<CUnk0x00530950*>(settings)->Unk0x00530950(p_value);
        break;
    case 3:
        reinterpret_cast<CUnk0x00530fd0*>(settings)->Unk0x00530fd0(p_key);
        reinterpret_cast<CUnk0x005309b0*>(settings)->Unk0x005309b0(p_value);
        break;
    case 4:
        reinterpret_cast<CUnk0x00530ff0*>(settings)->Unk0x00530ff0(p_key);
        reinterpret_cast<CUnk0x005309f0*>(settings)->Unk0x005309f0(p_value);
        break;
    case 5:
        reinterpret_cast<CUnk0x00531010*>(settings)->Unk0x00531010(p_key);
        reinterpret_cast<CUnk0x00531030*>(settings)->Unk0x00531030(p_value);
        break;
    case 6:
        reinterpret_cast<CUnk0x005311d0*>(settings)->Unk0x005311d0(p_key);
        reinterpret_cast<CUnk0x005311f0*>(settings)->Unk0x005311f0(p_value);
        break;
    case 7:
        reinterpret_cast<CUnk0x00531210*>(settings)->Unk0x00531210(p_key);
        reinterpret_cast<CUnk0x00531230*>(settings)->Unk0x00531230(p_value);
        break;
    case 8:
        reinterpret_cast<CUnk0x00531050*>(settings)->Unk0x00531050(p_key);
        reinterpret_cast<CUnk0x00531070*>(settings)->Unk0x00531070(p_value);
        break;
    case 9:
        reinterpret_cast<CUnk0x00531190*>(settings)->Unk0x00531190(p_key);
        reinterpret_cast<CUnk0x005311b0*>(settings)->Unk0x005311b0(p_value);
        break;
    case 10:
        reinterpret_cast<CUnk0x00531090*>(settings)->Unk0x00531090(p_key);
        reinterpret_cast<CUnk0x005310b0*>(settings)->Unk0x005310b0(p_value);
        break;
    case 11:
        reinterpret_cast<CUnk0x00531110*>(settings)->Unk0x00531110(p_key);
        reinterpret_cast<CUnk0x00531130*>(settings)->Unk0x00531130(p_value);
        break;
    case 12:
        reinterpret_cast<CUnk0x00531150*>(settings)->Unk0x00531150(p_key);
        reinterpret_cast<CUnk0x00531170*>(settings)->Unk0x00531170(p_value);
        break;
    case 13:
        reinterpret_cast<CUnk0x005310d0*>(settings)->Unk0x005310d0(p_key);
        reinterpret_cast<CUnk0x005310f0*>(settings)->Unk0x005310f0(p_value);
        break;
    }
}

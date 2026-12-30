// How a form puts the two volumes of its controls into the settings. The names are ours.

class CUnkScriptSpeaker {
public:
    CUnkScriptSpeaker(); // mission_compiler.cpp
    static CUnkScriptSpeaker* Get()
    {
        extern CUnkScriptSpeaker* g_unk0x0065bbf0;
        if (!g_unk0x0065bbf0) {
            g_unk0x0065bbf0 = new CUnkScriptSpeaker;
        }
        return g_unk0x0065bbf0;
    }

    char m_unk0x00[0x50];
};

class CUnkVolumes {
public:
    void Unk0x004e8710(int* p_first, int* p_second, int p_firstVolume, int p_secondVolume); // menu_sound_settings.cpp
};

class CUnk0x00531550 {
public:
    void Unk0x00531550(const int& p_value); // small_methods.cpp

    char m_unk0x00[0xb0];
    int m_unk0xb0; // 0xb0
    int m_unk0xb4; // 0xb4
};

class CUnk0x005314f0 {
public:
    void Unk0x005314f0(const int& p_value); // small_methods.cpp
};

class CUnk0x00531510 {
public:
    void Unk0x00531510(const int& p_value); // small_methods.cpp
};

class CUnk0x00531530 {
public:
    void Unk0x00531530(const int& p_value); // small_methods.cpp
};

class CUnk0x0054ba70 {
public:
    int Unk0x0054b1e0(int p_value); // control_casts.cpp
};

class CLeaf0x0054b210 {
public:
    int Unk0x0054b210(int p_unk); // leaf_getters_100b.cpp
};

// A type record of NetImmerse, under the name the other files give it.
class CUnk0x0051e0a0 {
public:
    const char* m_name;
    const CUnk0x0051e0a0* m_parent;
};

extern CUnk0x0051e0a0 g_unk0x0065aa20; // the type of a list

class CUnkChoiceList {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual const CUnk0x0051e0a0* GetType() const; // vtable+0x3c

    char m_unk0x04[0x43c - 4];
    int m_chosen; // 0x43c
};

static inline bool IsChoiceList(const CUnkChoiceList* p_object)
{
    for (const CUnk0x0051e0a0* type = p_object->GetType(); type; type = type->m_parent) {
        if (type == &g_unk0x0065aa20) {
            return true;
        }
    }
    return false;
}

static inline CUnkChoiceList* CastChoiceList(CUnkChoiceList* p_object)
{
    return p_object ? (IsChoiceList(p_object) ? p_object : 0) : 0;
}

class CUnkButtonForm {
public:
    int Unk0x0054b730(); // window_button_handlers.cpp
    int Unk0x0054b8d0(); // window_button_handlers.cpp
};

class CUnkVolumeForm : public CUnkButtonForm {
public:
    void Unk0x0054bbf0();

    char m_unk0x00[0x2c4];
    char* m_unk0x2c4; // 0x2c4
};

// FUNCTION: KNIGHTRIDER 0x0054bbf0
void CUnkVolumeForm::Unk0x0054bbf0()
{
    CUnk0x00531550* settings = reinterpret_cast<CUnk0x00531550*>(m_unk0x2c4 + 0xcc);
    int first = settings->m_unk0xb4;
    int second = settings->m_unk0xb0;
    reinterpret_cast<CUnkVolumes*>(CUnkScriptSpeaker::Get())
        ->Unk0x004e8710(&first, &second, Unk0x0054b730(), Unk0x0054b8d0());
    int chosen = first;
    settings->Unk0x00531550(chosen);
}

static inline void PutFirstList(CUnk0x00531550* p_settings, int p_value)
{
    p_settings->Unk0x00531550(p_value);
}

static inline void PutSecondList(CUnk0x00531530* p_settings, int p_value)
{
    p_settings->Unk0x00531530(p_value);
}

class CUnkSoundForm : public CUnkButtonForm {
public:
    void Unk0x0054b540();

    char m_unk0x00[0x2c4];
    char* m_settings; // 0x2c4
    char m_unk0x2c8[0x2fc - 0x2c8];
    CUnkChoiceList* m_firstList; // 0x2fc
    char m_unk0x300[0x310 - 0x300];
    CUnkChoiceList* m_secondList; // 0x310
};

// Puts what the two sliders and the two lists of the sound options say into the settings and lets them be heard.
// FUNCTION: KNIGHTRIDER 0x0054b540
void CUnkSoundForm::Unk0x0054b540()
{
    reinterpret_cast<CUnk0x005314f0*>(m_settings + 0xcc)->Unk0x005314f0(Unk0x0054b730());
    reinterpret_cast<CUnk0x00531510*>(m_settings + 0xcc)->Unk0x00531510(Unk0x0054b8d0());
    PutFirstList(reinterpret_cast<CUnk0x00531550*>(m_settings + 0xcc),
        reinterpret_cast<CUnk0x0054ba70*>(this)->Unk0x0054b1e0(CastChoiceList(m_firstList)->m_chosen));
    PutSecondList(reinterpret_cast<CUnk0x00531530*>(m_settings + 0xcc),
        reinterpret_cast<CLeaf0x0054b210*>(this)->Unk0x0054b210(CastChoiceList(m_secondList)->m_chosen));
    int first = reinterpret_cast<CUnk0x0054ba70*>(this)->Unk0x0054b1e0(CastChoiceList(m_firstList)->m_chosen);
    int second = reinterpret_cast<CLeaf0x0054b210*>(this)->Unk0x0054b210(CastChoiceList(m_secondList)->m_chosen);
    reinterpret_cast<CUnkVolumes*>(CUnkScriptSpeaker::Get())
        ->Unk0x004e8710(&first, &second, Unk0x0054b730(), Unk0x0054b8d0());
}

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

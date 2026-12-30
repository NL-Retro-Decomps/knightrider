// Switching one named option of a form on or off from a line of text: the name followed by a flag of two
// characters. The names are ours.

#include "davi_string.h"

class CUnkFlaggedNames {
public:
    bool Unk0x0053a3c0(const DaviString& p_name); // pair_searches.cpp
};

class CUnkNamedOptions {
public:
    void Unk0x0053a450(const DaviString& p_name); // option_readers_and_curves.cpp
    void Unk0x0053a4f0(const DaviString& p_name); // option_readers_and_curves.cpp
};

class CUnk0x0053bbc0 {
public:
    void Unk0x0053bbc0(); // small_methods.cpp
};

class CUnk0x0053bbd0 {
public:
    void Unk0x0053bbd0(); // small_methods.cpp
};

struct CUnkOptionSettings {
    char m_unk0x00[0x1ec];
    char m_names; // 0x1ec
};

class CUnkOptionForm {
public:
    void Unk0x005432c0(const DaviString& p_line);

    char m_unk0x00[0x2c4];
    CUnkOptionSettings* m_settings; // 0x2c4
    void* m_sound;                  // 0x2c8
};

// FUNCTION: KNIGHTRIDER 0x005432c0
void CUnkOptionForm::Unk0x005432c0(const DaviString& p_line)
{
    unsigned short length = static_cast<unsigned short>(p_line.Length());
    if (length >= 3) {
        DaviString name = p_line.Mid(0, length - 2);
        bool on = p_line.Mid(static_cast<unsigned short>(p_line.Length()) - 2, -1).ToBool();
        char* names = &m_settings->m_names;
        if (reinterpret_cast<CUnkFlaggedNames*>(names)->Unk0x0053a3c0(name)) {
            if (on) {
                reinterpret_cast<CUnk0x0053bbc0*>(m_sound)->Unk0x0053bbc0();
                reinterpret_cast<CUnkNamedOptions*>(names)->Unk0x0053a450(name);
            }
            else {
                reinterpret_cast<CUnk0x0053bbd0*>(m_sound)->Unk0x0053bbd0();
                reinterpret_cast<CUnkNamedOptions*>(names)->Unk0x0053a4f0(name);
            }
        }
    }
}

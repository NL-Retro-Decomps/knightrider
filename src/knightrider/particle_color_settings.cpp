// Reading the colour settings of particle systems. The words are the game's; the names are ours.

#include "davi_rc_ptr.h"
#include "ini_file.h"

DaviString Unk0x004f63f0(int p_value);        // particle_setting_words.cpp
int Unk0x004f6490(const DaviString& p_text); // particle_setting_words.cpp

class CUnk0x004ee8e0 {
public:
    void Unk0x004ee8e0(); // small_forwards.cpp
};

// Its constructor is in leaf_methods_three.cpp.
class CUnkObject0x004ee6a0 : public CDaviRC {
public:
    CUnkObject0x004ee6a0();

    void Unk0x004ee900(IniSection* p_section);

    char m_unk0x08[0x2c - 0x08];
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004ee900
void CUnkObject0x004ee6a0::Unk0x004ee900(IniSection* p_section)
{
}
#pragma auto_inline(on)

class CUnkParticleColors {
public:
    void Unk0x004f6e10(void* p_unk, CDaviIniFile* p_settings);

    char m_unk0x00[0x28];
    CDaviRCPtr<CUnkObject0x004ee6a0> m_colors; // 0x28
    char m_unk0x2c[0x38 - 0x2c];
    int m_inherit; // 0x38
};

// FUNCTION: KNIGHTRIDER 0x004f6e10
void CUnkParticleColors::Unk0x004f6e10(void* p_unk, CDaviIniFile* p_settings)
{
    m_colors = new CUnkObject0x004ee6a0;
    IniSection* section = p_settings->FindSection("ParticleColors");
    if (section) {
        m_inherit = Unk0x004f6490(section->ReadString("InheritColors", Unk0x004f63f0(m_inherit)));
        m_colors->Unk0x004ee900(section);
    }
    else {
        reinterpret_cast<CUnk0x004ee8e0*>(m_colors.Get())->Unk0x004ee8e0();
    }
}

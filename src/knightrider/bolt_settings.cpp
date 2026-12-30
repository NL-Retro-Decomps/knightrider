// Reading two settings of a bolt effect. The words are the game's; the names are ours.

#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

struct CUnkDivided;
float Unk0x004ebfb0(float p_fallback, int p_count, const CUnkDivided* p_divided); // tiny_methods2.cpp
DaviString Unk0x004ebfd0(int p_value);                                            // leaf_methods_elements.cpp

class CUnkBoltSettings {
public:
    void Unk0x004ebff0(void* p_unk, int p_index, IniSection* p_section);
    void Unk0x004ebf60(CDaviSettingList* p_file, int p_index, IniSection* p_section);

    DaviString m_material; // 0x00
    float m_frequency;     // 0x04
};

// auto_inline is off so that the caller below calls this method, as the original does.
#pragma auto_inline(off)
// Does not match yet: other registers and another order of the pushes.
// FUNCTION: KNIGHTRIDER 0x004ebff0
void CUnkBoltSettings::Unk0x004ebff0(void* p_unk, int p_index, IniSection* p_section)
{
    float frequency = Unk0x004ebfb0(m_frequency, p_index, reinterpret_cast<const CUnkDivided*>(p_section));
    m_frequency = p_section->GetFloat("Frequency", frequency);
    m_material = p_section->ReadString("CloneMaterialFrom", Unk0x004ebfd0(p_index));
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x004ebf60
void CUnkBoltSettings::Unk0x004ebf60(CDaviSettingList* p_file, int p_index, IniSection* p_section)
{
    CDaviSettingCategory* skin;
    {
        DaviString name = DaviString::Format("BoltSkin%d", p_index);
        skin = p_file->Unk0x004dc210(name.Text());
    }
    Unk0x004ebff0(skin, p_index, p_section);
}

// The settings of one skin as they are before the file is read.
struct CUnkBoltSkinDefaults {
    CUnkBoltSkinDefaults() : m_frequency(20.0f) {}

    DaviString m_material; // 0x00
    float m_frequency;     // 0x04
};

// Puts the two settings of a skin and their help texts in the file.
// FUNCTION: KNIGHTRIDER 0x004ec070
void Unk0x004ec070(CDaviSettingList* p_file, int p_index, const CUnkDivided* p_divided)
{
    CDaviSettingCategory* skin;
    {
        DaviString name = DaviString::Format("BoltSkin%d", p_index);
        skin = p_file->Unk0x004dc210(name.Text());
    }
    CUnkBoltSkinDefaults defaults;
    reinterpret_cast<CDaviSettingInfo*>(
        reinterpret_cast<IniSection*>(skin)->FindOrAddFloat(
            "Frequency", Unk0x004ebfb0(defaults.m_frequency, p_index, p_divided), 2))
        ->Unk0x004b9a60(
            "Update frequencey; the number of times per second this skin X copies the vertices of skin "
            "X-1. The higher the skin number (X) the lower the frequency should be.");
    skin->Unk0x004dca10("CloneMaterialFrom", Unk0x004ebfd0(p_index).Text())
        ->Unk0x004b9a60(
            "References a piece of geometry whose material is used for this skin. Note: the name is "
            "not the name of the node, but the value of the 'EffectName' setting in the userdata of a "
            "(child)node.");
}

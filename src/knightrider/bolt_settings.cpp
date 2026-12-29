// Reading two settings of a bolt effect. The words are the game's; the names are ours.

#include "davi_string.h"
#include "ini_file.h"

struct CUnkDivided;
float Unk0x004ebfb0(float p_fallback, int p_count, const CUnkDivided* p_divided); // tiny_methods2.cpp
DaviString Unk0x004ebfd0(int p_value);                                            // leaf_methods_elements.cpp

class CUnkBoltSettings {
public:
    void Unk0x004ebff0(void* p_unk, int p_index, IniSection* p_section);

    DaviString m_material; // 0x00
    float m_frequency;     // 0x04
};

// Does not match yet: other registers and another order of the pushes.
// FUNCTION: KNIGHTRIDER 0x004ebff0
void CUnkBoltSettings::Unk0x004ebff0(void* p_unk, int p_index, IniSection* p_section)
{
    float frequency = Unk0x004ebfb0(m_frequency, p_index, reinterpret_cast<const CUnkDivided*>(p_section));
    m_frequency = p_section->GetFloat("Frequency", frequency);
    m_material = p_section->ReadString("CloneMaterialFrom", Unk0x004ebfd0(p_index));
}

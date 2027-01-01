// Gives the light of a vehicle another colour, at once or slowly. CVehicleLighting is the game's name (from its RTTI), the
// others are ours.

#include "vehicle_lighting.h"

#pragma auto_inline(off)
// A colour that is too bright is made darker. The three factors are those of the brightness of a colour.
// FUNCTION: KNIGHTRIDER 0x00510880
void CVehicleLighting::Unk0x00510880(const CUnkTriple3& p_colour, float p_level)
{
    m_colour = p_colour;
    if (m_rangeInUse) {
        CUnkTriple3 colour = p_colour;
        float grey = colour.Grey();
        if (grey > m_range.m_low) {
            float by = m_range.At(grey);
            colour.m_x = by * colour.m_x;
            colour.m_y = by * colour.m_y;
            colour.m_z = by * colour.m_z;
        }
        if (m_ambient == 1) {
            m_light->SetAmbient(colour);
        }
        m_light->SetDimmer(p_level);
    }
    else {
        if (m_ambient == 1) {
            m_light->SetAmbient(p_colour);
        }
        m_light->SetDimmer(p_level);
    }
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x00510bd0
void CVehicleLighting::Unk0x00510bd0(const CUnkTriple3& p_colour, float p_time)
{
    if (m_fades && !m_first) {
        float left = m_fadeTime - p_time;
        if (left >= 0.01f && !(p_colour == m_wanted)) {
            m_fade.Start(left);
            Unk0x00510a20(m_start, m_startLevel);
            m_wanted = p_colour;
            m_wantedLevel = Unk0x00510810(&m_wanted.m_x);
            return;
        }
    }
    Unk0x00510880(p_colour, Unk0x00510810(&p_colour.m_x));
    m_wanted = p_colour;
    m_fade.Start(g_unk0x00613b5c);
    m_first = false;
}

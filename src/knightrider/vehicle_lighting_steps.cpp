// What the lighting of a vehicle does in each step: it looks for the colour of the ground, and fades to it.
// CVehicleLighting is the game's name (from its RTTI), the others are ours.

#include "vehicle_lighting.h"

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

static inline float Clamp(float p_value)
{
    if (p_value < 0.0f) {
        return 0.0f;
    }
    if (p_value > g_unk0x0060e420) {
        return g_unk0x0060e420;
    }
    return p_value;
}

// Takes the colour of the ground below a place, but not when the vehicle is less than ten units away from where the
// last one was found.
// FUNCTION: KNIGHTRIDER 0x00510cd0
void CVehicleLighting::Unk0x00510cd0(
    const CUnkFollowState* p_state, const CUnkTriple3* p_place, CUnkDrawContext* p_context)
{
    if (m_looks || (*p_place - m_place).SquaredLength() > 100.0f) {
        CDaviGameLevelVizMgr* vizMgr = p_context->m_level->m_vizMgr;
        if (vizMgr) {
            CUnkColour4 found;
            CUnkTriple3 place;
            bool flag; // not used
            vizMgr->Unk0x4c(p_place, &found, &flag, &place, p_state);
            if (m_vertexColor != 1.0f) {
                found *= m_vertexColor;
                if (found.m_r > g_unk0x0060e420) {
                    found /= found.m_r;
                }
                if (found.m_g > g_unk0x0060e420) {
                    found /= found.m_g;
                }
                if (found.m_b > g_unk0x0060e420) {
                    found /= found.m_b;
                }
            }
            if (found.Sum() < DarkestSum()) {
                found = m_darkest;
            }
            CUnkTriple3 colour(found.m_r, found.m_g, found.m_b);
            if (m_first || !(colour == m_wanted)) {
                Unk0x00510bd0(colour, p_context->Step());
            }
            SetPlace(place);
        }
    }
}

// Moves the colour and its level on, from the start to what is wanted.
// FUNCTION: KNIGHTRIDER 0x00510f10
void CVehicleLighting::Unk0x00510f10(CUnkDrawContext* p_context)
{
    if (m_fade.m_length != g_unk0x00613b5c) {
        if (m_fade.Step(p_context->m_time)) {
            float start = Clamp(m_fade.m_part);
            float wanted = g_unk0x0060e420 - start;
            Unk0x00510880(
                CUnkTriple3(
                    m_wanted.m_x * wanted + m_start.m_x * start,
                    m_wanted.m_y * wanted + m_start.m_y * start,
                    m_wanted.m_z * wanted + m_start.m_z * start
                ),
                m_wantedLevel * wanted + m_startLevel * start
            );
        }
        else {
            m_fade.Start(g_unk0x00613b5c);
            Unk0x00510880(m_wanted, m_wantedLevel);
        }
    }
}

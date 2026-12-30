#include "davi_game_object_water.h"

extern const float g_unk0x00613b5c; // -1.0

void Unk0x0052c210(); // sine_table_and_controls.cpp

// FUNCTION: KNIGHTRIDER 0x0052c100
CDaviGameObjectWater::CDaviGameObjectWater(void* p_name, void* p_type, float p_a, float p_b, float p_c, float p_d)
    : CDaviGameObject(p_name, p_type), m_unk0xc4(p_b), m_unk0xc8(g_unk0x00613b5c), m_unk0xcc(1.0f), m_unk0xd0(true),
      m_unk0xe4(0), m_unk0xe8(p_b), m_unk0xec(p_a), m_unk0xf0(p_c), m_unk0xf4(p_d)
{
    Unk0x0052c210();
}

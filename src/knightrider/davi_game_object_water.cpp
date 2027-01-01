#include "davi_game_object_water.h"

// FUNCTION: KNIGHTRIDER 0x0052c100
CDaviGameObjectWater::CDaviGameObjectWater(void* p_name, void* p_type, float p_waveAmp, float p_waveTime,
    float p_wavePeriodX, float p_wavePeriodY)
    : CDaviGameObject(p_name, p_type), m_countdown(p_waveTime), m_now(0.0f), m_waveTime(p_waveTime),
      m_waveAmp(p_waveAmp), m_wavePeriodX(p_wavePeriodX), m_wavePeriodY(p_wavePeriodY)
{
    Unk0x0052c210();
}

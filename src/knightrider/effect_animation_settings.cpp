// Reading how an effect plays an animation. CEffectAnimationController is the game's name (from its RTTI), the others
// are ours. The setting names are the program's texts.

#include "davi_setting.h"
#include "effect_animation_controller.h"
#include "effect_node_controller.h"
#include "ini_file.h"

#include <string.h>

// GLOBAL: KNIGHTRIDER 0x0063e9d8
const char* g_unk0x0063e9d8 = "NoType";

// GLOBAL: KNIGHTRIDER 0x0063e9dc
const char* g_unk0x0063e9dc = "Forwards";

// GLOBAL: KNIGHTRIDER 0x0063e9e0
const char* g_unk0x0063e9e0 = "Backwards";

// GLOBAL: KNIGHTRIDER 0x0063e9e4
const char* g_unk0x0063e9e4 = "Looped";

// GLOBAL: KNIGHTRIDER 0x0063e9e8
const char* g_unk0x0063e9e8 = "AnimType";

// GLOBAL: KNIGHTRIDER 0x0063e9ec
const char* g_unk0x0063e9ec = "Start";

// GLOBAL: KNIGHTRIDER 0x0063e9f0
const char* g_unk0x0063e9f0 = "Duration";

// GLOBAL: KNIGHTRIDER 0x0063e9f4
const char* g_unk0x0063e9f4 = "UseGameTime";

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0
extern const float g_unk0x00613d60; // float_constants.cpp: 30.0, the frames in a second
extern const float g_unk0x006199f4; // float_constants.cpp: the largest float

class CEffect {
public:
    void Unk0x004e9050(bool p_on, bool p_children); // scene_object_casts.cpp
};

static inline int Compare(const DaviString& p_text, const char* p_other)
{
    return strcmpi(p_text.Text(), p_other);
}

// The start and the duration are in frames, of which there are 30 in a second. "LifeTime" is the older name for
// "StopDelay" (LIKELY: it only gives the default). With "UseGameTime", which is the default, the other settings of the
// type are not read.
// FUNCTION: KNIGHTRIDER 0x004e9fc0
void CEffectAnimationController::Unk0x004e9fc0(CDaviIniFile* p_file, void* p_state)
{
    IniSection* section = reinterpret_cast<IniSection*>(
        reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210("Animation"));
    float lifeTime = section->GetFloat("LifeTime", m_stopDelay);
    m_stopDelay = lifeTime;
    m_stopDelay = section->GetFloat("StopDelay", lifeTime);
    m_maxTime = section->GetFloat("MaxAnimationTime", m_maxTime);
    if (m_stopDelay < 0.0f) {
        m_stopDelay = 0.0f;
    }
    m_stopProgressive = section->GetBool("StopDelayProgressive", m_stopProgressive);
    m_startDelay = section->GetFloat("StartDelay", m_startDelay);
    if (m_startDelay < 0.0f) {
        m_startDelay = 0.0f;
    }
    m_startProgressive = section->GetBool("StartDelayProgressive", m_startProgressive);
    bool enabled = m_on;
    enabled = section->GetBool("Enabled", enabled);
    if (enabled) {
        if (m_startDelay > 0.0f) {
            m_phase = c_phaseIn;
            m_countdown.Start(m_startDelay);
        }
        else {
            m_phase = c_phaseFull;
            m_fullTime = 0.0f;
            m_countdown.Start(g_unk0x00613b5c);
        }
    }
    else {
        m_phase = c_phaseGone;
    }
    reinterpret_cast<CEffect*>(this)->Unk0x004e9050(m_phase != c_phaseGone, false);
    int cycle = section->GetInt("CycleType", 0);
    if (cycle < 0 || cycle > 2) {
        cycle = 0;
    }
    float frequency = section->GetFloat("Frequency", 1.0f);
    if (frequency <= 0.0001f) {
        frequency = 1.0f;
    }
    for (int i = 0; i < m_controllers.m_count; i++) {
        CUnkNodeController* controller = m_controllers.m_items[i];
        controller->SetCycle(cycle);
        controller->m_frequency = frequency;
        controller->Unk0x2c(-g_unk0x006199f4);
    }
    m_active = section->GetBool("UpdateAlways", m_active);
    bool useGameTime = section->GetBool(g_unk0x0063e9f4, true);
    if (useGameTime == true) {
        m_type = c_animationGameTime;
    }
    else {
        DaviString type = section->ReadString(g_unk0x0063e9e8, g_unk0x0063e9d8);
        if (Compare(type, g_unk0x0063e9dc) == 0) {
            m_type = c_animationForwards;
        }
        else if (Compare(type, g_unk0x0063e9e0) == 0) {
            m_type = c_animationBackwards;
        }
        else if (Compare(type, g_unk0x0063e9e4) == 0) {
            m_type = c_animationLooped;
        }
        else {
            m_type = c_animationStill;
        }
        int start = section->GetInt(g_unk0x0063e9ec, 0);
        if (start < 0) {
            start = 0;
        }
        m_start = start * (g_unk0x0060e420 / g_unk0x00613d60);
        int duration = section->GetInt(g_unk0x0063e9f0, 2);
        if (duration < 2) {
            duration = 2;
        }
        m_end = (duration - 1) * (g_unk0x0060e420 / g_unk0x00613d60) + m_start;
        m_time = m_start / frequency;
        if (m_type == c_animationBackwards) {
            m_time = m_end / frequency;
        }
    }
    m_running = true;
}

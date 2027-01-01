// Reading how the object of a time controller plays its animation. The setting names are the program's texts, the other
// names are ours. effect_animation_settings.cpp does nearly the same for an effect.

#include "davi_setting.h"
#include "effect_node_controller.h"
#include "ini_file.h"

#include <string.h>

// GLOBAL: KNIGHTRIDER 0x0064347c
const char* g_unk0x0064347c = "NoType";

// GLOBAL: KNIGHTRIDER 0x00643480
const char* g_unk0x00643480 = "Forwards";

// GLOBAL: KNIGHTRIDER 0x00643484
const char* g_unk0x00643484 = "Backwards";

// GLOBAL: KNIGHTRIDER 0x00643488
const char* g_unk0x00643488 = "Looped";

// GLOBAL: KNIGHTRIDER 0x0064348c
const char* g_unk0x0064348c = "AnimType";

// GLOBAL: KNIGHTRIDER 0x00643490
const char* g_unk0x00643490 = "Start";

// GLOBAL: KNIGHTRIDER 0x00643494
const char* g_unk0x00643494 = "Duration";

// GLOBAL: KNIGHTRIDER 0x00643498
const char* g_unk0x00643498 = "UseGameTime";

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0
extern const float g_unk0x00615fa8; // float_constants.cpp: 30.0, the frames in a second
extern const float g_unk0x006199f4; // float_constants.cpp: the largest float

class CAppGameObjectDedicated {
public:
    void Unk0x004b7b40(bool p_value); // small_defaults.cpp
};

// LIKELY the game's CGOTimeControllerAnimation: 0x0052d0e0, which makes the object of a CGOTimeControllerAnimationType,
// calls 0x0052d510 on what it makes.
class CUnkTimeAnimation {
public:
    void Unk0x0052d510(CDaviIniFile* p_file);

    enum {
        c_forwards = 0,
        c_backwards = 1,
        c_looped = 2,
        c_stopped = 3,
        c_gameTime = 4
    };

    char m_unk0x00[0xc4];
    CUnkNodeController** m_items; // 0xc4
    int m_count;                  // 0xc8
    char m_unk0xcc[0xd0 - 0xcc];
    bool m_on; // 0xd0
    char m_unk0xd1[0xd2 - 0xd1];
    bool m_updateAlways; // 0xd2
    char m_unk0xd3[0xe4 - 0xd3];
    float m_lifeTime; // 0xe4
    float m_time;     // 0xe8
    int m_mode;       // 0xec
    float m_first;    // 0xf0
    float m_last;     // 0xf4
};

static inline int Compare(const DaviString& p_text, const char* p_other)
{
    return strcmpi(p_text.Text(), p_other);
}

// The start and the duration are in frames, of which there are 30 in a second. With "UseGameTime", which is the default, the
// settings below it are not read.
// The original divides by "frequency" without a test. The same function for an effect (0x004e9fc0) replaces values up to
// 0.0001 by 1.0, and does not let "Start" be below 0 or "Duration" below 2; this one has no such limits.
// FUNCTION: KNIGHTRIDER 0x0052d510
void CUnkTimeAnimation::Unk0x0052d510(CDaviIniFile* p_file)
{
    IniSection* section =
        reinterpret_cast<IniSection*>(reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210("Animation"));
    m_on = section->GetBool("Enabled", true);
    m_lifeTime = section->GetFloat("LifeTime", 0.0f);
    int cycle = section->GetInt("cycleType", 0);
    if (cycle < 0 || cycle > 2) {
        cycle = 0;
    }
    float frequency = section->GetFloat("frequency", 1.0f);
    for (int i = 0; i < m_count; i++) {
        CUnkNodeController* controller = m_items[i];
        controller->SetCycle(cycle);
        controller->m_frequency = frequency;
        controller->Unk0x2c(-g_unk0x006199f4);
    }
    m_updateAlways = section->GetBool("UpdateAlways", false);
    reinterpret_cast<CAppGameObjectDedicated*>(this)->Unk0x004b7b40(true);
    bool useGameTime = section->GetBool(g_unk0x00643498, true);
    if (useGameTime == true) {
        m_mode = c_gameTime;
    }
    else {
        DaviString type = section->ReadString(g_unk0x0064348c, g_unk0x0064347c);
        if (Compare(type, g_unk0x00643480) == 0) {
            m_mode = c_forwards;
        }
        else if (Compare(type, g_unk0x00643484) == 0) {
            m_mode = c_backwards;
        }
        else if (Compare(type, g_unk0x00643488) == 0) {
            m_mode = c_looped;
        }
        else {
            m_mode = c_stopped;
        }
        int start = section->GetInt(g_unk0x00643490, 0);
        m_first = start * (g_unk0x0060e420 / g_unk0x00615fa8);
        int duration = section->GetInt(g_unk0x00643494, 0);
        m_last = (duration - 1) * (g_unk0x0060e420 / g_unk0x00615fa8) + m_first;
        m_time = m_first / frequency;
        if (m_mode == c_backwards) {
            m_time = m_last / frequency;
        }
    }
}

// A pair of sounds whose volumes follow a level, a fading effect and a load made of several steps. The names are
// ours.

#include "davi_rc_ptr.h"
#include "davi_rc.h"
#include "davi_string.h"

#include <math.h>

class CUnkFormSound {
public:
    void Unk0x004d3590(int p_volume); // voice_controls.cpp
    void Unk0x004d3680(int p_unk);
    void Unk0x004d36b0(); // window_button_handlers.cpp
};

class CUnk0x004d3640 {
public:
    void Unk0x004d3640(int p_volume);
};

struct CUnkSoundList {
    char m_unk0x00[0x1c];
    void** m_sounds; // 0x1c
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4; // car_settings.cpp

inline void* Sound(int p_index)
{
    return reinterpret_cast<CUnkSoundList*>(g_unk0x0065b5f4)->m_sounds[p_index];
}

class CUnkLevelPair {
public:
    void Unk0x004ff0c0(int p_unused);

    int m_unk0x00;
    int m_sound;    // 0x04
    bool m_active;  // 0x08
    float m_level;  // 0x0c
    float m_volumeFrom; // 0x10
    float m_volumeTo;   // 0x14
    float m_otherFrom;  // 0x18
    float m_otherTo;    // 0x1c
    bool m_playing;     // 0x20
    float m_threshold;  // 0x24
};

// Plays the loop above the threshold, with both volumes set by the level.
// Does not match yet: the sound is looked up in another order.
// FUNCTION: KNIGHTRIDER 0x004ff0c0
void CUnkLevelPair::Unk0x004ff0c0(int p_unused)
{
    if (!m_active) {
        return;
    }
    if (m_level > m_threshold) {
        reinterpret_cast<CUnkFormSound*>(Sound(m_sound))
            ->Unk0x004d3590(static_cast<int>((m_volumeTo - m_volumeFrom) * m_level + m_volumeFrom));
        reinterpret_cast<CUnk0x004d3640*>(Sound(m_sound))
            ->Unk0x004d3640(static_cast<int>((m_otherTo - m_otherFrom) * m_level + m_otherFrom));
        reinterpret_cast<CUnkFormSound*>(Sound(m_sound))->Unk0x004d3680(1);
        m_playing = true;
    }
    else {
        reinterpret_cast<CUnkFormSound*>(Sound(m_sound))->Unk0x004d36b0();
        m_playing = false;
    }
}

class CUnkTwinNames {
public:
    void Unk0x0040ad30();
};

class CUnkSceneNode {
public:
    void Unk0x0056af70(float p_time, bool p_unk); // maker_factory_methods.cpp
};

struct CUnkFrameTime {
    int m_unk0x00;
    float m_seconds; // 0x04
};

extern const float g_unk0x0060e420; // 1.0

class CUnkFadingEffect {
public:
    void Unk0x00409a80(const CUnkFrameTime* p_time);

    char m_unk0x00[0x24];
    CUnkSceneNode* m_animation; // 0x24
    char m_unk0x28[0x4c - 0x28];
    float m_delay;   // 0x4c
    bool m_running;  // 0x50
    bool m_turning;  // 0x51
    float m_angle;   // 0x54
};

// Does not match yet: the delay is counted down in another order.
// FUNCTION: KNIGHTRIDER 0x00409a80
void CUnkFadingEffect::Unk0x00409a80(const CUnkFrameTime* p_time)
{
    if (!m_running) {
        return;
    }
    if (m_delay > 0.0f) {
        m_delay -= p_time->m_seconds;
        if (m_delay < 0.0f) {
            m_delay = 0.0f;
            reinterpret_cast<CUnkTwinNames*>(this)->Unk0x0040ad30();
        }
    }
    if (m_animation) {
        if (m_turning) {
            m_animation->Unk0x0056af70(m_angle, true);
            m_angle += p_time->m_seconds * 0.2f;
            if (m_angle > g_unk0x0060e420) {
                m_angle -= g_unk0x0060e420;
            }
        }
        else {
            m_animation->Unk0x0056af70(0.0f, true);
        }
    }
}

// What the loader fills; 0x1c bytes, its constructor is not written yet.
class CUnkLoadSession : public CDaviRC {
public:
    CUnkLoadSession();

    char m_unk0x08[0x1c - 0x08];
};

class CUnkSessionHolder {
public:
    void Unk0x005533b0(CDaviRC* p_session); // leaf_methods_three.cpp
};

class CDaviSettingInfo {
public:
    void Unk0x004b9a60(const DaviString& p_help); // effect_target_settings.cpp
};

struct CUnkStepMessage {
    DaviString m_text;
    int m_unk0x04[2];
};

class CUnkStepLoader {
public:
    bool Unk0x00553440(const DaviString& p_path);
    bool Unk0x00553560(const DaviString& p_path, DaviString* p_text);
    bool Unk0x005535d0(DaviString* p_text);
    bool Unk0x00553d10();
    bool Unk0x00553da0(int p_first, CUnkLoadSession* p_session, int* p_failed);
    bool Unk0x00555260();

    char m_unk0x00[0x08];
    CUnkStepMessage* m_messages; // 0x08
    char m_unk0x0c[0x18 - 0x0c];
    DaviString m_path; // 0x18
    char m_unk0x1c[0x28 - 0x1c];
    CDaviRCPtr<CUnkLoadSession> m_session; // 0x28
};

#pragma auto_inline(off)
// Starts over with a new session and says what went wrong.
// FUNCTION: KNIGHTRIDER 0x00553d10
bool CUnkStepLoader::Unk0x00553d10()
{
    reinterpret_cast<CUnkSessionHolder*>(this)->Unk0x005533b0(m_session.Get());
    m_session = new CUnkLoadSession;
    int failed = 0;
    bool loaded = Unk0x00553da0(0, m_session.Get(), &failed);
    if (!loaded) {
        reinterpret_cast<CDaviSettingInfo*>(this)->Unk0x004b9a60(m_messages[failed].m_text);
    }
    return loaded;
}

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x00553560
bool CUnkStepLoader::Unk0x00553560(const DaviString& p_path, DaviString* p_text)
{
    return false;
}

// STUB: KNIGHTRIDER 0x005535d0
bool CUnkStepLoader::Unk0x005535d0(DaviString* p_text)
{
    return false;
}

// STUB: KNIGHTRIDER 0x00553da0
bool CUnkStepLoader::Unk0x00553da0(int p_first, CUnkLoadSession* p_session, int* p_failed)
{
    return false;
}

// STUB: KNIGHTRIDER 0x00555260
bool CUnkStepLoader::Unk0x00555260()
{
    return false;
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x00553440
bool CUnkStepLoader::Unk0x00553440(const DaviString& p_path)
{
    m_path = p_path;
    DaviString text;
    if (!Unk0x00553560(p_path, &text)) {
        return false;
    }
    if (!Unk0x005535d0(&text)) {
        return false;
    }
    if (!Unk0x00553d10()) {
        return false;
    }
    if (!Unk0x00555260()) {
        return false;
    }
    return true;
}

struct CUnkPulsedProperty {
    char m_unk0x00[0x50];
    float m_value; // 0x50
    int m_changes; // 0x54
};

class CUnkPulse {
public:
    void Unk0x00436c00(const CUnkFrameTime* p_time);

    CUnkSceneNode* Node() const { return m_hasNode ? m_node : 0; }

    char m_unk0x00[0x94];
    bool m_hasNode;        // 0x94
    CUnkSceneNode* m_node; // 0x98
    char m_unk0x9c[0xc8 - 0x9c];
    bool m_on;                       // 0xc8
    CUnkPulsedProperty* m_property;  // 0xcc
    bool m_halfWave;                 // 0xd0
    float m_phase;                   // 0xd4
    float m_high;                    // 0xd8
    float m_low;                     // 0xdc
    int m_unk0xe0;
    int m_unk0xe4;
    float m_speed; // 0xe8
};

extern float g_unk0x0065cca0; // LIKELY pi

// The property follows either the upper half of a sine or a whole, raised cosine.
// Does not match yet: the phase is moved on at another point.
// FUNCTION: KNIGHTRIDER 0x00436c00
void CUnkPulse::Unk0x00436c00(const CUnkFrameTime* p_time)
{
    if (!m_on) {
        return;
    }
    float angle = (g_unk0x0065cca0 + g_unk0x0065cca0) * m_phase;
    float wave;
    if (m_halfWave) {
        wave = static_cast<float>(sin(angle));
        if (wave < 0.0f) {
            wave = 0.0f;
        }
    }
    else {
        wave = g_unk0x0060e420 - (static_cast<float>(cos(angle)) + g_unk0x0060e420) * 0.5f;
    }
    float value = (m_high - m_low) * wave + m_low;
    m_phase += p_time->m_seconds * m_speed;
    m_property->m_value = value;
    m_property->m_changes++;
    Node()->Unk0x0056af70(-1.0f, true);
}


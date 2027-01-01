#ifndef EFFECT_FADER_H
#define EFFECT_FADER_H

// The part of an effect that makes its node fade away, some time after the effect hit something or became too old.
// All names are ours; what the times mean is in the setting names that 0x004f03d0 reads.

#include "countdown.h"
#include "davi_rc_ptr.h"

class CDaviGameState;
class CDaviIniFile;
struct CFloat50;
struct IniSection;
struct CUnkFadeInfo;

// An object of NetImmerse that counts its holders. It does not mark its count when it deletes itself.
struct CUnkCountedNode {
    virtual ~CUnkCountedNode();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkFadeStep {
    float m_now; // 0x00
};

// CONFIRMED that it holds the node: 0x004f0600 adds and releases references, 0x004f8de0 releases the last one. That the
// pointer and the countdown have constructors of their own is STRONGLY SUPPORTED: only so was the order of 0x004efe30
// found with an ordinary list of members.
class CUnkEffectFader {
public:
    CUnkEffectFader(); // small_states.cpp
    void Unk0x004efe90(int p_unk, CFloat50* p_world); // leaf_getters_100c.cpp: it hit something
    void Unk0x004efec0(const CUnkFadeStep* p_step); // effect_fade_steps.cpp: one step
    bool Unk0x004f0090(); // leaf_getters_50d.cpp: does it wait or fade
    void Unk0x004f00b0(); // effect_fade_steps.cpp: readies the node
    void Unk0x004f0280(); // small_states.cpp: starts
    void Unk0x004f0300(float p_value); // effect_updates.cpp: shows a value
    void Unk0x004f03d0(IniSection* p_section); // effect_settings.cpp
    void Unk0x004f0450(); // effect_fade_steps.cpp: the shared settings
    void Unk0x004f05d0(CDaviIniFile* p_file); // effect_updates.cpp
    void Unk0x004f0600(CDaviGameState* p_node, CDaviIniFile* p_file); // medium_passers.cpp
    void Unk0x004f0850(int p_unk, const CUnkFadeInfo* p_info); // effect_updates.cpp

    // Brings the part that is left up to date. The first step sets the end. Gives whether the time still runs.
    bool Run(float p_now)
    {
        bool running = true;
        if (m_countdown.m_length != g_unk0x00613b5c) {
            if (m_countdown.m_end == g_unk0x00613b5c) {
                m_countdown.m_end = p_now + m_countdown.m_length;
                m_countdown.m_left = 1.0f;
            }
            else if (p_now > m_countdown.m_end) {
                m_countdown.m_left = 0.0f;
                running = false;
            }
            else if (m_countdown.m_length > 0.0f) {
                m_countdown.m_left = (m_countdown.m_end - p_now) / m_countdown.m_length;
            }
            else {
                m_countdown.m_left = 0.0f;
            }
        }
        m_countdown.m_running = running;
        return running;
    }

    float Left() const { return m_countdown.m_left; }

    float m_maxTime;                    // 0x00
    float m_maxSinceHit;                // 0x04
    float m_delay;                      // 0x08
    float m_fadeTime;                   // 0x0c
    float m_startTime;                  // 0x10
    float m_firstHit;                   // 0x14
    float m_lastHit;                    // 0x18
    bool m_hit;                         // 0x1c
    bool m_enabled;                     // 0x1d
    bool m_ready;                       // 0x1e: the node can be made see-through
    bool m_finished;                    // 0x1f
    float m_shown;                      // 0x20
    CUnkCountdown m_countdown;          // 0x24: of the stage
    int m_stage;                        // 0x34: 1 waits, 2 fades
    CDaviRCPtr<CUnkCountedNode> m_node; // 0x38
};

#endif

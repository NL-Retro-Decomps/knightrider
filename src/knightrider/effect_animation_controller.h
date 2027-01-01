// An effect that plays the animation of a node and all below it. The class name CEffectAnimationController is the
// game's (from its RTTI). The other names are ours; what the members mean is in the setting names that 0x004e9fc0
// reads. The size is what the program passes to operator new.

#ifndef EFFECT_ANIMATION_CONTROLLER_H
#define EFFECT_ANIMATION_CONTROLLER_H

#include "countdown.h"

class CDaviIniFile;
class CEffectAnimationControllerType;
class CUnkNodeController;

struct CUnkEffectStep {
    float Now() const { return m_now; }

    float m_now;    // 0x00
    float m_passed; // 0x04: since the last step
};

struct EffectAnimationPart {
    char m_unk0x00[0x54];
    const CUnkEffectStep* m_step; // 0x54
};

// A DaviArray of counted pointers (davi_array.h). Only 0x004e9cf0 adds to it.
struct CUnkEffectControllers {
    CUnkNodeController** m_items; // 0x00
    int m_count;                  // 0x04
    int m_capacity;               // 0x08
};

// The phases of the effect.
enum {
    c_phaseIn = 0,
    c_phaseFull = 1,
    c_phaseOut = 2,
    c_phaseGone = 3
};

// How the time of the animation runs.
enum {
    c_animationForwards = 0,
    c_animationBackwards = 1,
    c_animationLooped = 2,
    c_animationStill = 3, // a type without a name of its own, and the other types once they are at the end
    c_animationGameTime = 4
};

class CEffectAnimationController {
public:
    CEffectAnimationController(void* p_unk, CEffectAnimationControllerType* p_type);

    void Unk0x004e9cf0(void* p_state, int p_level); // effect_controller_collecting.cpp
    void Unk0x004e9fc0(CDaviIniFile* p_file, void* p_state); // effect_animation_settings.cpp
    void Unk0x004ea370(); // effect_fading.cpp
    void Unk0x004ea3a0(); // effect_fading.cpp: starts the first phase
    void Unk0x004ea450(); // sibling_shapes.cpp: starts the last phase
    void Unk0x004ea500(); // effect_fading.cpp
    // Steps the phase and shows a time (sibling_shapes.cpp). The last is LIKELY no bool: 0x004ea810 passes an int for
    // it without a conversion.
    void Unk0x004ea5d0(float p_time, float p_now, unsigned char p_show);
    bool Unk0x004ea7c0(void* p_unk_a, void* p_unk_b);
    void Unk0x004ea7e0(const CUnkEffectStep* p_step);
    void Unk0x004ea810(const CUnkEffectStep* p_step); // effect_animation_stepping.cpp

    char m_unk0x00[0x34];
    EffectAnimationPart* m_unk0x34;
    char m_unk0x38[0xc4 - 0x38];
    bool m_on; // 0xc4
    char m_unk0xc5[0xd4 - 0xc5];
    CUnkEffectControllers m_controllers; // 0xd4
    bool m_active;                       // 0xe0: step also when the node is not drawn (LIKELY: "UpdateAlways")
    bool m_stopProgressive;              // 0xe1: the animation slows down in the last phase
    bool m_startProgressive;             // 0xe2: and speeds up in the first
    bool m_running;                      // 0xe3
    int m_phase;                         // 0xe4
    CUnkCountdown m_countdown;           // 0xe8: of the phase
    float m_stopDelay;                   // 0xf8
    float m_startDelay;                  // 0xfc
    float m_time;                        // 0x100: of the animation, before the frequency
    float m_maxTime;                     // 0x104: how long the middle phase takes; 0 or less for no end
    float m_fullTime;                    // 0x108: how long it has taken
    float m_lastStep;                    // 0x10c
    int m_type;                          // 0x110
    float m_start;                       // 0x114
    float m_end;                         // 0x118
};

#endif

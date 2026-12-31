// A new animation property over a float curve. The class names are the game's (from its RTTI); the members and
// their names are ours.

#include "davi_memory.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

#include <stdlib.h>

float Unk0x004de9a0(float p_low, float p_high);

class CUnkPowered {
public:
    void Unk0x004b83d0(float p_time); // effect_updates.cpp
};

class CUnkFloatCurve : public CDaviRC {
public:
    __forceinline float Start() const
    {
        float time = m_start;
        if (m_random) {
            srand(m_seed);
            time += Unk0x004de9a0(0.0f, m_duration);
            while (time > m_duration) {
                time -= m_duration;
            }
        }
        return time;
    }

    int m_unk0x08;
    float m_duration; // 0x0c
    bool m_unk0x10;
    bool m_random;  // 0x11
    bool m_forward; // 0x12
    bool m_playing; // 0x13
    int m_seed;     // 0x14
    float m_start;  // 0x18
};

struct CUnkFrameChoice {
    void Clear()
    {
        m_from = m_to = -1;
        m_part = -1.0f;
    }

    short m_from;
    short m_to;
    float m_part;
};

// VTABLE: KNIGHTRIDER 0x00612ed4
class CDaviGameObjectAnimationPropertyBase : public CDaviRC {
public:
    __forceinline CDaviGameObjectAnimationPropertyBase(CUnkFloatCurve* p_curve)
        : m_curve(p_curve), m_time(0.0f), m_forward(false), m_playing(false)
    {
        CUnkFloatCurve* curve = m_curve.Get();
        m_frame.Clear();
        m_playing = curve->m_playing;
        m_forward = curve->m_forward;
        m_time = curve->Start();
        reinterpret_cast<CUnkPowered*>(this)->Unk0x004b83d0(0.0f);
    }

    virtual CDaviGameObjectAnimationPropertyBase* VUnk0x04(CUnkFloatCurve* p_curve) = 0;

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }
    void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); }

    CDaviRCPtr<CUnkFloatCurve> m_curve; // 0x08
    CUnkFrameChoice m_frame;            // 0x0c
    float m_time;                       // 0x14
    bool m_forward;                     // 0x18
    bool m_playing;                     // 0x19
};

// VTABLE: KNIGHTRIDER 0x00612ee8
class CDaviGameObjectFloatAnimationProperty : public CDaviGameObjectAnimationPropertyBase {
public:
    __forceinline CDaviGameObjectFloatAnimationProperty(CUnkFloatCurve* p_curve) : CDaviGameObjectAnimationPropertyBase(p_curve) {}

    virtual CDaviGameObjectAnimationPropertyBase* VUnk0x04(CUnkFloatCurve* p_curve);
};

// FUNCTION: KNIGHTRIDER 0x004b8590
CDaviGameObjectAnimationPropertyBase* CDaviGameObjectFloatAnimationProperty::VUnk0x04(CUnkFloatCurve* p_curve)
{
    return new CDaviGameObjectFloatAnimationProperty(p_curve);
}

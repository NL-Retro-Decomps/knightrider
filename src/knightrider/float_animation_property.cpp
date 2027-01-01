// A new animation property over a float curve. The class names are the game's (from its RTTI); the members and
// their names are ours.

#include "davi_array.h"
#include "davi_memory.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#include <stdlib.h>

float Unk0x004de9a0(float p_low, float p_high);

extern int g_unk0x0063b08c; // sound_settings.cpp

class CUnkPowered {
public:
    void Unk0x004b83d0(float p_time); // effect_updates.cpp
};

class IniSection;

// The values, and how they are played.
// VTABLE: KNIGHTRIDER 0x00612efc
class CDaviGameObjectAnimationPropertyFloatData : public CDaviRC {
public:
    CDaviGameObjectAnimationPropertyFloatData()
        : m_duration(5.0f), m_smooth(true), m_random(false), m_forward(true), m_playing(true), m_seed(g_unk0x0063b08c),
          m_start(0.0f), m_unk0x1c(0)
    {
    }

    virtual void VUnk0x04(IniSection* p_section, int p_unk); // animation_float_values.cpp
    virtual int Unk0x004c5890();                             // trivial_methods.cpp: the number of values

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

    DaviString m_name; // 0x08
    float m_duration;  // 0x0c
    bool m_smooth;     // 0x10
    bool m_random;     // 0x11
    bool m_forward;    // 0x12
    bool m_playing;    // 0x13
    int m_seed;        // 0x14
    float m_start;     // 0x18
    int m_unk0x1c;     // 0x1c
    DaviArray<float> m_values; // 0x20
};

// SYNTHETIC: KNIGHTRIDER 0x004b87b0
// CDaviGameObjectAnimationPropertyFloatData::`scalar deleting destructor'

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
    __forceinline CDaviGameObjectAnimationPropertyBase(CDaviGameObjectAnimationPropertyFloatData* p_curve)
        : m_curve(p_curve), m_time(0.0f), m_forward(false), m_playing(false)
    {
        CDaviGameObjectAnimationPropertyFloatData* curve = m_curve.Get();
        m_frame.Clear();
        m_playing = curve->m_playing;
        m_forward = curve->m_forward;
        m_time = curve->Start();
        reinterpret_cast<CUnkPowered*>(this)->Unk0x004b83d0(0.0f);
    }

    virtual CDaviGameObjectAnimationPropertyBase* VUnk0x04(CDaviGameObjectAnimationPropertyFloatData* p_curve) = 0;

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }
    void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); }

    CDaviRCPtr<CDaviGameObjectAnimationPropertyFloatData> m_curve; // 0x08
    CUnkFrameChoice m_frame;            // 0x0c
    float m_time;                       // 0x14
    bool m_forward;                     // 0x18
    bool m_playing;                     // 0x19
};

// VTABLE: KNIGHTRIDER 0x00612ee8
class CDaviGameObjectFloatAnimationProperty : public CDaviGameObjectAnimationPropertyBase {
public:
    CDaviGameObjectFloatAnimationProperty();
    __forceinline CDaviGameObjectFloatAnimationProperty(CDaviGameObjectAnimationPropertyFloatData* p_curve) : CDaviGameObjectAnimationPropertyBase(p_curve) {}

    virtual CDaviGameObjectAnimationPropertyBase* VUnk0x04(CDaviGameObjectAnimationPropertyFloatData* p_curve);
};

// FUNCTION: KNIGHTRIDER 0x004b8590
CDaviGameObjectAnimationPropertyBase* CDaviGameObjectFloatAnimationProperty::VUnk0x04(CDaviGameObjectAnimationPropertyFloatData* p_curve)
{
    return new CDaviGameObjectFloatAnimationProperty(p_curve);
}

// With values of its own.
// FUNCTION: KNIGHTRIDER 0x004b86b0
CDaviGameObjectFloatAnimationProperty::CDaviGameObjectFloatAnimationProperty()
    : CDaviGameObjectAnimationPropertyBase(new CDaviGameObjectAnimationPropertyFloatData)
{
}

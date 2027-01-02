// Reading the particles of an effect and their animation. All names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "ini_file.h"

DaviString Unk0x004f63b0(int p_value);       // particle_setting_words.cpp
int Unk0x004f6440(const DaviString& p_text); // particle_setting_words.cpp

struct CUnkGlowKeys {
    char m_unk0x00[0x20];
    float* m_values; // 0x20
};

class CUnkGlowData {
public:
    virtual void V00();
    virtual void V04();
    virtual int Count();

    char m_unk0x04[0x20 - 0x04];
    float* m_values; // 0x20
};

// The animation of a texture's glow; its constructor is in maker_factory_methods.cpp.
class CDaviGameObjectFloatAnimationProperty : public CDaviRC {
public:
    CDaviGameObjectFloatAnimationProperty();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }
    void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); }

    CUnkGlowData* m_data; // 0x08
    short m_at;           // 0x0c
    short m_next;         // 0x0e
    float m_part;         // 0x10
    char m_unk0x14[0x1c - 0x14];
};

class CUnkReadThenDone {
public:
    void Unk0x004b8340(IniSection* p_section, void* p_unk); // tiny_calls2.cpp
};

class CUnkParticleSettings {
public:
    void Unk0x004f6a00(void* p_unk, CDaviIniFile* p_file);

    char m_unk0x00[0x0c];
    int m_most;     // 0x0c
    float m_first;  // 0x10
    CDaviRCPtr<CDaviGameObjectFloatAnimationProperty> m_animation; // 0x14
    char m_unk0x18[0x74 - 0x18];
    int m_kind;             // 0x74
    float m_timeMin;        // 0x78
    float m_timeMax;        // 0x7c
    float m_startSpeed;     // 0x80
    float m_endSpeed;       // 0x84
    float m_speedMin;       // 0x88
    float m_speedMax;       // 0x8c
    float m_startRadius;    // 0x90
    float m_endRadius;      // 0x94
    float m_radiusMin;      // 0x98
    float m_radiusMax;      // 0x9c
};

// FUNCTION: KNIGHTRIDER 0x004f6a00
void CUnkParticleSettings::Unk0x004f6a00(void* p_unk, CDaviIniFile* p_file)
{
    IniSection* rate = p_file->FindSection("ParticlesPerSecond");
    if (rate) {
        CDaviRCPtr<CDaviGameObjectFloatAnimationProperty> animation(new CDaviGameObjectFloatAnimationProperty);
        reinterpret_cast<CUnkReadThenDone*>(animation.Get())->Unk0x004b8340(rate, p_unk);
        if (animation->m_data->Count() > 1.0f) {
            m_animation = animation;
        }
        else {
            CUnkGlowData* data = animation->m_data;
            m_first = animation->m_next < 0
                          ? data->m_values[animation->m_at]
                          : (data->m_values[animation->m_next] - data->m_values[animation->m_at]) * animation->m_part +
                                data->m_values[animation->m_at];
        }
        m_most = static_cast<int>(rate->GetFloat("MaxParticles", static_cast<float>(m_most)));
    }
    IniSection* section = p_file->FindSection("ParticleAnimation");
    if (section) {
        m_kind = Unk0x004f6440(section->ReadString("Animation", Unk0x004f63b0(m_kind)));
        m_startSpeed = section->GetFloat("AnimationStartSpeed", m_startSpeed);
        m_endSpeed = section->GetFloat("AnimationEndSpeed", m_endSpeed);
        m_speedMin = section->GetFloat("AnimationSpeedVariationMin", m_speedMin);
        m_speedMax = section->GetFloat("AnimationSpeedVariationMax", m_speedMax);
        m_startRadius = section->GetFloat("AnimationStartRadius", m_startRadius);
        m_endRadius = section->GetFloat("AnimationEndRadius", m_endRadius);
        m_radiusMin = section->GetFloat("AnimationRadiusVariationMin", m_radiusMin);
        // The smallest variation is read twice: the second time into the largest one.
        m_radiusMax = section->GetFloat("AnimationRadiusVariationMin", m_radiusMin);
        m_timeMin = section->GetFloat("AnimationTimeDelayIntervalMin", m_timeMin);
        m_timeMax = section->GetFloat("AnimationTimeDelayIntervalMax", m_timeMax);
    }
}

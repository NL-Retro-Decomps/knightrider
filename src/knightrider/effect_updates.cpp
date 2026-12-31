// Short methods of the effects: what they do each step, their settings and a word for a launch direction. The class
// names CEffectAnimatedCorona, CEffectGlowableTexture and CEffectParticleSystem are the game's (from its RTTI) and
// are not declared here; the names below are ours.

#include "davi_string.h"
#include "ini_file.h"

#include "davi_rc.h"
#include "davi_rc_ptr.h"

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x004f2be0
DaviString Unk0x004f2be0(int p_value)
{
    switch (p_value) {
    case 1:
        return "CUSTOM_WS";
    case 2:
        return "CUSTOM_OS";
    case 3:
        return "DIRECTION";
    case 0:
        return "CAMERA";
    default:
        return "CAMERA";
    }
}

struct CUnkNamedEntry {
    char m_unk0x00[0x0c];
    DaviString m_value; // 0x0c
};

class CUnkNamedList {
public:
    int Unk0x004efb60(const DaviString& p_name);
    const DaviString& Unk0x004efe00(const DaviString& p_name);

    char m_unk0x00[8];
    CUnkNamedEntry** m_items; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x004efe00
const DaviString& CUnkNamedList::Unk0x004efe00(const DaviString& p_name)
{
    int index = Unk0x004efb60(p_name);
    if (index >= 0) {
        return m_items[index]->m_value;
    }
    return p_name;
}

class CUnkShownValue {
public:
    void Unk0x004f0300(float p_value);
    void Unk0x004f00b0();

    char m_unk0x00[0x20];
    float m_value; // 0x20
    char m_unk0x24[0x38 - 0x24];
    void* m_target; // 0x38
};

void Unk0x004f0340(void* p_target, float p_value);

// STUB: KNIGHTRIDER 0x004f00b0
void CUnkShownValue::Unk0x004f00b0()
{
}

// The run-time type of the scene graph's objects, a chain up to the root.
struct CUnkWalkType {
    const char* m_name;         // 0x00
    const CUnkWalkType* m_base; // 0x04
};

struct CUnkWalkControl {
    char m_unk0x00[0x50];
    float m_value; // 0x50
    int m_changes; // 0x54
};

class CUnkWalkThing {
public:
    virtual void v00();
    virtual const CUnkWalkType* GetType();

    CUnkWalkControl* Unk0x0056ae80(int p_kind);
};

class CUnkWalkGroup : public CUnkWalkThing {
public:
    char m_unk0x04[0xe4 - 0x04];
    CUnkWalkThing** m_children; // 0xe4
    int m_unk0xe8;
    unsigned int m_size; // 0xec
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp

static inline bool IsWalkType(CUnkWalkThing* p_object, const void* p_type)
{
    for (const CUnkWalkType* type = p_object->GetType(); type; type = type->m_base) {
        if (type == p_type) {
            return true;
        }
    }
    return false;
}

static inline CUnkWalkThing* AsWalkType(const void* p_type, CUnkWalkThing* p_object)
{
    return p_object ? (IsWalkType(p_object, p_type) ? p_object : 0) : 0;
}

// FUNCTION: KNIGHTRIDER 0x004f0340
void Unk0x004f0340(void* p_target, float p_value)
{
    CUnkWalkThing* thing = static_cast<CUnkWalkThing*>(p_target);
    CUnkWalkControl* control = thing->Unk0x0056ae80(3);
    if (control) {
        control->m_value = p_value;
        control->m_changes++;
    }
    CUnkWalkGroup* group = static_cast<CUnkWalkGroup*>(AsWalkType(&g_unk0x0065cdb0, thing));
    if (group) {
        for (unsigned int i = 0; i < group->m_size; i++) {
            if (group->m_children[i]) {
                Unk0x004f0340(group->m_children[i], p_value);
            }
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x004f0300
void CUnkShownValue::Unk0x004f0300(float p_value)
{
    if (p_value != m_value) {
        void* target = m_target;
        m_value = p_value;
        if (target) {
            Unk0x004f00b0();
            Unk0x004f0340(target, p_value);
        }
    }
}

class CUnk0x004f03d0 {
public:
    void Unk0x004f03d0(IniSection* p_section);
};

class CUnkFadingEffect {
public:
    void Unk0x004f05d0(CDaviIniFile* p_file);
    void Unk0x004f0450();
};

// STUB: KNIGHTRIDER 0x004f0450
void CUnkFadingEffect::Unk0x004f0450()
{
}

// FUNCTION: KNIGHTRIDER 0x004f05d0
void CUnkFadingEffect::Unk0x004f05d0(CDaviIniFile* p_file)
{
    IniSection* section = p_file->FindSection("EffectFade");
    if (section) {
        reinterpret_cast<CUnk0x004f03d0*>(this)->Unk0x004f03d0(section);
    }
    else {
        Unk0x004f0450();
    }
}

struct CUnkFadeValues {
    char m_unk0x00[0x50];
    float m_value; // 0x50
    float Value() const { return m_value; }
};

struct CUnkFadeHolder {
    char m_unk0x00[0x34];
    CUnkFadeValues* m_values; // 0x34
};

struct CUnkFadeInfo {
    char m_unk0x00[0x2c];
    bool m_has; // 0x2c
    char m_unk0x2d[3];
    CUnkFadeHolder* m_holder; // 0x30
};

class CUnkFader {
public:
    void Unk0x004f0280();
    void Unk0x004f0850(int p_unk, const CUnkFadeInfo* p_info);

    char m_unk0x00[0x10];
    float m_value; // 0x10
    char m_unk0x14[8];
    bool m_fading; // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x004f0850
void CUnkFader::Unk0x004f0850(int p_unk, const CUnkFadeInfo* p_info)
{
    if (p_info->m_has) {
        m_value = p_info->m_holder->m_values->Value();
    }
    else {
        m_value = -1.0f;
    }
    if (m_fading && !p_info->m_has) {
        Unk0x004f0280();
    }
}

// A counted object that deletes itself at once.
class CUnkPlainHeld {
public:
    virtual ~CUnkPlainHeld();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkPartSource {
    struct Entry {
        int m_unk0x00;
        CUnkPlainHeld* m_object; // 0x04
    };

    char m_unk0x00[0x24];
    Entry** m_list; // 0x24
};

struct CUnkPartSlot {
    int m_unk0x00;
    CDaviRCPtr<CUnkPlainHeld> m_held; // 0x04
};

class CUnkSteppedPart {
public:
    void Unk0x00502fe0(bool p_on);

    char m_unk0x00[0x10];
    bool m_on; // 0x10
    CUnkPartSource* m_source; // 0x14
    CUnkPartSlot* m_slot;     // 0x18
};

// FUNCTION: KNIGHTRIDER 0x00502fe0
void CUnkSteppedPart::Unk0x00502fe0(bool p_on)
{
    if (p_on == m_on) {
        return;
    }
    if (p_on) {
        CUnkPartSource::Entry* entry = *m_source->m_list;
        m_slot->m_held = entry ? entry->m_object : 0;
        m_on = true;
    }
    else {
        m_slot->m_held = 0;
        m_on = false;
    }
}

class CUnkSteppedParts {
public:
    void Unk0x004f0ec0(bool p_value);

    char m_unk0x00[0xd8];
    CUnkSteppedPart** m_items; // 0xd8
    int m_count;               // 0xdc
};

// FUNCTION: KNIGHTRIDER 0x004f0ec0
void CUnkSteppedParts::Unk0x004f0ec0(bool p_value)
{
    for (int i = 0; i < m_count; i++) {
        if (m_items[i]) {
            m_items[i]->Unk0x00502fe0(p_value);
        }
    }
}

class CUnkPowered {
public:
    void Unk0x004b83d0(float p_time);
};

// STUB: KNIGHTRIDER 0x004b83d0
void CUnkPowered::Unk0x004b83d0(float p_time)
{
}

struct CUnkStep {
    float m_unk0x00;
    float m_time; // 0x04
    float Time() const { return m_time; }
};

class CUnk0x004e99b0 {
public:
    void Unk0x004e99a0();
};

class CUnkCoronaEffect {
public:
    void Unk0x004eae10(const CUnkStep* p_step);
    void Unk0x004eae50();

    char m_unk0x00[0xc4];
    bool m_on; // 0xc4
    char m_unk0xc5[0xd4 - 0xc5];
    CUnkPowered* m_powered; // 0xd4
};

// FUNCTION: KNIGHTRIDER 0x004eae10
void CUnkCoronaEffect::Unk0x004eae10(const CUnkStep* p_step)
{
    if (m_on && m_powered) {
        m_powered->Unk0x004b83d0(p_step->Time());
        Unk0x004eae50();
    }
    reinterpret_cast<CUnk0x004e99b0*>(this)->Unk0x004e99a0();
}

class CUnkGlowEffect {
public:
    void Unk0x004f0f70(const CUnkStep* p_step);
    void Unk0x004f0f00();

    char m_unk0x00[0xc4];
    bool m_on; // 0xc4
    char m_unk0xc5[0xd4 - 0xc5];
    CUnkPowered* m_powered; // 0xd4
};

struct CUnkKeys {
    char m_unk0x00[0x20];
    float* m_values; // 0x20
};

// Where an effect is between two keys.
struct CUnkKeyCursor {
    char m_unk0x00[0x08];
    CUnkKeys* m_keys; // 0x08
    short m_index;    // 0x0c
    short m_next;     // 0x0e
    float m_blend;    // 0x10

    float Value() const
    {
        if (m_next < 0) {
            return m_keys->m_values[m_index];
        }
        float* from = &m_keys->m_values[m_index];
        return (m_keys->m_values[m_next] - *from) * m_blend + *from;
    }
};

// FUNCTION: KNIGHTRIDER 0x004f0f00
void CUnkGlowEffect::Unk0x004f0f00()
{
    CUnkKeyCursor* cursor = reinterpret_cast<CUnkKeyCursor*>(m_powered);
    bool on;
    if (cursor && cursor->Value() > 0.45f) {
        on = true;
    }
    else {
        on = false;
    }
    reinterpret_cast<CUnkSteppedParts*>(this)->Unk0x004f0ec0(on);
}

// FUNCTION: KNIGHTRIDER 0x004f0f70
void CUnkGlowEffect::Unk0x004f0f70(const CUnkStep* p_step)
{
    if (m_on && m_powered) {
        m_powered->Unk0x004b83d0(p_step->Time());
        Unk0x004f0f00();
    }
    reinterpret_cast<CUnk0x004e99b0*>(this)->Unk0x004e99a0();
}

class CUnkPlayer {
public:
    bool Unk0x004b8520() const;
};

class CUnkLaunchPad {
public:
    bool Unk0x004f13f0();

    char m_unk0x00[0x74];
    float m_wait; // 0x74
    int m_unk0x78;
    CUnkPlayer* m_player; // 0x7c
};

// FUNCTION: KNIGHTRIDER 0x004f13f0
bool CUnkLaunchPad::Unk0x004f13f0()
{
    if (m_wait > 0.01f) {
        return false;
    }
    if (!m_player) {
        return true;
    }
    return m_player->Unk0x004b8520() ? true : false;
}

class CUnkKeyedParticles {
public:
    bool Unk0x004f4da0(int p_key, int p_value);
    bool Unk0x004f4e60(int p_value);
    bool Unk0x004f8940(int p_value);

    char m_unk0x00[0xe4];
    int m_firstKey; // 0xe4
    char m_unk0xe8[8];
    int m_secondKey; // 0xf0
};

// STUB: KNIGHTRIDER 0x004f4e60
bool CUnkKeyedParticles::Unk0x004f4e60(int p_value)
{
    return false;
}

// STUB: KNIGHTRIDER 0x004f8940
bool CUnkKeyedParticles::Unk0x004f8940(int p_value)
{
    return false;
}

// FUNCTION: KNIGHTRIDER 0x004f4da0
bool CUnkKeyedParticles::Unk0x004f4da0(int p_key, int p_value)
{
    if (p_key == m_firstKey) {
        return Unk0x004f4e60(p_value);
    }
    if (p_key == m_secondKey) {
        return Unk0x004f8940(p_value);
    }
    return false;
}

class CUnkParticleMaker {
public:
    void Unk0x004f2720(IniSection* p_section, int* p_properties);
};

// STUB: KNIGHTRIDER 0x004f2720
void CUnkParticleMaker::Unk0x004f2720(IniSection* p_section, int* p_properties)
{
}

class CUnkParticleSource {
public:
    void Unk0x004f7280(int p_unk, CDaviIniFile* p_file);

    char m_unk0x00[8];
    CUnkParticleMaker* m_maker; // 0x08
    char m_unk0x0c[0x10];
    int m_properties; // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x004f7280
void CUnkParticleSource::Unk0x004f7280(int p_unk, CDaviIniFile* p_file)
{
    IniSection* section = p_file->FindSection("ParticleNiProperties");
    if (section) {
        m_maker->Unk0x004f2720(section, &m_properties);
    }
}

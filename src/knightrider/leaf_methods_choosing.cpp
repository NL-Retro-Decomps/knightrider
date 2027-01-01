// Small methods that choose a name, the next enabled entry, a steering part and others. CRaceMenuStateWindow is the
// game's name (from its RTTI); the other names and all member names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#include <math.h>

class CUnk0x00520050 {
public:
    DaviString Unk0x00520050(int p_level);
};

// FUNCTION: KNIGHTRIDER 0x00520050
DaviString CUnk0x00520050::Unk0x00520050(int p_level)
{
    switch (p_level) {
    case 0:
        return "low";
    case 1:
        return "medium";
    default:
        return "high";
    }
}

struct CUnkEntry0x004203f0 {
    char m_unk0x00[0x61];
    bool m_enabled; // 0x61
};

class CUnk0x004203f0 {
public:
    void Unk0x004203f0();

    char m_unk0x00[0xc4];
    CUnkEntry0x004203f0** m_items; // 0xc4
    int m_count;                   // 0xc8
    char m_unk0xcc[0x10];
    int m_current; // 0xdc
    int m_next;    // 0xe0
};

// FUNCTION: KNIGHTRIDER 0x004203f0
void CUnk0x004203f0::Unk0x004203f0()
{
    CUnkEntry0x004203f0** items = m_items;
    int start = m_current;
    m_next = start;
    do {
        ++m_next;
        m_next %= m_count;
    } while (!items[m_next]->m_enabled && m_next != start);
}

struct CUnkSteeringValues {
    char m_unk0x00[0x134];
    float m_unk0x134;
};

struct CUnkSteeringSettings {
    char m_unk0x00[0x14];
    CUnkSteeringValues* m_values; // 0x14
};

struct CUnkSteeringBody {
    char m_unk0x00[0xc4];
    CUnkSteeringSettings* m_settings; // 0xc4
};

struct CUnkSteeringControls {
    int m_unk0x00[2];
    CUnkSteeringBody* m_body; // 0x08
};

extern const float g_unk0x0060e420;

class CUnk0x005087f0 {
public:
    float Unk0x005087f0(float p_value);

    char m_unk0x00[0xdc];
    CUnkSteeringControls* m_controls; // 0xdc
    char m_unk0xe0[0x54];
    float m_unk0x134;
};

// FUNCTION: KNIGHTRIDER 0x005087f0
float CUnk0x005087f0::Unk0x005087f0(float p_value)
{
    float value = m_unk0x134;
    float limit = (g_unk0x0060e420 - static_cast<float>(fabs(value)))
                      * (m_controls->m_body->m_settings->m_values->m_unk0x134 - 0.15f)
                  + 0.15f;
    if (p_value > limit) {
        return g_unk0x0060e420;
    }
    return p_value / limit;
}

class CUnkStateTarget {
public:
    void Unk0x0041de70(void* p_unk);

    int m_unk0x00[5];
    bool m_unk0x14; // 0x14
};

class CUnkCounted0x0051d7c0 : public CDaviRC {
public:
    char m_unk0x08[0x0c];
    bool m_unk0x14; // 0x14
};

class CUnk0x0051d640 {
public:
    void Unk0x0051d640(int p_unused);
};

class CRaceMenuStateWindow {
public:
    void Unk0x0051d7c0(int p_unk);

    char m_unk0x00[0x0c];
    CDaviRCPtr<CUnkCounted0x0051d7c0> m_target; // 0x0c
    char m_unk0x10[0x20];
    int m_chosen; // 0x30
};

// FUNCTION: KNIGHTRIDER 0x0051d7c0
void CRaceMenuStateWindow::Unk0x0051d7c0(int p_unk)
{
    CDaviRCPtr<CUnkCounted0x0051d7c0> target = m_target;
    reinterpret_cast<CUnkStateTarget*>(target.Get())->Unk0x0041de70(reinterpret_cast<void*>(p_unk));
    if (target->m_unk0x14) {
        m_chosen = -1;
        reinterpret_cast<CUnk0x0051d640*>(this)->Unk0x0051d640(p_unk);
    }
}

class CKittVehicle {
public:
    void Unk0x00430790(const DaviString& p_name);
};

class CUnk0x004310c0 {
public:
    void Unk0x004310c0();

    char m_unk0x00[0x590];
    int m_count; // 0x590
};

// FUNCTION: KNIGHTRIDER 0x004310c0
void CUnk0x004310c0::Unk0x004310c0()
{
    if (++m_count % 3 == 0 && m_count > 0) {
        reinterpret_cast<CKittVehicle*>(this)->Unk0x00430790("TR02KITT02");
    }
}

class CUnkModeUser {
public:
    bool Unk0x004e9980() const;
};

class CUnkImage0x004f0fb0 {
public:
    virtual void V0();
    virtual void V1();
    virtual int Unk0x08();
};

struct CUnkImageHolder0x004f0fb0 {
    int m_unk0x00[2];
    CUnkImage0x004f0fb0* m_image; // 0x08
};

class CEffectGlowableTexture {
public:
    int Unk0x004f0fb0();

    char m_unk0x00[0xd4];
    CUnkImageHolder0x004f0fb0* m_holder; // 0xd4
    void* m_glowing;    // 0xd8: a row, of effect_glowing_shapes.cpp
    int m_glowingCount; // 0xdc
};

// FUNCTION: KNIGHTRIDER 0x004f0fb0
int CEffectGlowableTexture::Unk0x004f0fb0()
{
    if (!reinterpret_cast<CUnkModeUser*>(this)->Unk0x004e9980()) {
        if (!m_holder || !(static_cast<float>(m_holder->m_image->Unk0x08()) > g_unk0x0060e420) || m_glowingCount <= 0) {
            return 0;
        }
    }
    return 1;
}

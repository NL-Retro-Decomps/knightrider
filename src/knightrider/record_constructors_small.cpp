// Constructors of a few records and classes, and small methods. The class names that are not the game's RTTI names,
// and all member names, are ours.

#include "davi_rc.h"
#include "davi_string.h"
#include "zeroed.h"

class CUnk0x00401420 {
public:
    CUnk0x00401420();
    bool Unk0x004015a0();

    DaviString m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    CUnkPreset<float> m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20;
    int m_unk0x24;
};

// FUNCTION: KNIGHTRIDER 0x00401420
CUnk0x00401420::CUnk0x00401420()
    : m_unk0x04(0), m_unk0x08(0), m_unk0x0c(0), m_unk0x10(0), m_unk0x14(0), m_unk0x18(1.0f), m_unk0x1c(0),
      m_unk0x20(0), m_unk0x24(0)
{
}

// Divides the text at 0x00 into the lines at 0x04, when there is a font (0x10) and a width (0x14).
// STUB: KNIGHTRIDER 0x004015a0
bool CUnk0x00401420::Unk0x004015a0()
{
    return false;
}

struct CUnkQuad0x004898c0 {
    int Unk0x004898c0(const CUnkQuad0x004898c0& p_other) const;

    float m_x;
    float m_y;
    float m_z;
    float m_w;
};

// FUNCTION: KNIGHTRIDER 0x004898c0
int CUnkQuad0x004898c0::Unk0x004898c0(const CUnkQuad0x004898c0& p_other) const
{
    return m_x == p_other.m_x && m_y == p_other.m_y && m_z == p_other.m_z && m_w == p_other.m_w;
}

class CLeaf0x004c77b0 {
public:
    float Unk0x004c77b0();
};

class CUnk0x004c5e00 {
public:
    float Unk0x004c5e00();

    CLeaf0x004c77b0** m_items; // 0x00
    int m_count;               // 0x04
};

// FUNCTION: KNIGHTRIDER 0x004c5e00
float CUnk0x004c5e00::Unk0x004c5e00()
{
    float best = 0.0f;
    int count = m_count;
    for (int i = 0; i < count; i++) {
        float value = m_items[i]->Unk0x004c77b0();
        if (value > best) {
            best = value;
        }
    }
    return best;
}

class CUnkFormSound {
public:
    void Unk0x004d3680(int p_unk);
};

struct CUnkSoundBank0x004308a0 {
    char m_unk0x00[0x1c];
    CUnkFormSound** m_sounds; // 0x1c
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4;

class CUnk0x004308a0 {
public:
    void Unk0x004308a0(bool p_on);

    char m_unk0x000[0x3b4];
    int m_unk0x3b4;
    char m_unk0x3b8[0x68];
    int m_sound; // 0x420
    char m_unk0x424[0x14d];
    bool m_playing; // 0x571
};

// FUNCTION: KNIGHTRIDER 0x004308a0
void CUnk0x004308a0::Unk0x004308a0(bool p_on)
{
    if (p_on) {
        m_playing = !m_unk0x3b4;
        if (m_playing) {
            reinterpret_cast<CUnkSoundBank0x004308a0*>(g_unk0x0065b5f4)->m_sounds[m_sound]->Unk0x004d3680(0);
        }
    }
    else {
        m_playing = false;
    }
}

class CUnkLampState {
public:
    CUnkLampState();

    bool m_unk0x00;
    bool m_unk0x01;
    float m_unk0x04[5];
};

class CUnk0x0052a030 {
public:
    CUnk0x0052a030();

    int m_unk0x00[2];
};

struct CUnkNamedFlag0x0052a340 {
    CUnkNamedFlag0x0052a340() : m_unk0x04(0), m_unk0x08(false) {}

    DaviString m_name;
    int m_unk0x04;
    bool m_unk0x08;
};

class CAppGameObjectDedicatedType {
public:
    // VTABLE: KNIGHTRIDER 0x00616030
    class CModifier : public CDaviRC {
    public:
        CModifier();
        virtual ~CModifier();

        CUnkNamedFlag0x0052a340 m_unk0x08;
        CUnkLampState m_unk0x14;
        CUnk0x0052a030 m_unk0x2c;
    };
};

// FUNCTION: KNIGHTRIDER 0x0052a340
CAppGameObjectDedicatedType::CModifier::CModifier()
{
}

class CDaviGameObjectSPOSimWaitType;

class CDaviGameObjectWithPhysics {
public:
    CDaviGameObjectWithPhysics(void* p_unk, class CDaviGameObjectSPOStartEndType* p_type);
    virtual ~CDaviGameObjectWithPhysics();

    char m_unk0x04[0xd8];
};

class CDaviGameObjectSPOSimWait : public CDaviGameObjectWithPhysics {
public:
    CDaviGameObjectSPOSimWait(void* p_unk, CDaviGameObjectSPOSimWaitType* p_type);
    virtual ~CDaviGameObjectSPOSimWait();

    DaviString m_unk0xdc;
    char m_unk0xe0[0x14];
    bool m_unk0xf4;
    CUnkPreset<int> m_unk0xf8;
    int m_unk0xfc;
};

// FUNCTION: KNIGHTRIDER 0x0052aa00
CDaviGameObjectSPOSimWait::CDaviGameObjectSPOSimWait(void* p_unk, CDaviGameObjectSPOSimWaitType* p_type)
    : CDaviGameObjectWithPhysics(p_unk, reinterpret_cast<CDaviGameObjectSPOStartEndType*>(p_type)), m_unk0xf8(-1), m_unk0xfc(-1)
{
    m_unk0xf4 = false;
}

class CUnkObject0x0052e9e0 {
public:
    CUnkObject0x0052e9e0(int p_unk, void* p_owner);
    virtual ~CUnkObject0x0052e9e0();

    char m_unk0x04[0x118];
};

class CGOSoundTriggerType;

// VTABLE: KNIGHTRIDER 0x0060f400
class CGOSoundTrigger : public CUnkObject0x0052e9e0 {
public:
    CGOSoundTrigger(void* p_unk, CGOSoundTriggerType* p_type);
    virtual ~CGOSoundTrigger();

    int m_unk0x11c;
    int m_unk0x120;
    DaviString m_unk0x124;
    int m_unk0x128;
    DaviString m_unk0x12c;
};

// FUNCTION: KNIGHTRIDER 0x004268d0
CGOSoundTrigger::CGOSoundTrigger(void* p_unk, CGOSoundTriggerType* p_type)
    : CUnkObject0x0052e9e0(reinterpret_cast<int>(p_unk), p_type), m_unk0x11c(0), m_unk0x120(0), m_unk0x124("")
{
}

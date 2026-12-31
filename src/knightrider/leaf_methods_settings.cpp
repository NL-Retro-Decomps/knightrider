// Small methods: a sound's volume, two kept objects, two switches by a number, a list search, a particle's step and
// others. CEffectPhysics and CDebugMenuItemToggleList are the game's names (from its RTTI); the other names and all
// member names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

struct CUnkSoundSettings0x004d3640 {
    char m_unk0x00[0x38];
    bool m_on; // 0x38
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4;

class CUnk0x004d3640 {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void Unk0x0c(int p_volume);

    void Unk0x004d3640(int p_volume);

    char m_unk0x04[0x38];
    int m_volume; // 0x3c
};

// FUNCTION: KNIGHTRIDER 0x004d3640
void CUnk0x004d3640::Unk0x004d3640(int p_volume)
{
    if (p_volume != m_volume) {
        if (p_volume > 100) {
            p_volume = 100;
        }
        else if (p_volume < -100) {
            p_volume = -100;
        }
        if (reinterpret_cast<CUnkSoundSettings0x004d3640*>(g_unk0x0065b5f4)->m_on) {
            Unk0x0c(p_volume);
        }
        m_volume = p_volume;
    }
}

class CUnk0x005047d0 {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual CDaviRC* Unk0x3c();
    virtual CDaviRC* Unk0x40();

    void Unk0x005047d0();
    void Unk0x005049f0();

    char m_unk0x004[0x268];
    CDaviRCPtr<CDaviRC> m_first;  // 0x26c
    CDaviRCPtr<CDaviRC> m_second; // 0x270
};

// FUNCTION: KNIGHTRIDER 0x005047d0
void CUnk0x005047d0::Unk0x005047d0()
{
    m_first = Unk0x3c();
}

// FUNCTION: KNIGHTRIDER 0x005049f0
void CUnk0x005047d0::Unk0x005049f0()
{
    m_second = Unk0x40();
}

struct CUnkLimits {
    char m_unk0x00[0x34];
    int m_first;  // 0x34
    int m_second; // 0x38
};

class CUnkStatics0x005161f0 {
public:
    static CDaviRCPtr<CDaviRC> s_unk0x0065bc80;
};

inline CUnkLimits* Limits()
{
    return *reinterpret_cast<CUnkLimits**>(&CUnkStatics0x005161f0::s_unk0x0065bc80);
}

struct CUnkFlagged {
    char m_unk0x00[0x14];
    unsigned short m_flags; // 0x14
};

inline bool IsAtLeast(int p_value, int p_limit)
{
    if (p_value >= p_limit) {
        return true;
    }
    return false;
}

class CUnk0x00515640 {
public:
    void Unk0x00515640(int p_value);

    char m_unk0x00[0x40];
    int m_reached; // 0x40
    char m_unk0x44[0x20];
    CUnkFlagged* m_shown; // 0x64
};

// FUNCTION: KNIGHTRIDER 0x00515640
void CUnk0x00515640::Unk0x00515640(int p_value)
{
    bool reached = IsAtLeast(p_value, Limits()->m_first);
    int state = reached != 0;
    if (m_reached != state) {
        m_reached = state;
        if (m_shown) {
            if (!reached) {
                m_shown->m_flags |= 1;
            }
            else {
                m_shown->m_flags &= ~1;
            }
        }
    }
}

class CUnkMarkedList {
public:
    void Unk0x005069f0(bool p_marked);
};

struct CUnkMarkedOwner {
    char m_unk0x00[0xd0];
    CUnkMarkedList* m_list; // 0xd0
};

class CUnk0x00515680 {
public:
    void Unk0x00515680(int p_value);

    char m_unk0x00[0x38];
    CUnkMarkedOwner* m_owner; // 0x38
    int m_reached;            // 0x3c
};

// FUNCTION: KNIGHTRIDER 0x00515680
void CUnk0x00515680::Unk0x00515680(int p_value)
{
    bool reached = IsAtLeast(p_value, Limits()->m_second);
    int state = reached != 0;
    if (m_reached != state) {
        m_reached = state;
        m_owner->m_list->Unk0x005069f0(reached);
    }
}

class CUnk0x00421290 {
public:
    bool Unk0x00421290(unsigned int p_index);
};

class CDebugMenuItemToggleList {
public:
    void Unk0x00421240(const DaviString& p_name);

    int Find(const DaviString& p_name) const
    {
        int last = m_count - 1;
        for (int i = 0; i <= last; i++) {
            if (m_names[i] == p_name) {
                return i;
            }
        }
        return -1;
    }

    char m_unk0x00[0x98];
    DaviString* m_names; // 0x98
    int m_count;         // 0x9c
};

// FUNCTION: KNIGHTRIDER 0x00421240
void CDebugMenuItemToggleList::Unk0x00421240(const DaviString& p_name)
{
    reinterpret_cast<CUnk0x00421290*>(this)->Unk0x00421290(Find(p_name));
}

struct CUnkPoint0x004f4cd0 {
    float m_x;
    float m_y;
    float m_z;

    void Add(const CUnkPoint0x004f4cd0& p_other)
    {
        m_x += p_other.m_x;
        m_y += p_other.m_y;
        m_z += p_other.m_z;
    }
};

extern const float g_unk0x0060e420;

class CUnk0x004f4cd0 {
public:
    void Unk0x004f4cd0(const CUnkPoint0x004f4cd0& p_move, float p_size);

    CUnkPoint0x004f4cd0 m_position;
    float m_size;  // 0x0c
    float m_count; // 0x10
};

// FUNCTION: KNIGHTRIDER 0x004f4cd0
void CUnk0x004f4cd0::Unk0x004f4cd0(const CUnkPoint0x004f4cd0& p_move, float p_size)
{
    m_position.Add(p_move);
    float count = m_count;
    m_count = count + g_unk0x0060e420;
    if (p_size > m_size) {
        m_size = p_size;
    }
}

class CUnkHeld : public CDaviRC {};

class CUnkCallee0x004be8a0 {
public:
    void Unk0x004be8a0(int p_unk, CDaviRCPtr<CUnkHeld> p_held);
};

class CDaviGameState : public CDaviRC {
public:
    void Unk0x004beb00();
};

class CUnk0x0040dd60 {
public:
    void Unk0x0040dd60(void* p_unused);

    char m_unk0x00[0x0c];
    CDaviRCPtr<CDaviGameState> m_state; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x0040dd60
void CUnk0x0040dd60::Unk0x0040dd60(void* p_unused)
{
    CDaviRCPtr<CDaviGameState> state = m_state;
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(4, 0);
    state->Unk0x004beb00();
}

struct CFloat50;

class CLeaf0x004efe90 {
public:
    void Unk0x004efe90(int p_unk1, CFloat50* p_unk2);
};

class CEffectPhysics {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void Unk0x2c(int p_unk, const DaviString& p_name);

    void Unk0x004f8e90(int p_unk);

    char m_unk0x04[0x30];
    void* m_unk0x34;
    char m_unk0x38[0xa8];
    char m_sounds; // 0xe0
};

// FUNCTION: KNIGHTRIDER 0x004f8e90
void CEffectPhysics::Unk0x004f8e90(int p_unk)
{
    Unk0x2c(0, "Collide");
    reinterpret_cast<CLeaf0x004efe90*>(&m_sounds)->Unk0x004efe90(p_unk, reinterpret_cast<CFloat50*>(m_unk0x34));
}

class CUnk0x004b5270 {
public:
    void* Unk0x004b5270(const DaviString& p_name);
};

class CUnk0x00509fe0 {
public:
    void* Unk0x00509fe0(CUnk0x004b5270* p_source);

    int m_unk0x00;
    void* m_found;             // 0x04
    CUnk0x004b5270* m_source; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x00509fe0
void* CUnk0x00509fe0::Unk0x00509fe0(CUnk0x004b5270* p_source)
{
    if (m_source != p_source) {
        m_source = p_source;
        void* found = p_source->Unk0x004b5270("SkidMarkType");
        if (found) {
            m_found = found;
        }
    }
    return m_found;
}

extern const float g_unk0x00613b5c;

class CUnk0x004196f0 {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void Unk0x8c(int p_unk);

    void Unk0x004196f0();

    char m_unk0x004[0x2a8];
    int m_unk0x2ac;
    float m_unk0x2b0;
    float m_unk0x2b4;
    float m_unk0x2b8;
    bool m_unk0x2bc;
};

// FUNCTION: KNIGHTRIDER 0x004196f0
void CUnk0x004196f0::Unk0x004196f0()
{
    m_unk0x2ac = 0;
    Unk0x8c(1);
    m_unk0x2b0 = 5.2f;
    m_unk0x2b4 = g_unk0x00613b5c;
    m_unk0x2b8 = 1.0f;
    m_unk0x2bc = true;
}

// Small methods, most of which call one virtual method. The class names, member names and method names are
// ours unless a comment says otherwise.

#include "checked_list.h"
class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4;

struct CUnkChainLink {
    int Unk0x0048fda0() const;

    void* m_item;
    CUnkChainLink* m_next; // 0x04
};

// How many links of the chain hold something.
// FUNCTION: KNIGHTRIDER 0x0048fda0
int CUnkChainLink::Unk0x0048fda0() const
{
    int count = m_item != 0;
    if (m_next) {
        count += m_next->Unk0x0048fda0();
    }
    return count;
}

class CUnkPartMaker {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58();
    virtual int Unk0x5c(int p_first, int p_second);
    virtual void Unk0x60();
    virtual void Unk0x64();
    virtual int Unk0x68(int p_first, int p_second);

    void Unk0x0050f9e0(int p_first, int p_second);
    void Unk0x0050fa90(int p_first, int p_second);

    char m_unk0x04[0xc4 - 0x04];
    int m_unk0xc4; // 0xc4
    char m_unk0xc8[0x274 - 0xc8];
    int m_unk0x274;
};

// FUNCTION: KNIGHTRIDER 0x0050f9e0
void CUnkPartMaker::Unk0x0050f9e0(int p_first, int p_second)
{
    m_unk0xc4 = Unk0x5c(p_first, p_second);
}

// FUNCTION: KNIGHTRIDER 0x0050fa90
void CUnkPartMaker::Unk0x0050fa90(int p_first, int p_second)
{
    m_unk0x274 = Unk0x68(p_first, p_second);
}

struct CUnkVector3 {
    float Unk0x004ae1a0() const;

    float m_x;
    float m_y;
    float m_z;
};

// The square of the length.
// FUNCTION: KNIGHTRIDER 0x004ae1a0
float CUnkVector3::Unk0x004ae1a0() const
{
    float z = m_z;
    float y = m_y;
    float x = m_x;
    return x * x + y * y + z * z;
}

struct CUnkVideoPlayer {
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10(int p_unk);
};

struct CUnkVideoMessage {
    char m_unk0x00[0x0c];
    int m_unk0x0c;
};

struct CUnkVideoEvent {
    char m_unk0x00[0x08];
    CUnkVideoMessage* m_message; // 0x08
};

// CDaviVideoGameState is the game's name (from its RTTI).
class CDaviVideoGameState {
public:
    void Unk0x004e2240(CUnkVideoEvent* p_event, int p_unk);

    char m_unk0x00[0x10];
    int m_state; // 0x10
    char m_unk0x14[0x30 - 0x14];
    CUnkVideoPlayer* m_player; // 0x30
};

// FUNCTION: KNIGHTRIDER 0x004e2240
void CDaviVideoGameState::Unk0x004e2240(CUnkVideoEvent* p_event, int p_unk)
{
    if (m_state == 1 && m_player) {
        m_player->Unk0x10(p_event->m_message->m_unk0x0c);
    }
}

// GLOBAL: KNIGHTRIDER 0x006185dc
int g_unk0x006185dc[16];

// FUNCTION: KNIGHTRIDER 0x00550f80
bool __stdcall Unk0x00550f80(int p_value)
{
    for (int i = 0; i < 16; i++) {
        if (g_unk0x006185dc[i] == p_value) {
            return false;
        }
    }
    return true;
}

struct CUnkPlayedSound {
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30(int p_unk);
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c(int p_unk);
};

struct CUnkPlayedSounds {
    char m_unk0x00[0x1c];
    CheckedList<CUnkPlayedSound*> m_sounds; // 0x1c
};

class CUnkSoundSlot {
public:
    void Unk0x004ff170(int p_unk);
    void Unk0x004ff1a0(int p_unk);

    int m_unk0x00;
    int m_index; // 0x04
    bool m_used; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x004ff170
void CUnkSoundSlot::Unk0x004ff170(int p_unk)
{
    if (m_used) {
        reinterpret_cast<CUnkPlayedSounds*>(g_unk0x0065b5f4)->m_sounds[m_index]->Unk0x30(p_unk);
    }
}

// FUNCTION: KNIGHTRIDER 0x004ff1a0
void CUnkSoundSlot::Unk0x004ff1a0(int p_unk)
{
    if (m_used) {
        reinterpret_cast<CUnkPlayedSounds*>(g_unk0x0065b5f4)->m_sounds[m_index]->Unk0x3c(p_unk);
    }
}

class CUnkSoundUser {
public:
    void Unk0x004d5b00(int p_unk);

    char m_unk0x00[0x18];
    int m_index; // 0x18
};

// FUNCTION: KNIGHTRIDER 0x004d5b00
void CUnkSoundUser::Unk0x004d5b00(int p_unk)
{
    CUnkPlayedSounds* sounds = reinterpret_cast<CUnkPlayedSounds*>(g_unk0x0065b5f4);
    sounds->m_sounds[m_index]->Unk0x3c(p_unk);
}

class CUnkHistory {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual bool Unk0x14(float p_value);

    void Unk0x00549a80(float p_value);

    char m_unk0x04[0x2c - 0x04];
    float m_previous; // 0x2c
    float m_current;  // 0x30
};

// FUNCTION: KNIGHTRIDER 0x00549a80
void CUnkHistory::Unk0x00549a80(float p_value)
{
    if (Unk0x14(p_value)) {
        m_previous = m_current;
        m_current = p_value;
    }
}

class CDaviGameObjectTrigger;

struct CUnkTriggerAction {
    virtual void Unk0x00();
    virtual bool Unk0x04(CDaviGameObjectTrigger* p_trigger, int p_unk);
};

// CDaviGameObjectTrigger is the game's name (from its RTTI).
class CDaviGameObjectTrigger {
public:
    bool Unk0x0052bd60(int p_unk);

    char m_unk0x00[0xf4];
    CUnkTriggerAction* m_action; // 0xf4
};

// FUNCTION: KNIGHTRIDER 0x0052bd60
bool CDaviGameObjectTrigger::Unk0x0052bd60(int p_unk)
{
    if (p_unk && m_action) {
        return m_action->Unk0x04(this, p_unk);
    }
    return false;
}

struct CUnkQuadGeometry {
    char m_unk0x00[0x14];
    unsigned short m_flags; // 0x14
};

// CDaviNiDynamicProjectedShadowQuad is the game's name (from its RTTI).
class CDaviNiDynamicProjectedShadowQuad {
public:
    void Unk0x00601ff0(bool p_show);

    char m_unk0x00[0x54];
    int m_unk0x54; // 0x54
    char m_unk0x58[0x90 - 0x58];
    CUnkQuadGeometry* m_geometry; // 0x90
};

// FUNCTION: KNIGHTRIDER 0x00601ff0
void CDaviNiDynamicProjectedShadowQuad::Unk0x00601ff0(bool p_show)
{
    CUnkQuadGeometry* geometry = m_geometry;
    if (!p_show) {
        geometry->m_flags |= 1;
        m_unk0x54 = 0;
    }
    else {
        geometry->m_flags &= ~1;
    }
}

struct CUnkAnimationClip {
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58();
    virtual void Unk0x5c();
    virtual void Unk0x60(float p_time, int p_unk);
};

struct CUnkAnimationTime {
    float Seconds() const { return m_seconds; }

    float m_seconds;
};

// CDaviRaceGameObjectAnimation is the game's name (from its RTTI).
class CDaviRaceGameObjectAnimation {
public:
    void Unk0x0052c760(const CUnkAnimationTime* p_time);

    char m_unk0x00[0x94];
    bool m_playing; // 0x94
    char m_unk0x95[3];
    CUnkAnimationClip* m_clip; // 0x98
};

// FUNCTION: KNIGHTRIDER 0x0052c760
void CDaviRaceGameObjectAnimation::Unk0x0052c760(const CUnkAnimationTime* p_time)
{
    if (m_playing && m_clip) {
        m_clip->Unk0x60(p_time->Seconds(), 1);
    }
}

struct CUnkDriverAnimation {
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58();
    virtual void Unk0x5c();
    virtual void Unk0x60();
    virtual void Unk0x64();
    virtual void Unk0x68();
    virtual void Unk0x6c();
    virtual void Unk0x70();
    virtual void Unk0x74();
    virtual void Unk0x78();
    virtual void Unk0x7c(int p_first, bool p_second, bool p_third);
};

struct CUnkDriverModel {
    char m_unk0x00[0x08];
    CUnkDriverAnimation* m_animation; // 0x08
};

// CHumanVehicleDriver is the game's name (from its RTTI).
class CHumanVehicleDriver {
public:
    virtual void Unk0x00();
    virtual void Unk0x00508320(int p_unk); // name guessed
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58(int p_unk);
    virtual void Unk0x5c(int p_unk);

    void Unk0x005083b0(int p_unk);
    void Unk0x0050ddf0(int p_unk); // name guessed, not in src yet

    char m_unk0x00[0xc0]; // 0x04, vptr at 0x00
    float m_limit; // 0xc4
    char m_unk0xc8[0xdc - 0xc8];
    CUnkDriverModel* m_model; // 0xdc
    char m_unk0xe0[0xf4 - 0xe0];
    float m_value; // 0xf4
    char m_unk0xf8[0x198 - 0xf8];
    bool m_unk0x198; // 0x198
    bool m_unk0x199; // 0x199
};

// FUNCTION: KNIGHTRIDER 0x00508320
void CHumanVehicleDriver::Unk0x00508320(int p_unk)
{
    if (m_unk0x198) {
        Unk0x58(p_unk);
    }
    if (m_unk0x199) {
        Unk0x5c(p_unk);
    }
    Unk0x0050ddf0(p_unk);
}

// FUNCTION: KNIGHTRIDER 0x005083b0
void CHumanVehicleDriver::Unk0x005083b0(int p_unk)
{
    if (m_value > m_limit) {
        m_model->m_animation->Unk0x7c(-1, true, true);
    }
}

class CUnkBankUser {
public:
    bool Unk0x004d3700(); // matched in tiny_methods2.cpp
};

class CUnkFormSound {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14(bool p_unk);

    void Unk0x004d3680(bool p_unk);
};

struct CUnkSoundOptions {
    char m_unk0x00[0x38];
    bool m_checked; // 0x38
};

// FUNCTION: KNIGHTRIDER 0x004d3680
void CUnkFormSound::Unk0x004d3680(bool p_unk)
{
    if (reinterpret_cast<CUnkSoundOptions*>(g_unk0x0065b5f4)->m_checked
        && !reinterpret_cast<CUnkBankUser*>(this)->Unk0x004d3700()) {
        Unk0x14(p_unk);
    }
}

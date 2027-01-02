// Small update methods of sounds, drivers, cameras and others. CAudibleVehicleTurbo,
// CAppCameraPropertyFollowVehicle and CHumanVehicleDriver are the game's names (from its RTTI); the other names and
// all member names are ours.

#include "checked_list.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

#include <math.h>

class CUnkFormSound {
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
    virtual void Unk0x30(int p_first); // name guessed
    virtual void V13();
    virtual void Unk0x38(int p_first, int p_second);
    virtual void Unk0x3c(int p_value); // name guessed

    void Unk0x004d3680(bool p_unk);
};

class CUnkBankUser {
public:
    bool Unk0x004d3700();
};

struct CUnkSoundBank0x004ff3b0 {
    char m_unk0x00[0x1c];
    CheckedList<CUnkFormSound*> m_sounds; // 0x1c

    CUnkFormSound* Sound(int p_sound) const { return m_sounds[p_sound]; }
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4;

#define SOUNDS reinterpret_cast<CUnkSoundBank0x004ff3b0*>(g_unk0x0065b5f4)

class CAudibleVehicleTurbo {
public:
    void Unk0x004ff3b0(int p_unused);
    void Unk0x004ff400(int p_value); // name guessed
    void Unk0x004ff440(int p_value); // name guessed
    void Unk0x004ff480(int p_first, int p_second);

    char m_unk0x00[0x14];
    int m_sound;      // 0x14
    int m_blowSound;  // 0x18
    bool m_on;        // 0x1c
    int m_stage;      // 0x20
};

// FUNCTION: KNIGHTRIDER 0x004ff3b0
void CAudibleVehicleTurbo::Unk0x004ff3b0(int p_unused)
{
    if (m_on) {
        switch (m_stage) {
        case 1:
            if (!reinterpret_cast<CUnkBankUser*>(SOUNDS->Sound(m_sound))->Unk0x004d3700()) {
                m_stage = 2;
                SOUNDS->Sound(m_blowSound)->Unk0x004d3680(1);
            }
            break;
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x004ff400
void CAudibleVehicleTurbo::Unk0x004ff400(int p_value)
{
    if (m_on) {
        int sound = m_sound;
        SOUNDS->m_sounds[sound]->Unk0x30(p_value);
        int blowSound = m_blowSound;
        SOUNDS->m_sounds[blowSound]->Unk0x30(p_value);
    }
}

// FUNCTION: KNIGHTRIDER 0x004ff440
void CAudibleVehicleTurbo::Unk0x004ff440(int p_value)
{
    if (m_on) {
        int sound = m_sound;
        SOUNDS->m_sounds[sound]->Unk0x3c(p_value);
        int blowSound = m_blowSound;
        SOUNDS->m_sounds[blowSound]->Unk0x3c(p_value);
    }
}

// FUNCTION: KNIGHTRIDER 0x004ff480
void CAudibleVehicleTurbo::Unk0x004ff480(int p_first, int p_second)
{
    if (m_on) {
        int sound = m_sound;
        SOUNDS->m_sounds[sound]->Unk0x38(p_first, p_second);
        int blowSound = m_blowSound;
        SOUNDS->m_sounds[blowSound]->Unk0x38(p_first, p_second);
    }
}

class CUnkSwitch {
public:
    virtual void Unk0x00();
    virtual CUnkSwitch* Unk0x04(int p_unk);
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10(int p_unk);
    virtual void Unk0x14(int p_unk);
    virtual void Unk0x18(int p_unk);
    virtual bool Unk0x1c(CUnkSwitch* p_next);

    void Unk0x005192f0(int p_unk);
    void Unk0x00519310(int p_unk);
};

class AIVehicleDriverPart {
public:
    virtual void V0();
    virtual CUnkSwitch* Unk0x04(int p_unk);

    void Unk0x00519ad0(void* p_unk);

    void Change(CUnkSwitch* p_next, int p_unk)
    {
        if (m_current) {
            if (m_current == p_next || !m_current->Unk0x1c(p_next)) {
                return;
            }
            m_current->Unk0x005192f0(p_unk);
        }
        m_current = p_next;
        p_next->Unk0x00519310(p_unk);
    }

    CUnkSwitch* m_current; // 0x04
};

// FUNCTION: KNIGHTRIDER 0x00519ad0
void AIVehicleDriverPart::Unk0x00519ad0(void* p_unk)
{
    CUnkSwitch* next = Unk0x04(reinterpret_cast<int>(p_unk));
    Change(next, reinterpret_cast<int>(p_unk));
    m_current->Unk0x18(reinterpret_cast<int>(p_unk));
}

class CAppCameraPropertyFollowVehicle {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void Unk0x18(void* p_unk);
    virtual void Unk0x1c(void* p_unk);
    virtual void Unk0x20(void* p_unk);
    virtual void Unk0x24(void* p_unk);
    virtual void Unk0x28(void* p_unk);
    virtual void Unk0x2c(void* p_unk);

    void Unk0x00403200(void* p_unk);

    struct CUnkTarget {
        int m_unk0x00[2];
        void* m_vehicle; // 0x08
    };

    char m_unk0x04[0x28];
    CUnkTarget* m_target; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x00403200
void CAppCameraPropertyFollowVehicle::Unk0x00403200(void* p_unk)
{
    if (m_target && m_target->m_vehicle) {
        Unk0x18(p_unk);
        Unk0x1c(p_unk);
        Unk0x20(p_unk);
        Unk0x28(p_unk);
        Unk0x24(p_unk);
        Unk0x2c(p_unk);
    }
}

class CUnk0x0050b990 {
public:
    void Unk0x0050b990(int p_unk);
};

class CUnk0x0050b9b0 {
public:
    void Unk0x0050b9b0(int p_unk);
};

class CUnk0x0050b9d0 {
public:
    void Unk0x0050b9d0(int p_unk);
};

struct CUnkDrivenBody {
    char m_unk0x00[0x240];
    float m_speed; // 0x240
};

struct CUnkDriverControls {
    int m_unk0x00[2];
    CUnkDrivenBody* m_body; // 0x08
};

class CHumanVehicleDriver {
public:
    void Unk0x00508360(void* p_unused);

    char m_unk0x00[0xdc];
    CUnkDriverControls* m_controls; // 0xdc
};

// FUNCTION: KNIGHTRIDER 0x00508360
void CHumanVehicleDriver::Unk0x00508360(void* p_unused)
{
    if (m_controls) {
        if (static_cast<float>(fabs(m_controls->m_body->m_speed)) > 0.1f) {
            reinterpret_cast<CUnk0x0050b9d0*>(m_controls)->Unk0x0050b9d0(1);
        }
        reinterpret_cast<CUnk0x0050b9b0*>(m_controls)->Unk0x0050b9b0(2);
        reinterpret_cast<CUnk0x0050b990*>(m_controls)->Unk0x0050b990(0);
    }
}

class CUnkFoundNode {
public:
    CUnkFoundNode* Unk0x0051bd60(int p_first, int p_second);

    int m_unk0x00;
    int m_first;  // 0x04
    int m_second; // 0x08
    char m_unk0x0c[8];
    CUnkFoundNode** m_children; // 0x14
    int m_count;                // 0x18
};

// FUNCTION: KNIGHTRIDER 0x0051bd60
CUnkFoundNode* CUnkFoundNode::Unk0x0051bd60(int p_first, int p_second)
{
    if (m_first == p_first && m_second == p_second) {
        return this;
    }
    for (int i = 0; i < m_count; i++) {
        CUnkFoundNode* found = m_children[i]->Unk0x0051bd60(p_first, p_second);
        if (found) {
            return found;
        }
    }
    return 0;
}

int Unk0x004c5070(float p_first, float p_second, float p_tolerance, float* p_difference);

struct CUnkRanked {
    int m_unk0x00[2];
    CUnkDrivenBody* m_body; // 0x08
};

class CUnk0x00433130 {
public:
    int Unk0x00433130(float* p_difference);

    char m_unk0x00[0x28];
    CUnkRanked* m_unk0x28;
};

// FUNCTION: KNIGHTRIDER 0x00433130
int CUnk0x00433130::Unk0x00433130(float* p_difference)
{
    float speed = m_unk0x28->m_body->m_speed;
    int result = 0;
    int order = Unk0x004c5070(speed, 0.0f, 2.5f, p_difference);
    if (order > 0) {
        return 1;
    }
    if (order < 0) {
        return -1;
    }
    return result;
}

class CUnk0x0050fa40 {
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
    virtual CDaviRC* Unk0x64(int p_first, int p_second);

    void Unk0x0050fa40(int p_first, int p_second);

    char m_unk0x04[0x278];
    CDaviRCPtr<CDaviRC> m_made; // 0x27c
};

// FUNCTION: KNIGHTRIDER 0x0050fa40
void CUnk0x0050fa40::Unk0x0050fa40(int p_first, int p_second)
{
    m_made = Unk0x64(p_first, p_second);
}

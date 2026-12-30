// A step of the skid sound of an AI driver. The names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CUnkWheelGroups : public CDaviRC {
public:
    int Unk0x004c6070(); // level_node_and_log_methods.cpp
};

class CUnkSkidSound {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void Unk0x0c(int p_on);

    char m_unk0x04[0x2c - 4];
    bool m_playing; // 0x2c
};

struct CUnkSkidCar {
    char m_unk0x00[0x14];
    CUnkSkidSound* m_sound; // 0x14
};

class CUnkSkidBody {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5c();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6c();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void Unk0x7c(int p_first, int p_second, int p_third);

    char m_unk0x04[0xc4 - 4];
    CUnkSkidCar* m_car; // 0xc4
};

struct CUnkSkidOwner {
    char m_unk0x00[8];
    CUnkSkidBody* m_body; // 0x08
};

struct CUnkSkidStep {
    float m_now;     // 0x00
    float m_seconds; // 0x04

    float Seconds() const { return m_seconds; }
};

class CUnkSkidDriver {
public:
    bool Unk0x0042a3d0(const CUnkSkidStep* p_step, CDaviRCPtr<CUnkWheelGroups> p_wheels);

    CUnkSkidSound* Sound() const { return m_owner->m_body->m_car->m_sound; }

    char m_unk0x00[0xdc];
    CUnkSkidOwner* m_owner; // 0xdc
    char m_unk0xe0[0x1f8 - 0xe0];
    float m_left;   // 0x1f8
    bool m_skidding; // 0x1fc
};

// FUNCTION: KNIGHTRIDER 0x0042a3d0
bool CUnkSkidDriver::Unk0x0042a3d0(const CUnkSkidStep* p_step, CDaviRCPtr<CUnkWheelGroups> p_wheels)
{
    if (m_skidding) {
        if (m_left == -1.0f) {
            Sound()->Unk0x0c(0);
            m_left = 1.0f;
        }
        m_left -= p_step->Seconds();
        if (m_left <= 0.0f) {
            Sound()->Unk0x0c(1);
            m_skidding = false;
            m_left = -1.0f;
        }
    }
    else {
        CUnkSkidSound* sound = Sound();
        if (!sound->m_playing) {
            sound->Unk0x0c(1);
        }
    }
    if (static_cast<char>(p_wheels->Unk0x004c6070())) {
        m_owner->m_body->Unk0x7c(-1, 1, 1);
        Sound()->Unk0x0c(1);
        m_skidding = true;
        m_left = -1.0f;
    }
    return m_skidding;
}

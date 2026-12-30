// Which of the two vehicles of a contact is the other one, and a few small methods of vehicles and effects.
// CKRVehicleControllerStrategy is the game's name (from its RTTI); the other names are ours.

#include "davi_rc_ptr.h"
#include "davi_rc.h"
#include <math.h>

#pragma auto_inline(off)

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
};

bool Unk0x00430400(CDaviGameObject* p_object);

struct CUnkHasThing;

void* Unk0x004303a0(const CUnkHasThing* p_owner);

class CLeaf0x004cc090 {
public:
    int Unk0x004cc090();
};

class CLeaf0x004cc0a0 {
public:
    int Unk0x004cc0a0();
};

// FUNCTION: KNIGHTRIDER 0x004303c0
void* Unk0x004303c0(void* p_contact, void* p_own)
{
    void* first = Unk0x004303a0(
        reinterpret_cast<const CUnkHasThing*>(reinterpret_cast<CLeaf0x004cc090*>(p_contact)->Unk0x004cc090()));
    void* second = Unk0x004303a0(
        reinterpret_cast<const CUnkHasThing*>(reinterpret_cast<CLeaf0x004cc0a0*>(p_contact)->Unk0x004cc0a0()));
    return p_own == first ? second : first;
}

class CPlayerVehicle {
public:
    void Unk0x00509950(int p_unk);
};

class CUnkRammedVehicle {
public:
    void Unk0x00430430(void* p_contact);

    char m_unk0x00[0x49c];
    bool m_unk0x49c;
};

// FUNCTION: KNIGHTRIDER 0x00430430
void CUnkRammedVehicle::Unk0x00430430(void* p_contact)
{
    if (Unk0x00430400(static_cast<CDaviGameObject*>(Unk0x004303c0(p_contact, this)))) {
        m_unk0x49c = true;
    }
    reinterpret_cast<CPlayerVehicle*>(this)->Unk0x00509950(reinterpret_cast<int>(p_contact));
}

struct CUnkWorldState {
    char m_unk0x00[0x98];
    int m_step; // 0x98
};

class CUnkFollowedBody {
public:
    void Unk0x004ccf60();

    char m_unk0x00[0x88];
    float m_speed; // 0x88
    char m_unk0x8c[0xa4 - 0x8c];
    int m_step; // 0xa4
    char m_unk0xa8[0xc0 - 0xa8];
    CUnkWorldState* m_world; // 0xc0
};

class CUnkReverseQuestion {
public:
    int Unk0x0042bc60();

    int m_unk0x00;
    CUnkFollowedBody* m_body; // 0x04
};

// FUNCTION: KNIGHTRIDER 0x0042bc60
int CUnkReverseQuestion::Unk0x0042bc60()
{
    CUnkFollowedBody* body = m_body;
    if (body->m_step != body->m_world->m_step) {
        body->Unk0x004ccf60();
    }
    return body->m_speed < 0.0f ? 1 : 0;
}

class CUnkSignedPower {
public:
    float Unk0x0042aac0(float p_base, float p_power);
};

// FUNCTION: KNIGHTRIDER 0x0042aac0
float CUnkSignedPower::Unk0x0042aac0(float p_base, float p_power)
{
    if (p_base > 0.0f) {
        return (float)pow(p_base, p_power);
    }
    return -(float)pow(-p_base, p_power);
}

struct CUnkRamp {
    char m_unk0x00[0xc];
    struct {
        float m_value;
        float m_unk0x04[3];
    } m_keys[4]; // 0x0c
};

struct CUnkRampOwner {
    char m_unk0x00[0x18];
    CUnkRamp* m_ramp; // 0x18
    unsigned char m_flags; // 0x1c
};

class CUnkRampFill {
public:
    void Unk0x00438f40(int p_unused);

    char m_unk0x00[0x10];
    CUnkRampOwner* m_owner; // 0x10
    float m_level;          // 0x14
};

// FUNCTION: KNIGHTRIDER 0x00438f40
void CUnkRampFill::Unk0x00438f40(int p_unused)
{
    CUnkRamp* ramp = m_owner->m_ramp;
    for (int i = 0; i < 4; i++) {
        ramp->m_keys[i].m_value = m_level < 0.0f ? 0.0f : m_level;
    }
    m_owner->m_flags |= 2;
}

class CUnkQuad {
public:
    CUnkQuad();

    int m_unk0x00[0xf];
};

// VTABLE: KNIGHTRIDER 0x006150d4
class CVehicleControllerStrategy : public CDaviRC {
public:
    CVehicleControllerStrategy(int p_unk);
    virtual ~CVehicleControllerStrategy();

    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    bool m_unk0x18;
    float m_unk0x1c;
    int m_unk0x20;
    bool m_unk0x24;
    bool m_unk0x25;
    bool m_unk0x26;
    int m_unk0x28;
    CUnkQuad m_unk0x2c;
    int m_unk0x68;
    int m_unk0x6c;
    int m_unk0x70;
    int m_unk0x74;
    CDaviRCPtr<CDaviRC> m_unk0x78[2];
};

// VTABLE: KNIGHTRIDER 0x0060f8d8
class CKRVehicleControllerStrategy : public CVehicleControllerStrategy {
public:
    CKRVehicleControllerStrategy(int p_unk);

    CUnkQuad m_unk0x80;
    CDaviRCPtr<CDaviRC> m_unk0xbc;
    CDaviRCPtr<CDaviRC> m_unk0xc0;
    CDaviRCPtr<CDaviRC> m_unk0xc4;
    CDaviRCPtr<CDaviRC> m_unk0xc8;
    bool m_unk0xcc;
};

// SYNTHETIC: KNIGHTRIDER 0x00432ea0
// CKRVehicleControllerStrategy::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x00432e50
CKRVehicleControllerStrategy::CKRVehicleControllerStrategy(int p_unk)
    : CVehicleControllerStrategy(p_unk), m_unk0xbc(0), m_unk0xc0(0), m_unk0xc4(0), m_unk0xc8(0), m_unk0xcc(false)
{
}

// FUNCTION: KNIGHTRIDER 0x0050b9f0
CVehicleControllerStrategy::CVehicleControllerStrategy(int p_unk)
    : m_unk0x08(0), m_unk0x0c(0), m_unk0x10(0), m_unk0x14(0), m_unk0x18(false), m_unk0x1c(1.0f), m_unk0x20(0),
      m_unk0x24(false), m_unk0x25(false), m_unk0x26(false), m_unk0x28(p_unk), m_unk0x68(0), m_unk0x6c(0),
      m_unk0x70(0), m_unk0x74(1)
{
    for (int i = 0; i < 2; i++) {
        m_unk0x78[i] = 0;
    }
}

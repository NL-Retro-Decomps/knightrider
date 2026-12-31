// Gives KITT its ski mode, its down force and its turbo boost. CSkiModeController, CKITTDownForceSystemType and
// CKITTTurboBoostSystemType are the game's names (from its RTTI); the other names are ours.

#include "davi_string.h"

struct CUnkSkiVehicle;

class CSkiModeController {
public:
    CSkiModeController(CUnkSkiVehicle* p_vehicle); // ski_mode_constructor.cpp

    char m_unk0x00[0x170];
};

class CForceSystemType {
public:
    char m_unk0x00[0x14];
};

class CKITTDownForceSystemType : public CForceSystemType {
public:
    CKITTDownForceSystemType(); // type_constructors_two.cpp
};

class CKITTTurboBoostSystemType : public CForceSystemType {
public:
    CKITTTurboBoostSystemType(); // type_constructors_two.cpp
};

class CLeaf0x004cd320 {
public:
    void Unk0x004cd320(int p_unk); // leaf_getters_50.cpp: the motion controller, when there is none
};

class CUnkForceTarget {
public:
    bool Unk0x004cacb0(void* p_type);          // leaf_methods_three.cpp: adds the type
    int Unk0x004ccaa0(const DaviString& p_name); // force_maker.cpp: makes a force of the type
};

struct CUnkForceSet {
    char m_unk0x00[0x94];
    CUnkForceTarget* m_types; // 0x94
};

struct CUnkCarBody {
    char m_unk0x00[0xc0];
    CUnkForceSet* m_forces; // 0xc0
    char m_unk0xc4[0x30c - 0xc4];
    bool m_unk0x30c; // 0x30c
};

struct CUnkCarHolder {
    char m_unk0x00[0x14];
    CUnkCarBody* m_vehicle; // 0x14
};

class CUnkCar {
public:
    void Unk0x0042d6a0();
    void Unk0x0042e240(); // car_settings.cpp

    CUnkCarBody* Vehicle() const { return m_holder->m_vehicle; }

    char m_unk0x00[0xc4];
    CUnkCarHolder* m_holder; // 0xc4
    char m_unk0xc8[0x574 - 0xc8];
    int m_turbo;                  // 0x574
    int m_downForce;              // 0x578
    CSkiModeController* m_skiing; // 0x57c
};

// FUNCTION: KNIGHTRIDER 0x0042d6a0
void CUnkCar::Unk0x0042d6a0()
{
    Vehicle()->m_unk0x30c = true;
    CSkiModeController* skiing = new CSkiModeController(reinterpret_cast<CUnkSkiVehicle*>(Vehicle()));
    reinterpret_cast<CLeaf0x004cd320*>(Vehicle())->Unk0x004cd320(reinterpret_cast<int>(skiing));
    m_skiing = skiing;
    Vehicle()->m_forces->m_types->Unk0x004cacb0(new CKITTDownForceSystemType);
    m_downForce = reinterpret_cast<CUnkForceTarget*>(Vehicle())->Unk0x004ccaa0("KITTDownForce");
    Vehicle()->m_forces->m_types->Unk0x004cacb0(new CKITTTurboBoostSystemType);
    m_turbo = reinterpret_cast<CUnkForceTarget*>(Vehicle())->Unk0x004ccaa0("KITTTurboBoost");
    Unk0x0042e240();
}

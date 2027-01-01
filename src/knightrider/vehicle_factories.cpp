// Making a vehicle of one kind through a function that makes any kind, and a trigger taking in the player. The
// class names in the casts are the game's (from its RTTI); what is declared of the classes, and all other
// names, are ours.

#include "davi_rc_ptr.h"

// GLOBAL: KNIGHTRIDER 0x00636550
// ??_R0?AVCBattleVehicle@@@8

// GLOBAL: KNIGHTRIDER 0x00633140
// ??_R0?AVCRecordedVehicle@@@8

// GLOBAL: KNIGHTRIDER 0x00634ba0
// ??_R0?AVCDGOTriggerVehicle@@@8

// What the last argument points to. It goes when the last pointer goes.
class CDaviGameState {
public:
    virtual ~CDaviGameState();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// The linker kept one copy of equal copy constructors, the one of game_state_tree.cpp: it is declared here.
template <>
CDaviRCPtr<CDaviGameState>::CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
};

class CDGOTriggerVehicle : public CDaviGameObject {};

class CVehicle {
public:
    virtual ~CVehicle();
};

class CBattleVehicle : public CVehicle {};
class CRecordedVehicle : public CVehicle {};

class CDaviIniFile;
struct CUnkRaceContext;

class CVehicleType {
public:
    class CCreateArgs;
};

class CGeneralVehicleType : public CVehicleType {
public:
    // vehicle_general_making.cpp
    CVehicle* Unk0x00421f80(CVehicleType::CCreateArgs* p_args, CUnkRaceContext* p_context, CDaviRCPtr<CDaviGameState> p_state,
        CDaviIniFile* p_settings);
};

class CBattleVehicleType : public CGeneralVehicleType {
public:
    CBattleVehicle* Unk0x00439fc0(int p_first, int p_second, const CDaviRCPtr<CDaviGameState> p_state, int p_last);
};

class CKittVehicleType : public CVehicleType {
public:
    // vehicle_kitt_making.cpp
    CVehicle* Unk0x0042c690(CVehicleType::CCreateArgs* p_args, CUnkRaceContext* p_context, CDaviRCPtr<CDaviGameState> p_state,
        CDaviIniFile* p_settings);
};

class CRecordedVehicleType : public CKittVehicleType {
public:
    CRecordedVehicle* Unk0x0043a1c0(int p_first, int p_second, const CDaviRCPtr<CDaviGameState> p_state, int p_last);
};

class CDGOTriggerVehicleType {
public:
    CDGOTriggerVehicle* Unk0x0052e210(const CDaviRCPtr<CDaviGameState> p_state, int p_first, int p_second, int p_last);
};

class CUnkPhantom;

// The function at 0x004baf30, in maker_factory_methods.cpp.
class CDaviGameObjectPhantomType {
public:
    CUnkPhantom* Unk0x004baf30(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);
};

// FUNCTION: KNIGHTRIDER 0x00439fc0
CBattleVehicle* CBattleVehicleType::Unk0x00439fc0(int p_first, int p_second,
    const CDaviRCPtr<CDaviGameState> p_state, int p_last)
{
    return dynamic_cast<CBattleVehicle*>(Unk0x00421f80(reinterpret_cast<CCreateArgs*>(p_first),
        reinterpret_cast<CUnkRaceContext*>(p_second),
        p_state,
        reinterpret_cast<CDaviIniFile*>(p_last)));
}

// FUNCTION: KNIGHTRIDER 0x0043a1c0
CRecordedVehicle* CRecordedVehicleType::Unk0x0043a1c0(int p_first, int p_second,
    const CDaviRCPtr<CDaviGameState> p_state, int p_last)
{
    return dynamic_cast<CRecordedVehicle*>(Unk0x0042c690(reinterpret_cast<CCreateArgs*>(p_first),
        reinterpret_cast<CUnkRaceContext*>(p_second),
        p_state,
        reinterpret_cast<CDaviIniFile*>(p_last)));
}

// FUNCTION: KNIGHTRIDER 0x0052e210
CDGOTriggerVehicle* CDGOTriggerVehicleType::Unk0x0052e210(const CDaviRCPtr<CDaviGameState> p_state, int p_first,
    int p_second, int p_last)
{
    return dynamic_cast<CDGOTriggerVehicle*>(
        reinterpret_cast<CDaviGameObject*>(reinterpret_cast<CDaviGameObjectPhantomType*>(this)->Unk0x004baf30(
            p_state, reinterpret_cast<CDaviIniFile*>(p_first), p_second, p_last)));
}

class CPlayerVehicle : public CDaviGameObject {};

class CUnkVehicleContact {
public:
    char m_unk0x00[0x30];
    CDaviGameObject* m_unk0x30; // 0x30
};

class CGOSpecialZoneTrigger {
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
    virtual bool Unk0x4c(CUnkVehicleContact* p_contact);

    void Unk0x00426cf0(CUnkVehicleContact* p_contact, int p_unk);
    void Unk0x0052eaf0(CUnkVehicleContact* p_contact, int p_unk);

    char m_unk0x04[0x110 - 0x04];
    bool m_unk0x110; // 0x110
    char m_unk0x111[0x118 - 0x111];
    CUnkVehicleContact* m_unk0x118; // 0x118
    bool m_unk0x11c;                 // 0x11c
    bool m_unk0x11d;                 // 0x11d
    char m_unk0x11e[0x120 - 0x11e];
    int m_unk0x120;             // 0x120
    int m_unk0x124;             // 0x124
    CPlayerVehicle* m_unk0x128; // 0x128
};

#pragma auto_inline(off)
// keeps Unk0x0052eaf0 out of line for Unk0x00426cf0
// FUNCTION: KNIGHTRIDER 0x0052eaf0
void CGOSpecialZoneTrigger::Unk0x0052eaf0(CUnkVehicleContact* p_contact, int p_unk)
{
    if (Unk0x4c(p_contact)) {
        m_unk0x110 = true;
        m_unk0x118 = p_contact;
    }
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x00426cf0
void CGOSpecialZoneTrigger::Unk0x00426cf0(CUnkVehicleContact* p_contact, int p_unk)
{
    if (m_unk0x11c && p_contact) {
        CDaviGameObject* object = p_contact->m_unk0x30;
        CPlayerVehicle* vehicle = dynamic_cast<CPlayerVehicle*>(object);
        if (vehicle) {
            Unk0x0052eaf0(p_contact, p_unk);
            m_unk0x11d = true;
            m_unk0x120 = 0;
            m_unk0x124 = 0;
            m_unk0x128 = vehicle;
        }
    }
}

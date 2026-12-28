// More functions that ask what class an object is of before they use it: a kept pointer to the game state, a
// graphical vehicle by name and a sound trigger. The class names in the
// casts are the game's (from its RTTI); what is declared of the classes, and all other names, are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CDaviGameState : public CDaviRC {};

class CUnkPlayingSystem {
public:
    void Unk0x0056b8b0(int p_first, int p_second, int p_third);
};

class CAppGameStateGame : public CDaviGameState {
public:
    char m_unk0x08[0x38 - 0x08];
    CUnkPlayingSystem* m_unk0x38; // 0x38
};

class CAppGameStatePlaying {
public:
    bool Unk0x00416b20(int p_first, int p_second, int p_third);

    char m_unk0x00[0x8];
    CDaviRCPtr<CDaviGameState> m_unk0x08; // 0x08
    char m_unk0x0c[0x30 - 0x0c];
    CAppGameStateGame* m_unk0x30; // 0x30

    CAppGameStateGame* Game()
    {
        if (!m_unk0x30) {
            CDaviRCPtr<CDaviGameState> state = m_unk0x08;
            m_unk0x30 = dynamic_cast<CAppGameStateGame*>(state.Get());
        }
        return m_unk0x30;
    }
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0056b8b0
void CUnkPlayingSystem::Unk0x0056b8b0(int p_first, int p_second, int p_third)
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x00416b20
bool CAppGameStatePlaying::Unk0x00416b20(int p_first, int p_second, int p_third)
{
    CUnkPlayingSystem* system = Game()->m_unk0x38;
    if (system) {
        system->Unk0x0056b8b0(p_first, p_second, p_third);
    }
    return false;
}

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
};

class CDaviGameObjectGraphicalVehicle : public CDaviGameObject {};

class CUnk0x004b5270 {
public:
    void* Unk0x004b5270(const DaviString& p_name);
};

class CUnkVehicleSet;

class CUnkNamedMaker {
public:
    CDaviGameObject* Unk0x00503a20(int p_first, CUnkVehicleSet* p_set);
};

class CUnkVehicleSet {
public:
    char m_unk0x00[0xc];
    CUnk0x004b5270* m_unk0x0c; // 0x0c
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x00503a20
CDaviGameObject* CUnkNamedMaker::Unk0x00503a20(int p_first, CUnkVehicleSet* p_set)
{
    return 0;
}
#pragma auto_inline(on)

// GLOBAL: KNIGHTRIDER 0x00641680
// ??_R0?AVCDaviGameObjectGraphicalVehicle@@@8

// FUNCTION: KNIGHTRIDER 0x005039c0
CDaviGameObjectGraphicalVehicle* Unk0x005039c0(int p_first, CUnkVehicleSet* p_set)
{
    CUnk0x004b5270* names = p_set->m_unk0x0c;
    CUnkNamedMaker* maker = static_cast<CUnkNamedMaker*>(names->Unk0x004b5270("GraphicVehicle"));
    CDaviGameObject* made = maker->Unk0x00503a20(p_first, p_set);
    return dynamic_cast<CDaviGameObjectGraphicalVehicle*>(made);
}

class CKittVehicle : public CDaviGameObject {
public:
    void Unk0x00430790(int* p_count);
};

class CUnkVehicleContact {
public:
    char m_unk0x00[0x30];
    CDaviGameObject* m_unk0x30; // 0x30
};

class CGOSpecialZoneTrigger {
public:
    void Unk0x0052eaf0(CUnkVehicleContact* p_contact, int p_unk);
};

class CGOSoundTrigger {
public:
    void Unk0x00426960(CUnkVehicleContact* p_contact, int p_unk);

    char m_unk0x00[0x11c];
    int m_unk0x11c; // 0x11c: how often, or below zero for always
    int m_unk0x120; // 0x120
    int m_unk0x124; // 0x124
    bool m_unk0x128; // 0x128
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x00430790
void CKittVehicle::Unk0x00430790(int* p_count)
{
}
#pragma auto_inline(on)

// Does not match yet: the arguments of the call go through other registers.
// FUNCTION: KNIGHTRIDER 0x00426960
void CGOSoundTrigger::Unk0x00426960(CUnkVehicleContact* p_contact, int p_unk)
{
    if (m_unk0x128 && (m_unk0x120 < m_unk0x11c || m_unk0x11c < 0)) {
        CKittVehicle* kitt = dynamic_cast<CKittVehicle*>(p_contact->m_unk0x30);
        if (kitt) {
            reinterpret_cast<CGOSpecialZoneTrigger*>(this)->Unk0x0052eaf0(p_contact, p_unk);
            kitt->Unk0x00430790(&m_unk0x124);
            m_unk0x120++;
        }
    }
}

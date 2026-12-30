// More object type methods that make an object and read its settings. The class names are the game's (from its
// RTTI); names with Unk in them, the members and the functions are ours.

#include "app_game_object_dedicated.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

#include <string.h>

// GLOBAL: KNIGHTRIDER 0x00643830
// ??_R0?AVCDaviGameObjectSPOStartEnd@@@8

// GLOBAL: KNIGHTRIDER 0x006363e0
// ??_R0?AVCDaviGameObjectSPOSimWait@@@8

// GLOBAL: KNIGHTRIDER 0x00634c90
// ??_R0?AVCGOSoundTrigger@@@8

// What the first argument points to: see object_factory_methods.cpp.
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

class CDaviGameObjectPlayerTrigger : public CDaviGameObject {};

class CGOSoundTrigger : public CDaviGameObjectPlayerTrigger {
public:
    char m_unk0x04[0x11c - 0x04];
    int m_unk0x11c;        // 0x11c: how often it may sound
    char m_unk0x120[0x124 - 0x120];
    DaviString m_unk0x124; // 0x124: the sound
    bool m_unk0x128;       // 0x128
    DaviString m_unk0x12c; // 0x12c: its identifier
};

class CDaviGameObjectPlayerTriggerType {
public:
    CDaviGameObjectPlayerTrigger* Unk0x0052e900(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a,
                                                int p_b);
};

class CGOSoundTriggerType : public CDaviGameObjectPlayerTriggerType {
public:
    CGOSoundTrigger* Unk0x00426750(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);
};

// FUNCTION: KNIGHTRIDER 0x00426750
CGOSoundTrigger* CGOSoundTriggerType::Unk0x00426750(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a,
                                                   int p_b)
{
    CGOSoundTrigger* trigger = dynamic_cast<CGOSoundTrigger*>(
        static_cast<CDaviGameObject*>(Unk0x0052e900(p_state, p_file, p_a, p_b)));
    CDaviSettingCategory* settings =
        reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210("SoundTrigger");
    trigger->m_unk0x11c = settings->Unk0x004dca10("MaxTriggerCount", "0")->Unk0x004dd850().ToInt();
    trigger->m_unk0x124 = settings->Unk0x004dca10("SoundName", "")->Unk0x004dd850();
    trigger->m_unk0x128 = settings->Unk0x004dca10("Enabled", "1")->Unk0x004dd850().ToBool();
    trigger->m_unk0x12c = settings->Unk0x004dca10("Identifier", "NoName")->Unk0x004dd850();
    return trigger;
}

class CEffectPhysicsBody {
public:
    void Unk0x004f0600(CDaviGameState* p_node, CDaviIniFile* p_file);
};

class CEffectPhysics {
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
    virtual bool Unk0x3c();

    void Unk0x004f8f00(CDaviGameState* p_node, CDaviIniFile* p_file);
    void Unk0x004f8e80();

    char m_unk0x04[0xd8 - 0x04];
    void* m_unk0xd8; // name guessed
    char m_unk0xdc[0xe0 - 0xdc];
    CEffectPhysicsBody m_unk0xe0; // 0xe0
};

void Unk0x004e9570(void* p_unk, CDaviIniFile* p_file);
void Unk0x004e9200(CDaviGameState* p_node, int p_unk);

class CUnkWheelTarget {
public:
    int Unk0x00449c90();
    void Unk0x00449b10(int p_unk);
};

struct CUnkSimWaitBody {
    char m_unk0x00[0x0c];
    CUnkWheelTarget* m_unk0x0c; // 0x0c
};

// What runs while the object waits.
struct CUnkSimAction {
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void Unk0x28(void* p_owner);
    virtual void Unk0x2c(void* p_owner);
};

class CDaviGameObjectSPOSimWait : public CDaviGameObject {
public:
    CUnkWheelTarget* Target() const { return m_unk0xd8->m_unk0x0c; }
    void Unk0x004b7a00(int p_unk);
    void Unk0x004b7820(CDaviGameState* p_node, int p_unk);

    char m_unk0x04[0x3c - 0x04];
    int m_unk0x3c; // 0x3c
    char m_unk0x40[0xd8 - 0x40];
    CUnkSimWaitBody* m_unk0xd8; // 0xd8
    DaviString m_unk0xdc;       // 0xdc: its identifier
    float m_unk0xe0;            // 0xe0: the force
    float m_unk0xe4;            // 0xe4: by how much it differs
    float m_unk0xe8;            // 0xe8: x of the direction
    float m_unk0xec;            // 0xec: y
    float m_unk0xf0;            // 0xf0: z
};

struct CUnkTriggerSounds;

class CUnk0x0052a6e0 {
public:
    void Unk0x0052a6e0(CUnkTriggerSounds* p_sounds, CDaviIniFile* p_file);
};

class CDaviGameObjectWithPhysicsType {
public:
    CEffectPhysics* Unk0x004be160(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);
};

class CEffectPhysicsType : public CDaviGameObjectWithPhysicsType {
public:
    CEffectPhysics* Unk0x004f8c90(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);
};

// FUNCTION: KNIGHTRIDER 0x004f8c90
CEffectPhysics* CEffectPhysicsType::Unk0x004f8c90(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a,
                                                  int p_b)
{
    Unk0x004e9570(p_state.Get(), p_file);
    IniSection* section = p_file->FindSection("Physics");
    if (section && !section->FindEntry("IsDrivable")) {
        reinterpret_cast<CDaviSettingCategory*>(section)->Unk0x004dca10("IsDrivable", "0");
    }
    CEffectPhysics* effect = Unk0x004be160(p_state, p_file, p_a, p_b);
    if (effect) {
        effect->Unk0x004f8f00(p_state.Get(), p_file);
        Unk0x004e9200(p_state.Get(), 0);
        effect->Unk0x004f8e80();
        effect->m_unk0xe0.Unk0x004f0600(p_state.Get(), p_file);
        // declared for another class so far; both inherit it
        reinterpret_cast<CAppGameObjectDedicated*>(effect)->Unk0x004b7b40(effect->Unk0x3c());
        return effect;
    }
    return 0;
}

class CDaviGameObjectSPOSimWaitType : public CDaviGameObjectWithPhysicsType {
public:
    CDaviGameObjectSPOSimWait* Unk0x0052a7d0(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a,
                                             int p_b);
};

// FUNCTION: KNIGHTRIDER 0x0052a7d0
CDaviGameObjectSPOSimWait* CDaviGameObjectSPOSimWaitType::Unk0x0052a7d0(CDaviRCPtr<CDaviGameState> p_state,
                                                                        CDaviIniFile* p_file, int p_a, int p_b)
{
    CDaviGameObjectSPOSimWait* object = dynamic_cast<CDaviGameObjectSPOSimWait*>(
        reinterpret_cast<CDaviGameObject*>(Unk0x004be160(p_state, p_file, p_a, p_b)));
    if (object) {
        CDaviSettingCategory* settings = reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210("SPOSimWait");
        object->m_unk0xdc = settings->Unk0x004dca10("identifier", "NoName")->Unk0x004dd850();
        object->m_unk0xe0 = settings->Unk0x004dca10("force", "0.0")->Unk0x004dd850().ToFloat();
        object->m_unk0xe4 = settings->Unk0x004dca10("forcedelta", "0.0")->Unk0x004dd850().ToFloat();
        object->m_unk0xe8 = settings->Unk0x004dca10("xdir", "0.0")->Unk0x004dd850().ToFloat();
        object->m_unk0xec = settings->Unk0x004dca10("ydir", "0.0")->Unk0x004dd850().ToFloat();
        object->m_unk0xf0 = settings->Unk0x004dca10("zdir", "0.0")->Unk0x004dd850().ToFloat();
        object->Target()->Unk0x00449b10(1);
        object->Target()->Unk0x00449c90();
        object->Unk0x004b7a00(1);
        reinterpret_cast<CUnk0x0052a6e0*>(this)->Unk0x0052a6e0(reinterpret_cast<CUnkTriggerSounds*>(object), p_file);
        object->Unk0x004b7820(p_state.Get(), object->m_unk0x3c);
    }
    return object;
}

class CDaviGameObjectSPOStartEnd : public CDaviGameObject {
public:
    void Unk0x0052b170();

    char m_unk0x04[0xdc - 0x04];
    float m_unk0xdc;  // 0xdc: the force
    float m_unk0xe0;  // 0xe0: the damping
    float m_unk0xe4;  // 0xe4: the torque
    float m_unk0xe8;  // 0xe8: the angular damping
    char m_unk0xec[0x104 - 0xec];
    int m_unk0x104;   // 0x104: 0 to translate, 1 to rotate
    float m_unk0x108; // 0x108: x of the value
    float m_unk0x10c; // 0x10c: y
    float m_unk0x110; // 0x110: z
    float m_unk0x114; // 0x114: the time until it starts again
    bool m_unk0x118;  // 0x118: whether it comes back
};

class CDaviGameObjectSPOStartEndType : public CDaviGameObjectWithPhysicsType {
public:
    CDaviGameObjectSPOStartEnd* Unk0x0052ad20(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a,
                                              int p_b);
};

// FUNCTION: KNIGHTRIDER 0x0052ad20
CDaviGameObjectSPOStartEnd* CDaviGameObjectSPOStartEndType::Unk0x0052ad20(CDaviRCPtr<CDaviGameState> p_state,
                                                                          CDaviIniFile* p_file, int p_a, int p_b)
{
    reinterpret_cast<IniEntry*>(
        reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210("Physics")->Unk0x004dca10("type", ""))
        ->SetValue("");
    CDaviGameObjectSPOStartEnd* object = dynamic_cast<CDaviGameObjectSPOStartEnd*>(
        reinterpret_cast<CDaviGameObject*>(Unk0x004be160(p_state, p_file, p_a, p_b)));
    if (object) {
        CDaviSettingCategory* settings = reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210("SPOStartEnd");
        object->m_unk0x108 = settings->Unk0x004dca10("xval", "0.0")->Unk0x004dd850().ToFloat();
        object->m_unk0x10c = settings->Unk0x004dca10("yval", "0.0")->Unk0x004dd850().ToFloat();
        object->m_unk0x110 = settings->Unk0x004dca10("zval", "0.0")->Unk0x004dd850().ToFloat();
        DaviString type = settings->Unk0x004dca10("type", "translate")->Unk0x004dd850();
        if (!strcmp(type.Text(), "translate")) {
            object->m_unk0x104 = 0;
        }
        else if (!strcmp(type.Text(), "rotate")) {
            object->m_unk0x104 = 1;
        }
        object->m_unk0x114 = settings->Unk0x004dca10("resettime", "0.0")->Unk0x004dd850().ToFloat();
        object->m_unk0x118 = settings->Unk0x004dca10("respawn", "0")->Unk0x004dd850().ToInt() != 0;
        object->m_unk0xdc = settings->Unk0x004dca10("force", "0.5")->Unk0x004dd850().ToFloat();
        object->m_unk0xe0 = settings->Unk0x004dca10("damp", "1.5")->Unk0x004dd850().ToFloat();
        object->m_unk0xe4 = settings->Unk0x004dca10("torque", "0.0")->Unk0x004dd850().ToFloat();
        object->m_unk0xe8 = settings->Unk0x004dca10("angulardamp", "1.5")->Unk0x004dd850().ToFloat();
        object->Unk0x0052b170();
        reinterpret_cast<CDaviGameObjectSPOSimWait*>(object)->Unk0x004b7a00(1);
    }
    return object;
}

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0052b170
void CDaviGameObjectSPOStartEnd::Unk0x0052b170()
{
}

// STUB: KNIGHTRIDER 0x00449b10
void CUnkWheelTarget::Unk0x00449b10(int p_unk)
{
}

// FUNCTION: KNIGHTRIDER 0x004b7a00
void CDaviGameObjectSPOSimWait::Unk0x004b7a00(int p_unk)
{
    if (m_unk0x3c != p_unk) {
        CUnkSimAction*& running = *reinterpret_cast<CUnkSimAction**>(reinterpret_cast<char*>(this) + 0x38);
        int& enabled = *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0x98);
        if (running) {
            if (enabled && m_unk0x3c) {
                running->Unk0x2c(this);
            }
            running = 0;
        }
        char* owner = *reinterpret_cast<char**>(reinterpret_cast<char*>(this) + 0x34);
        m_unk0x3c = p_unk;
        if (owner && *reinterpret_cast<CUnkSimAction**>(owner + 0x64)) {
            running = *reinterpret_cast<CUnkSimAction**>(owner + 0x64);
            if (enabled && p_unk) {
                running->Unk0x28(this);
            }
        }
    }
}

// STUB: KNIGHTRIDER 0x004b7820
void CDaviGameObjectSPOSimWait::Unk0x004b7820(CDaviGameState* p_node, int p_unk)
{
}
// STUB: KNIGHTRIDER 0x004be160
CEffectPhysics* CDaviGameObjectWithPhysicsType::Unk0x004be160(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file,
                                                             int p_a, int p_b)
{
    return 0;
}

class CDaviSettingList;
class CDaviSettingCategory;
CDaviSettingCategory* __cdecl Unk0x004efb50(CDaviSettingList* p_list);     // effect_and_level_forwards.cpp
void Unk0x004efd10(void* p_properties, CDaviSettingCategory* p_category, void* p_unk);

// FUNCTION: KNIGHTRIDER 0x004f8f00
void CEffectPhysics::Unk0x004f8f00(CDaviGameState* p_node, CDaviIniFile* p_file)
{
    Unk0x004efd10(m_unk0xdc, Unk0x004efb50(reinterpret_cast<CDaviSettingList*>(p_file)), p_node);
}

// STUB: KNIGHTRIDER 0x004e9200
void Unk0x004e9200(CDaviGameState* p_node, int p_unk)
{
}

struct CUnkFadeInfo;

class CUnkFader {
public:
    void Unk0x004f0850(int p_unk, const CUnkFadeInfo* p_info); // effect_updates.cpp
};

// The effect a body belongs to, as far as the callback reads it.
class CUnkBodyEffect {
public:
    virtual void V00(), V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28(), V2c();
    virtual void V30(), V34(), V38();
    virtual bool V3c();


    char m_unk0x04[0xe0 - 4];
    CUnkFader m_fader; // 0xe0
};

struct CUnkCollidingBody {
    char m_unk0x00[0x30];
    CUnkBodyEffect* m_effect; // 0x30
};

// FUNCTION: KNIGHTRIDER 0x004f8e50
void __cdecl Unk0x004f8e50(int p_unk, const CUnkCollidingBody* p_body)
{
    CUnkBodyEffect* effect = p_body->m_effect;
    effect->m_fader.Unk0x004f0850(p_unk, reinterpret_cast<const CUnkFadeInfo*>(p_body));
    reinterpret_cast<CAppGameObjectDedicated*>(effect)->Unk0x004b7b40(effect->V3c());
}

// FUNCTION: KNIGHTRIDER 0x004f8e80
void CEffectPhysics::Unk0x004f8e80()
{
    *(void**)((char*)m_unk0xd8 + 4) = (void*)Unk0x004f8e50;
}

// STUB: KNIGHTRIDER 0x004f0600
void CEffectPhysicsBody::Unk0x004f0600(CDaviGameState* p_node, CDaviIniFile* p_file)
{
}
#pragma auto_inline(on)

// More object type methods that make an object and read its settings. The class names are the game's (from its
// RTTI); names with Unk in them, the members and the functions are ours.

#include "app_game_object_dedicated.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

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

    char m_unk0x04[0xe0 - 0x04];
    CEffectPhysicsBody m_unk0xe0; // 0xe0
};

void Unk0x004e9570(void* p_unk, CDaviIniFile* p_file);
void Unk0x004e9200(CDaviGameState* p_node, int p_unk);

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

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004be160
CEffectPhysics* CDaviGameObjectWithPhysicsType::Unk0x004be160(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file,
                                                             int p_a, int p_b)
{
    return 0;
}

// STUB: KNIGHTRIDER 0x004f8f00
void CEffectPhysics::Unk0x004f8f00(CDaviGameState* p_node, CDaviIniFile* p_file)
{
}

// STUB: KNIGHTRIDER 0x004e9200
void Unk0x004e9200(CDaviGameState* p_node, int p_unk)
{
}

// STUB: KNIGHTRIDER 0x004f8e80
void CEffectPhysics::Unk0x004f8e80()
{
}

// STUB: KNIGHTRIDER 0x004f0600
void CEffectPhysicsBody::Unk0x004f0600(CDaviGameState* p_node, CDaviIniFile* p_file)
{
}
#pragma auto_inline(on)

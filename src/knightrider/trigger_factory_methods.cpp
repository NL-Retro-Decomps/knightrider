// Two more object type methods that make an object and read or write its settings. The class names are the
// game's (from its RTTI); names with Unk in them, the members and the functions are ours.

#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

// GLOBAL: KNIGHTRIDER 0x006439b8
// ??_R0?AVCEnvironmentalSoundTrigger@@@8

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

    void* Unk0x98() const { return m_unk0x94 ? m_unk0x98 : 0; }
    void Unk0x004b9740(void* p_unk, bool p_value);

    char m_unk0x04[0x94 - 0x04];
    bool m_unk0x94;  // 0x94
    void* m_unk0x98; // 0x98
};

class CGOTogglePresence : public CDaviGameObject {
public:
    void Unk0x004363e0();
    void Unk0x00436400();

    char m_unk0x9c[0x138 - 0x9c];
    bool m_unk0x138; // 0x138: whether it is there
};

class CEnvironmentalSoundTrigger : public CDaviGameObject {
public:
    char m_unk0x9c[0xe8 - 0x9c];
    int m_unk0xe8; // 0xe8: the kind of reverb
};

class CAppGameObjectDedicatedType {
public:
    CDaviGameObject* Unk0x005282a0(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);
};

class CGOTogglePresenceType : public CAppGameObjectDedicatedType {
public:
    CDaviGameObject* Unk0x00436260(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);
};

// The function at 0x004baf30, in maker_factory_methods.cpp.
class CUnkPhantom;

class CDaviGameObjectPhantomType {
public:
    CUnkPhantom* Unk0x004baf30(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);
};

class CDGOTriggerVehicleType {
public:
    CDaviGameObject* Unk0x004baf30(CDaviRCPtr<CDaviGameState> p_state, int p_first, int p_second, int p_last);
};

class CEnvironmentalSoundTriggerType : public CDGOTriggerVehicleType {
public:
    CEnvironmentalSoundTrigger* Unk0x0052e3e0(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a,
                                              int p_b);
};

// FUNCTION: KNIGHTRIDER 0x00436260
CDaviGameObject* CGOTogglePresenceType::Unk0x00436260(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a,
                                                     int p_b)
{
    CDaviGameObject* object = Unk0x005282a0(p_state, p_file, p_a, p_b);
    CGOTogglePresence* toggle = dynamic_cast<CGOTogglePresence*>(object);
    toggle->m_unk0x138 = reinterpret_cast<CDaviSettingList*>(p_file)
                             ->Unk0x004dc210("TogglePresence")
                             ->Unk0x004dca10("Present", "1")
                             ->Unk0x004dd850()
                             .ToBool();
    if (toggle->m_unk0x138) {
        toggle->Unk0x004363e0();
    }
    else {
        toggle->Unk0x00436400();
    }
    object->Unk0x004b9740(object->Unk0x98(), true);
    return object;
}

// FUNCTION: KNIGHTRIDER 0x0052e3e0
CEnvironmentalSoundTrigger* CEnvironmentalSoundTriggerType::Unk0x0052e3e0(CDaviRCPtr<CDaviGameState> p_state,
                                                                          CDaviIniFile* p_file, int p_a, int p_b)
{
    CDaviSettingList* settings = reinterpret_cast<CDaviSettingList*>(p_file);
    reinterpret_cast<IniEntry*>(settings->Unk0x004dc210("General")->Unk0x004dca10("Physics", "0"))->SetValue("1");
    reinterpret_cast<IniEntry*>(settings->Unk0x004dc210("Physics")->Unk0x004dca10("RemoveGraphics", "0"))
        ->SetValue("1");
    reinterpret_cast<IniEntry*>(settings->Unk0x004dc210("Physics")->Unk0x004dca10("IsDrivable", "0"))->SetValue("0");
    CEnvironmentalSoundTrigger* trigger = dynamic_cast<CEnvironmentalSoundTrigger*>(
        reinterpret_cast<CDaviGameObject*>(
            reinterpret_cast<CDaviGameObjectPhantomType*>(this)->Unk0x004baf30(p_state, p_file, p_a, p_b)));
    if (!trigger) {
        return 0;
    }
    trigger->m_unk0xe8 = settings->Unk0x004dc210("Properties")->Unk0x004dca10("ReverbType", "0")->Unk0x004dd850().ToInt();
    return trigger;
}

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x005282a0
CDaviGameObject* CAppGameObjectDedicatedType::Unk0x005282a0(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file,
                                                           int p_a, int p_b)
{
    return 0;
}

// STUB: KNIGHTRIDER 0x004b9740
void CDaviGameObject::Unk0x004b9740(void* p_unk, bool p_value)
{
}
#pragma auto_inline(on)

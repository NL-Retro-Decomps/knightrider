// Making an animated light from the settings file. The class names of the effect are the game's (from its RTTI);
// members and the other names are ours.

#define DAVI_RC_CALLS_DELETE_THIS

#include "davi_memory.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "ini_file.h"

// The state the effect is made in, counted.
class CDaviGameState {
public:
    virtual ~CDaviGameState();

    void AddRef() { m_refs++; }
    __forceinline void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

void Unk0x004e9570(void* p_state, CDaviIniFile* p_file); // sound_settings.cpp

// The values of one thing of a light over time.
class CDaviGameObjectFloatAnimationProperty : public CDaviRC {
public:
    CDaviGameObjectFloatAnimationProperty();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    char m_unk0x08[0x1c - 0x08];
};

class CUnkReadThenDone {
public:
    void Unk0x004b8340(IniSection* p_section, void* p_unk); // tiny_calls2.cpp
};

class CAppGameObjectDedicated {
public:
    void Unk0x004b7b40(bool p_value); // small_defaults.cpp
};

class CUnkSceneGroup;

class CUnkSceneCollector {
public:
    void Unk0x004eb710(CUnkSceneGroup* p_node); // effect_collect_and_labels.cpp
};

class CUnkAnimatedLight {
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
    virtual void Read(CDaviGameState* p_state, CDaviIniFile* p_file); // 0x40
    virtual bool IsOn();                                              // 0x44
    virtual void SetOn(bool p_on);                                    // 0x48

    char m_unk0x04[0xc4 - 0x04];
    bool m_running; // 0xc4
    char m_unk0xc5[0xd4 - 0xc5];
    CDaviRCPtr<CDaviGameObjectFloatAnimationProperty> m_enable; // 0xd4
    CDaviRCPtr<CDaviGameObjectFloatAnimationProperty> m_dimmer; // 0xd8
};

class CEffectAnimatedLightType {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual CUnkAnimatedLight* Create(const DaviString& p_name); // 0x14

    CUnkAnimatedLight* Unk0x004eb020(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);

    char m_unk0x04[0x0c - 0x04];
    int m_number; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x004eb020
CUnkAnimatedLight* CEffectAnimatedLightType::Unk0x004eb020(
    CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b)
{
    Unk0x004e9570(p_state.Get(), p_file);
    int number = m_number;
    CUnkAnimatedLight* light = Create(DaviString::Format("EffectAnimatedLight%d", number));
    light->Read(p_state.Get(), p_file);
    IniSection* section = p_file->FindSection("LightEnableAnimation");
    if (section) {
        light->m_enable = new CDaviGameObjectFloatAnimationProperty;
        reinterpret_cast<CUnkReadThenDone*>(light->m_enable.Get())->Unk0x004b8340(section, p_state.Get());
    }
    section = p_file->FindSection("LightDimmerAnimation");
    if (section) {
        light->m_dimmer = new CDaviGameObjectFloatAnimationProperty;
        reinterpret_cast<CUnkReadThenDone*>(light->m_dimmer.Get())->Unk0x004b8340(section, p_state.Get());
    }
    reinterpret_cast<CUnkSceneCollector*>(light)->Unk0x004eb710(
        reinterpret_cast<CUnkSceneGroup*>(p_state.Get()));
    if (!light->m_running) {
        light->SetOn(false);
    }
    reinterpret_cast<CAppGameObjectDedicated*>(light)->Unk0x004b7b40(light->IsOn());
    return light;
}

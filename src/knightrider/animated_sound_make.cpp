// Making an animated sound from the settings file. The class names of the effect are the game's (from its RTTI);
// members and the other names are ours.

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

class CAppGameObjectDedicated {
public:
    void Unk0x004b7b40(bool p_value); // small_defaults.cpp
};

struct CUnkSoundHandle {
    CUnkSoundHandle() {}
    CUnkSoundHandle(const CUnkSoundHandle& p_other) : m_sound(p_other.m_sound) {}

    void* m_sound;
};

class CUnk0x004cbf90 {
public:
    CUnk0x004cbf90(void* p_value); // table_lookups.cpp

    void* m_value;
};

class CUnk0x004d2870 {
public:
    CUnkSoundHandle Unk0x004d2ba0(const DaviString& p_name, void* p_owner, int p_unk); // sound_settings.cpp
};

extern CUnk0x004d2870* g_unk0x0065b5f4;

class CDaviGameObjectSPOSimWait {
public:
    void Unk0x004b7820(CDaviGameState* p_node, int p_unk); // effect_factory_methods.cpp
};

class CUnkAnimatedSound {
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
    char m_unk0xc5[0xcc - 0xc5];
    int m_unk0xcc;
    char m_unk0xd0[0xd4 - 0xd0];
    void* m_sound;    // 0xd4
    bool m_looping;   // 0xd8
    float m_duration; // 0xdc
};

class CEffectAnimatedSoundType {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual CUnkAnimatedSound* Create(const DaviString& p_name); // 0x14

    CUnkAnimatedSound* Unk0x004eb9d0(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);

    char m_unk0x04[0x0c - 0x04];
    int m_number; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x004eb9d0
CUnkAnimatedSound* CEffectAnimatedSoundType::Unk0x004eb9d0(
    CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b)
{
    Unk0x004e9570(p_state.Get(), p_file);
    int number = m_number;
    CUnkAnimatedSound* sound = Create(DaviString::Format("EffectAnimatedSound%d", number));
    sound->Read(p_state.Get(), p_file);
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(sound)->Unk0x004b7820(p_state.Get(), sound->m_unk0xcc);
    IniSection* section = p_file->FindSection("Sound");
    if (section) {
        DaviString type = section->GetString("SoundType", "");
        if (type.Length()) {
            CUnk0x004d2870* system = g_unk0x0065b5f4;
            sound->m_sound = system->Unk0x004d2ba0(type, CUnk0x004cbf90(0).m_value, 0).m_sound;
            sound->m_looping = section->GetBoolOrAdd("Looping", true);
            sound->m_duration = section->GetFloatOrAdd("Duration", -1.0f);
        }
    }
    sound->SetOn(sound->m_running);
    reinterpret_cast<CAppGameObjectDedicated*>(sound)->Unk0x004b7b40(sound->IsOn());
    return sound;
}

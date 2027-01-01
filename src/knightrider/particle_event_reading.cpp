// Reading one event of a particle system: what sets it off, what it does, and the file with the settings of the
// particles that it makes. CEffectParticleSystemEvent, CEffectParticleSystemSettings and CEffectParticleLaunchPadSettings
// are the game's names (from its RTTI) and the texts are the program's; the others are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"
#include "launch_pad_settings.h"

DaviString Unk0x004f5a70(int p_value); // particle_setting_words.cpp, as the next three
int Unk0x004f5ac0(const DaviString& p_text);
DaviString Unk0x004f5b10(int p_value);
int Unk0x004f5b60(const DaviString& p_text);

int Unk0x00484500(); // trivial_methods.cpp: the application

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp: the path
};

class CLeaf0x004f5e80 {
public:
    void Unk0x004f5e80(); // leaf_getters_50.cpp
};

// A node. Every event makes a new one and gives it to the reading of its settings (0x004f72b0), where 0x004f64e0 hands
// it to 0x004f6590 as the node for the launch pads. It counts its references itself.
class CUnkMarkerNode {
public:
    CUnkMarkerNode(); // maker_factory_methods.cpp
    virtual ~CUnkMarkerNode();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0x110 - 0x08];
};

class CDaviRCCopyAble : public CDaviRC {};

class CEffectParticleSystemSettings : public CDaviRCCopyAble {
public:
    CEffectParticleSystemSettings(CDaviRC* p_owner); // menu_and_particle_settings.cpp
    virtual ~CEffectParticleSystemSettings();

    CDaviRC* Owner() const { return m_owner; }

    CDaviRC* m_owner; // 0x08: a counted pointer, see the constructor
    char m_unk0x0c[0xb0 - 0x0c];
};

class CUnkParticleReader {
public:
    void Unk0x004f72b0(void* p_unk, CDaviIniFile* p_file, int p_last); // medium_passers.cpp
};

// A counted pointer that lets go through a call of DeleteThis (0x00401c20), as the original does for 0x08 and 0x18 of the
// event; 0x20 has the same in place. The pointer to the member LIKELY only serves the match: it keeps the compiler from
// putting the function in place.
template <class T>
class CUnkCalledPtr {
public:
    void operator=(T* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            reinterpret_cast<CUnkCount*>(m_object)->Release();
        }
        m_object = p_object;
    }
    T* operator->() const { return m_object; }
    T* Get() const { return m_object; }

private:
    struct CUnkCount {
        void Release()
        {
            if (--m_refs == 0) {
                void (CDaviRC::*end)() = &CDaviRC::DeleteThis;
                (reinterpret_cast<CDaviRC*>(this)->*end)();
            }
        }

        int m_unk0x00;
        int m_refs; // 0x04
    };

    T* m_object; // 0x00
};

class CEffectParticleSystemEvent : public CDaviRC {
public:
    virtual ~CEffectParticleSystemEvent(); // held_row_destructors.cpp
    void Unk0x004f5bb0(IniSection* p_section, CEffectParticleSystemSettings* p_parent, void* p_level);

    CUnkCalledPtr<CEffectParticleSystemSettings> m_settings; // 0x08
    int m_action;                                            // 0x0c
    int m_event;                                             // 0x10
    CDaviRCPtr<CUnkMarkerNode> m_node;                       // 0x14
    CUnkCalledPtr<CDaviIniFile> m_file;                      // 0x18
    CDaviRC* m_effect; // 0x1c: a counted pointer to the reference of its effect (particle_event_effects.cpp)
    CDaviRCPtr<CEffectParticleLaunchPadSettings> m_pad;      // 0x20
};

// The section is that of the event, the settings are those of the system that the event belongs to. Without its file the
// event loses its action and its event again (0x004f5e80); 0x004f5e60 then says no, and 0x004f6f50 drops it.
// FUNCTION: KNIGHTRIDER 0x004f5bb0
void CEffectParticleSystemEvent::Unk0x004f5bb0(
    IniSection* p_section, CEffectParticleSystemSettings* p_parent, void* p_level)
{
    m_action = Unk0x004f5ac0(p_section->ReadString("Action", Unk0x004f5a70(m_action)));
    m_event = Unk0x004f5b60(p_section->ReadString("Event", Unk0x004f5b10(m_event)));
    {
        DaviString name = p_section->ReadString("IniFile", "");
        DaviString path = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(name, "INI");
        CDaviIniFile* file = CDaviIniFileSystem::Default()->Open(path, false);
        if (file) {
            m_file = file;
            m_node = new CUnkMarkerNode;
            m_settings = new CEffectParticleSystemSettings(p_parent->Owner());
            reinterpret_cast<CUnkParticleReader*>(m_settings.Get())
                ->Unk0x004f72b0(m_node.Get(), file, reinterpret_cast<int>(p_level));
        }
        else {
            reinterpret_cast<CLeaf0x004f5e80*>(this)->Unk0x004f5e80();
        }
    }
    if (m_file.Get()) {
        DaviString name = p_section->ReadString("LaunchPadSection", "");
        if (name.Length() == 0) {
            name = "DefaultLaunchPad";
        }
        IniSection* pad = m_file->FindSection(name.Text());
        if (!pad) {
            pad = reinterpret_cast<IniSection*>(
                reinterpret_cast<CDaviSettingList*>(m_file.Get())->Unk0x004dc210(name.Text()));
        }
        m_pad = new CEffectParticleLaunchPadSettings;
        m_pad->Unk0x004f1220(pad);
    }
}

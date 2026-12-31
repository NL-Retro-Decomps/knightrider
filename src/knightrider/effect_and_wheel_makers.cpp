// Factories of a particle system for an event and of a wheel. CDaviGameObjectWithVehiclePhysicsWheelType is the game's
// name (from its RTTI), the others are ours.

#include "davi_rc_ptr.h"
#include "davi_string.h"

class CDaviIniFile;
class CUnkEffectObject;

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

class CUnk0x004b5270 {
public:
    void* Unk0x004b5270(const DaviString& p_name); // name_lookups.cpp
};

class CUnkLevelObjects {
public:
    void Unk0x004b5560(void* p_object);
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004b5560
void CUnkLevelObjects::Unk0x004b5560(void* p_object)
{
}
#pragma auto_inline(on)

class CUnk0x004bdeb0;

DaviString Unk0x004f5b10(int p_value); // particle_setting_words.cpp
CUnkEffectObject* Unk0x004f4de0(
    int p_number, void* p_state, CDaviIniFile* p_file, int p_a, CUnk0x004bdeb0* p_type, int p_unk); // race_reset.cpp

class CUnkEventEffect {
public:
    CUnkEffectObject* Unk0x004f60c0(void* p_level);

    char m_unk0x00[0x08];
    int m_unk0x08; // 0x08
    char m_unk0x0c[0x10 - 0x0c];
    int m_event; // 0x10
    int m_unk0x14;
    CDaviIniFile* m_file; // 0x18
};

// FUNCTION: KNIGHTRIDER 0x004f60c0
CUnkEffectObject* CUnkEventEffect::Unk0x004f60c0(void* p_level)
{
    CUnk0x004bdeb0* type = static_cast<CUnk0x004bdeb0*>(
        static_cast<CUnk0x004b5270*>(p_level)->Unk0x004b5270("EffectParticleSystem"));
    DaviString name = DaviString::Format("EVENT PARTICLE SYSTEM %s", Unk0x004f5b10(m_event).Text());
    CDaviRCPtr<CUnkMarkerNode> node(new CUnkMarkerNode);
    int unk0x08 = m_unk0x08;
    CDaviIniFile* file = m_file;
    CUnkEffectObject* effect = Unk0x004f4de0(
        reinterpret_cast<int>(&name), node.Get(), file, reinterpret_cast<int>(p_level), type, unk0x08);
    static_cast<CUnkLevelObjects*>(p_level)->Unk0x004b5560(effect);
    return effect;
}

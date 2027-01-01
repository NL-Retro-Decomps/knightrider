// Short methods that hand their work to a member or to a sibling method. The names are ours.

#include <stdlib.h>
#include <string.h>

#include "davi_string.h"

#pragma auto_inline(off)

struct IniSection;

class CUnkHullPart;

struct CUnkParticleProperties {
    CUnkHullPart** m_items; // 0x00
    int m_count;            // 0x04
    int m_capacity;         // 0x08
};

// The name is the game's (from its RTTI).
class CEffectParticleNiCache {
public:
    void Unk0x004f2720(IniSection* p_section, CUnkParticleProperties* p_properties); // particle_picture_properties.cpp
};

class CUnkPropertySet {
public:
    void Unk0x004f7ae0(IniSection* p_section, CEffectParticleNiCache* p_maker);

    char m_unk0x00[0x38];
    CUnkParticleProperties m_properties; // 0x38
};

// FUNCTION: KNIGHTRIDER 0x004f7ae0
void CUnkPropertySet::Unk0x004f7ae0(IniSection* p_section, CEffectParticleNiCache* p_maker)
{
    p_maker->Unk0x004f2720(p_section, &m_properties);
}

struct CUnkSoundBank {
    bool Unk0x004d6df0(); // trivial_methods.cpp
};

CUnkSoundBank* Unk0x004d6cc0(); // voice_factory.cpp

class CUnkOptionalSound {
public:
    bool Unk0x004d29a0();

    char m_unk0x00[0x38];
    bool m_used; // 0x38
};

// FUNCTION: KNIGHTRIDER 0x004d29a0
bool CUnkOptionalSound::Unk0x004d29a0()
{
    if (m_used) {
        return Unk0x004d6cc0()->Unk0x004d6df0();
    }
    return true;
}

struct CUnkPoseSource;

class CUnkKindHolder {
public:
    int Unk0x004e29b0(); // leaf_methods_three.cpp
};

class CUnkPosed {
public:
    void Unk0x004e3170(const CUnkPoseSource* p_source); // tiny_methods2.cpp
};

class CUnkSelfPosed {
public:
    void Unk0x004e3150();
};

// FUNCTION: KNIGHTRIDER 0x004e3150
void CUnkSelfPosed::Unk0x004e3150()
{
    int source = reinterpret_cast<CUnkKindHolder*>(this)->Unk0x004e29b0();
    if (source) {
        reinterpret_cast<CUnkPosed*>(this)->Unk0x004e3170(reinterpret_cast<const CUnkPoseSource*>(source));
    }
}

class CUnkCarPick {
public:
    void Unk0x0051de70(); // leaf_methods_three.cpp
};

class CUnk0x00532ff0 {
public:
    void Unk0x00533810(); // flag_calls.cpp
};

class CUnkPickLoader {
public:
    void Unk0x0051da50(int p_unused);

    char m_unk0x00[0x30];
    CUnkCarPick* m_pick; // 0x30
};

// FUNCTION: KNIGHTRIDER 0x0051da50
void CUnkPickLoader::Unk0x0051da50(int p_unused)
{
    m_pick->Unk0x0051de70();
    reinterpret_cast<CUnk0x00532ff0*>(this)->Unk0x00533810();
}

class CUnkEngineVoice {
public:
    void Unk0x0056f700(int p_unk); // leaf_methods_three.cpp
};

class CUnk0x0056f730 {
public:
    void Unk0x0056f730(); // leaf_methods_three.cpp
};

class CUnkVoiceRestarter {
public:
    void Unk0x0041c480();

    char m_unk0x00[0x10];
    CUnkEngineVoice* m_voice; // 0x10
};

// FUNCTION: KNIGHTRIDER 0x0041c480
void CUnkVoiceRestarter::Unk0x0041c480()
{
    m_voice->Unk0x0056f700(4);
    reinterpret_cast<CUnk0x0056f730*>(m_voice)->Unk0x0056f730();
}

// FUNCTION: KNIGHTRIDER 0x004de9d0
bool Unk0x004de9d0()
{
    return rand() % 2 == 0;
}

class CUnkNamedList {
public:
    const DaviString& Unk0x004efe00(const DaviString& p_name); // effect_updates.cpp
};

class CUnkNamedListUser {
public:
    const DaviString& Unk0x004f8f30(const DaviString& p_name);
    void Unk0x004f8ee0(void* p_from, const DaviString& p_name);

    char m_unk0x00[0xdc];
    CUnkNamedList* m_list; // 0xdc
};

// The name that the list has for this one, or the name itself where there is no list.
// FUNCTION: KNIGHTRIDER 0x004f8f30
const DaviString& CUnkNamedListUser::Unk0x004f8f30(const DaviString& p_name)
{
    return m_list ? m_list->Unk0x004efe00(p_name) : p_name;
}

class CDaviGameObject {
public:
    void Unk0x004b7570(void* p_from, const DaviString& p_text); // scene_children.cpp
};

// FUNCTION: KNIGHTRIDER 0x004f8ee0
void CUnkNamedListUser::Unk0x004f8ee0(void* p_from, const DaviString& p_name)
{
    reinterpret_cast<CDaviGameObject*>(this)->Unk0x004b7570(p_from, Unk0x004f8f30(p_name));
}

class CUnkCameraState {
public:
    CUnkCameraState(); // tiny_methods2.cpp

    char m_unk0x00[0x1c];
};

class CUnkCameraStateWithFlags : public CUnkCameraState {
public:
    CUnkCameraStateWithFlags();

    int m_unk0x1c;
    bool m_unk0x20;
    bool m_unk0x21;
};

// FUNCTION: KNIGHTRIDER 0x0050c100
CUnkCameraStateWithFlags::CUnkCameraStateWithFlags() : m_unk0x1c(0), m_unk0x20(false), m_unk0x21(false)
{
}

class CUnkShadowLayer {
public:
    void Unk0x005ffc10();
    void Unk0x005ffb10(float p_delta);
};

// STUB: KNIGHTRIDER 0x005ffc10
void CUnkShadowLayer::Unk0x005ffc10()
{
}

// STUB: KNIGHTRIDER 0x005ffb10
void CUnkShadowLayer::Unk0x005ffb10(float p_delta)
{
}

class CUnkShadowLayers {
public:
    void Unk0x00605aa0();
    void Unk0x00605a70(float p_delta);

    char m_unk0x00[0x58];
    CUnkShadowLayer* m_layers[32]; // 0x58
};

// FUNCTION: KNIGHTRIDER 0x00605a70
void CUnkShadowLayers::Unk0x00605a70(float p_delta)
{
    for (int i = 0; i < 32; i++) {
        m_layers[i]->Unk0x005ffb10(p_delta);
    }
}

// FUNCTION: KNIGHTRIDER 0x00605aa0
void CUnkShadowLayers::Unk0x00605aa0()
{
    for (int i = 0; i < 32; i++) {
        m_layers[i]->Unk0x005ffc10();
    }
}

class CUnkTreeBuilder {
public:
    int Unk0x005f6110(int p_unk);
};

// STUB: KNIGHTRIDER 0x005f6110
int CUnkTreeBuilder::Unk0x005f6110(int p_unk)
{
    return 0;
}

struct CUnkBuilderOwner {
    char m_unk0x00[0x14];
    CUnkTreeBuilder* m_builder; // 0x14
};

class CUnkBuiltObject {
public:
    void Unk0x004cc7c0(int p_unk);

    char m_unk0x00[0x10];
    int m_built; // 0x10
    char m_unk0x14[0xc0 - 0x14];
    CUnkBuilderOwner* m_owner; // 0xc0
};

// FUNCTION: KNIGHTRIDER 0x004cc7c0
void CUnkBuiltObject::Unk0x004cc7c0(int p_unk)
{
    CUnkTreeBuilder* builder = m_owner->m_builder;
    m_built = builder->Unk0x005f6110(p_unk);
}

// Compares two strings.
// FUNCTION: KNIGHTRIDER 0x004e8390
int Unk0x004e8390(const DaviString& p_first, const DaviString& p_second)
{
    return p_first.CompareNoCase(p_second);
}

struct CUnkSizedItem {
    char m_unk0x00[0x0c];
    int m_size; // 0x0c
};

extern int g_unk0x00675750;

// GLOBAL: KNIGHTRIDER 0x00675750
int g_unk0x00675750;

class CUnkSizeCounter {
public:
    void Unk0x00601600(CUnkSizedItem* p_item);
    void Unk0x00601630(CUnkSizedItem* p_item);
};

// FUNCTION: KNIGHTRIDER 0x00601600
void CUnkSizeCounter::Unk0x00601600(CUnkSizedItem* p_item)
{
    if (p_item->m_size) {
        g_unk0x00675750 += p_item->m_size;
        Unk0x00601630(p_item);
    }
}

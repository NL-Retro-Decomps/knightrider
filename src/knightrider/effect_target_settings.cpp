// The settings that effect types with a target describe. The effect class names are the game's (from its
// RTTI); the names of the other classes and of all functions are ours.

#include "object_types.h"

// 0x004b9a60: takes the help text of a setting and does nothing with it.
class CDaviSettingInfo {
public:
    void Unk0x004b9a60(const DaviString& p_help);
};

class CDaviSettingCategory {
public:
    CDaviSettingInfo* Unk0x004dca10(const char* p_name, const char* p_default);
};

class CDaviSettingList {
public:
    CDaviSettingCategory* Unk0x004dc210(const char* p_name);
};

// FUNCTION: KNIGHTRIDER 0x004eaab0
void CEffectAnimatedCoronaType::Unk0x004eaab0(CDaviSettingList* p_settings)
{
    CDaviSettingCategory* category = p_settings->Unk0x004dc210("Effect");
    category->Unk0x004dca10("EffectName", "")->Unk0x004b9a60("The EffectName setting is the ID for (effect-related)nodes in general. It is used to reference 'targets' and 'materials'");
    category->Unk0x004dca10("TargetName", "")->Unk0x004b9a60("The TargetName identifies a 'target' whose 'effectname' setting equals this value. In case of a AnimatedCorona, the 'target' is the endpoint of the AnimatedCorona.");
}

// FUNCTION: KNIGHTRIDER 0x004eaf70
void CEffectAnimatedLightType::Unk0x004eaf70(CDaviSettingList* p_settings)
{
    CDaviSettingCategory* category = p_settings->Unk0x004dc210("Effect");
    category->Unk0x004dca10("EffectName", "")->Unk0x004b9a60("The EffectName setting is the ID for (effect-related)nodes in general. It is used to reference 'targets' and 'materials'");
    category->Unk0x004dca10("TargetName", "")->Unk0x004b9a60("The TargetName identifies a 'target' whose 'effectname' setting equals this value. In case of a AnimatedLight, the 'target' is the endpoint of the AnimatedLight.");
}

// FUNCTION: KNIGHTRIDER 0x004eee90
void CEffectTrailType::Unk0x004eee90(CDaviSettingList* p_settings)
{
    CDaviSettingCategory* category = p_settings->Unk0x004dc210("Effect");
    category->Unk0x004dca10("EffectName", "")->Unk0x004b9a60("The EffectName setting is the ID for (effect-related)nodes in general. It is used to reference 'targets' and 'materials'");
    category->Unk0x004dca10("TargetName", "")->Unk0x004b9a60("The TargetName identifies a 'target' whose 'effectname' setting equals this value. In case of a Trail, the 'target' is the endpoint of the Trail.");
}

// FUNCTION: KNIGHTRIDER 0x004f08d0
void CEffectGlowableTextureType::Unk0x004f08d0(CDaviSettingList* p_settings)
{
    CDaviSettingCategory* category = p_settings->Unk0x004dc210("Effect");
    category->Unk0x004dca10("EffectName", "")->Unk0x004b9a60("The EffectName setting is the ID for (effect-related)nodes in general. It is used to reference 'targets' and 'materials'");
    category->Unk0x004dca10("TargetName", "")->Unk0x004b9a60("The TargetName identifies a 'target' whose 'effectname' setting equals this value. In case of a GlowableTexture, the 'target' is the endpoint of the GlowableTexture.");
}

// FUNCTION: KNIGHTRIDER 0x004f9020
void CEffectPlanetoidType::Unk0x004f9020(CDaviSettingList* p_settings)
{
    CDaviSettingCategory* category = p_settings->Unk0x004dc210("Effect");
    category->Unk0x004dca10("EffectName", "")->Unk0x004b9a60("The EffectName setting is the ID for (effect-related)nodes in general. It is used to reference 'targets' and 'materials'");
    category->Unk0x004dca10("TargetName", "")->Unk0x004b9a60("The TargetName identifies a 'target' whose 'effectname' setting equals this value. In case of a Planetoid, the 'target' is the endpoint of the Planetoid.");
}

// FUNCTION: KNIGHTRIDER 0x004eaa70
CEffectAnimatedCoronaType::CEffectAnimatedCoronaType() : CDaviGameObjectType("EffectAnimatedCorona")
{
}

// FUNCTION: KNIGHTRIDER 0x004eaf30
CEffectAnimatedLightType::CEffectAnimatedLightType() : CDaviGameObjectType("EffectAnimatedLight")
{
}

// FUNCTION: KNIGHTRIDER 0x004f9ed0
CEffectTrailType::CEffectTrailType() : CDaviGameObjectType("EffectTrail")
{
}

// FUNCTION: KNIGHTRIDER 0x004f0890
CEffectGlowableTextureType::CEffectGlowableTextureType() : CDaviGameObjectType("EffectGlowableTexture")
{
}

// FUNCTION: KNIGHTRIDER 0x004f8fe0
CEffectPlanetoidType::CEffectPlanetoidType() : CDaviGameObjectType("EffectPlanetoid")
{
}

// The definitions come last and are kept out of line.
#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x004b9a60
void CDaviSettingInfo::Unk0x004b9a60(const DaviString& p_help)
{
}

// Placeholders: these two are not matched yet.

// STUB: KNIGHTRIDER 0x004dc210
CDaviSettingCategory* CDaviSettingList::Unk0x004dc210(const char* p_name)
{
    return 0;
}

// STUB: KNIGHTRIDER 0x004dca10
CDaviSettingInfo* CDaviSettingCategory::Unk0x004dca10(const char* p_name, const char* p_default)
{
    return 0;
}

#pragma auto_inline(on)

// Deleting destructors. A destructor marked STUB is not matched yet.
#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x00426650
CGOSafepointTriggerType::~CGOSafepointTriggerType()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00426520
// CGOSafepointTriggerType::`scalar deleting destructor'

#pragma auto_inline(on)

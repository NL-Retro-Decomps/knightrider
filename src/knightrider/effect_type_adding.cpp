// Giving a level the types of all effects. The class names are the game's (from its RTTI), except CUnkItemSink and
// CUnkType0x004f9530, which are ours, and so are the names of the functions.

#include "object_types.h"

class CUnkItemSink {
public:
    void Unk0x004b5470(int p_item); // game_level_type_adding.cpp
};

// CEffectRealTimeEnvMapType in the game's RTTI. The constructor is written under this name, in leaf_methods_five.cpp.
class CUnkType0x004f9530 : public CDaviGameObjectType {
public:
    CUnkType0x004f9530();

    int m_unk0x34; // 0x34
};

static inline void AddType(CUnkItemSink* p_level, CDaviGameObjectType* p_type)
{
    p_level->Unk0x004b5470(reinterpret_cast<int>(p_type));
}

// FUNCTION: KNIGHTRIDER 0x004e93b0
void Unk0x004e93b0(CUnkItemSink* p_level)
{
    AddType(p_level, new CEffectBoltType);
    AddType(p_level, new CEffectGlowableTextureType);
    AddType(p_level, new CEffectAnimatedCoronaType);
    AddType(p_level, new CEffectPlanetoidType);
    AddType(p_level, new CEffectTrailType);
    AddType(p_level, new CEffectAnimatedLightType);
    AddType(p_level, new CEffectAnimationControllerType);
    AddType(p_level, new CEffectPhysicsType);
    AddType(p_level, new CEffectAnimatedSoundType);
    AddType(p_level, new CEffectDummyType);
    AddType(p_level, new CUnkType0x004f9530);
    AddType(p_level, new CEffectParticleSystemType);
    AddType(p_level, new CEffectDeformerBendType);
}

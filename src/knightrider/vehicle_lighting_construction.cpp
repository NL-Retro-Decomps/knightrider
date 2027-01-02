// The constructor of the lighting of a vehicle, and the making of its light. CVehicleLighting is the game's name (from
// its RTTI) and NiDirectionalLight the engine's, the others are ours.

#include "vehicle_lighting.h"

extern CUnkTriple3 g_unk0x0065ce60; // the zero vector, of small_vectors.cpp
extern CUnkTriple3 g_unk0x0065cff8; // corona_construction.cpp: LIKELY a colour

struct CUnkBackColour;
extern CUnkBackColour g_unk0x0065c9e0; // ni_application_start.cpp: LIKELY black

class CUnkNamedParticles {
public:
    void Unk0x0058c460(const char* p_name); // the engine's: sets the name of a node
};

class CUnkLit {
public:
    void Unk0x00578ab0(void* p_listener); // voice_updating_3d.cpp: adds what the light shines on
};

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b5b0(); // leaf_methods_three.cpp
};

// This empty body is not the engine's: it only gives the call a name. Without it, this call and the one of the light's
// constructor cannot be told apart.
#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x0058c460
// CUnkNamedParticles::Unk0x0058c460

void CUnkNamedParticles::Unk0x0058c460(const char* p_name)
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x005105e0
CVehicleLighting::CVehicleLighting(CUnkEngineNode* p_node, CDaviIniFile* p_file, const CUnkLevelEvent* p_event)
    : m_node(p_node), m_first(true), m_looks(true), m_unk0x0e(false), m_place(g_unk0x0065ce60), m_light(0),
      m_wanted(g_unk0x0065cff8), m_start(g_unk0x0065cff8), m_colour(g_unk0x0065cff8), m_wantedLevel(1.0f),
      m_startLevel(1.0f), m_fade(g_unk0x00613b5c), m_follows(true), m_fades(true), m_dimmer(0.5f), m_maxDimmer(0.9f),
      m_multiply(1.0f), m_fadeTime(0.4f), m_darkestSum(0.0f), m_quadratic(true), m_ambient(0), m_rangeInUse(true),
      m_range(0.15f, 1.0f, 1.0f, 0.4f), m_fixed(0.0f, 0.0f, 0.0f), m_vertexColor(1.0f)
{
    CUnkTriple3 darkest(0.25f, 0.25f, 0.25f);
    Unk0x005107e0(darkest);
    Unk0x00511580(p_file, p_event);
}

// Makes a light like the sun of the level. LIKELY it shines on the vehicle only: the vehicle's node is the one thing that
// is given to it here (0x00578ab0).
// FUNCTION: KNIGHTRIDER 0x00510a50
NiDirectionalLight* CVehicleLighting::Unk0x00510a50(CUnkLitLevel* p_level)
{
    NiDirectionalLight* sun = p_level->m_sun->m_light;
    NiDirectionalLight* light = new NiDirectionalLight;
    reinterpret_cast<CUnkNamedParticles*>(light)->Unk0x0058c460("CarLight");
    light->m_turn = sun->m_worldTurn;
    light->SetDimmer(sun->m_dimmer);
    if (m_ambient == 0) {
        light->SetAmbient(sun->m_ambient);
    }
    else if (m_ambient == 2) {
        light->SetAmbient(m_fixed);
    }
    else {
        light->SetAmbient(CUnkTriple3(0.0f, 0.0f, 0.0f));
    }
    light->SetDiffuse(sun->m_diffuse);
    light->SetSpecular(reinterpret_cast<const CUnkTriple3&>(g_unk0x0065c9e0));
    light->m_on = true;
    reinterpret_cast<CUnkLit*>(light)->Unk0x00578ab0(m_node.Get());
    light->Unk0x60(-1.0f, true);
    p_level->m_view->m_scene->Unk0x9c(light, true);
    light->Unk0x60(-1.0f, true);
    reinterpret_cast<CUnkSceneNodeTimer*>(m_node.Get())->Unk0x0056b5b0();
    return light;
}

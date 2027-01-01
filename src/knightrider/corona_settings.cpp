// Reading the settings of a corona. CDaviGameObjectCorona is the game's name (from its RTTI); the other names are ours.

#include "corona_object.h"

#include <math.h>
#include <string.h>

// The type NiSpotLight: 0x00598100 gives it that name.
// GLOBAL: KNIGHTRIDER 0x0065cf50
CUnkRtti g_unk0x0065cf50;

// The type NiDirectionalLight: 0x00577aa0 gives it that name.
// GLOBAL: KNIGHTRIDER 0x0065cae0
CUnkRtti g_unk0x0065cae0;

extern CUnkTriple3 g_unk0x0065ce60; // the zero vector, of small_vectors.cpp

// The nested choice makes the compiler test the result again, as the original does.
inline CDaviGameState* Cast(const CUnkRtti* p_rtti, CDaviGameState* p_node)
{
    return p_node ? (p_node->IsKindOf(p_rtti) ? p_node : 0) : 0;
}

// Gives the corona the colour, the place and the turn of the light; the section "CORONA" gives the colour and the place
// without a light, or where it has the setting that overrides the light. With a spot light or a directional one the
// direction is the constant (1, 0, 0), which 0x00600080 turns with the corona; with any other light, without one, or with
// OverrideLightDirection, it comes from the section. Then reads the other settings, and says in p_removeChildren whether
// RemoveChildren is on.
// FUNCTION: KNIGHTRIDER 0x004b8eb0
void CDaviGameObjectCorona::Unk0x004b8eb0(CDaviIniFile* p_file, CUnkCoronaLightNode* p_light, bool* p_removeChildren)
{
    IniSection* section = p_file->FindSection("CORONA");
    if (p_light) {
        m_node->m_own.m_turn = p_light->m_own.m_turn;
        m_node->SetPlace(p_light->m_own.m_place);
        m_node->m_own.m_scale = static_cast<float>(fabs(p_light->m_own.m_scale));
        m_node->UpdateAll();
        m_node->m_colour = p_light->m_diffuse;
    }
    if (!p_light || section->GetBool("OverrideLightColor", false)) {
        float red = section->GetFloat("Color.R", 255.0f);
        float green = section->GetFloat("Color.G", 255.0f);
        float blue = section->GetFloat("Color.B", 255.0f);
        m_node->m_colour = CUnkTriple3(red / 255.0f, green / 255.0f, blue / 255.0f);
    }
    if (p_light) {
        m_node->SetPlace(p_light->m_own.m_place);
    }
    if (!p_light || section->GetBool("OverrideLightTranslate", false)) {
        float x = section->GetFloat("Translate.X", 0.0f);
        float y = section->GetFloat("Translate.Y", 0.0f);
        float z = section->GetFloat("Translate.Z", 0.0f);
        m_node->SetPlace(CUnkTriple3(x, y, z));
    }
    m_node->UpdateAll();
    bool directed = false;
    if (p_light) {
        CDaviGameState* spot = Cast(&g_unk0x0065cf50, p_light);
        if (spot) {
            m_node->m_direction = CUnkTriple3(1.0f, 0.0f, 0.0f);
            directed = true;
        }
        else {
            CDaviGameState* directional = Cast(&g_unk0x0065cae0, p_light);
            if (directional) {
                m_node->m_direction = CUnkTriple3(1.0f, 0.0f, 0.0f);
                directed = true;
            }
            else {
                m_node->m_direction = g_unk0x0065ce60;
            }
        }
    }
    if (!directed || section->GetBool("OverrideLightDirection", false)) {
        float x = section->GetFloat("Direction.X", 0.0f);
        float y = section->GetFloat("Direction.Y", 0.0f);
        float z = section->GetFloat("Direction.Z", 0.0f);
        m_node->m_direction = CUnkTriple3(x, y, z);
    }
    m_node->m_on = section->GetInt("Enable", 1) == 1;
    m_node->m_fadeInSpeed = section->GetFloat("FadeInSpeed", 2.1f);
    m_node->m_fadeOutSpeed = section->GetFloat("FadeOutSpeed", 2.1f);
    DaviString test = section->ReadString("VisibilityTest", "Always");
    if (!_strcmpi(test.Text(), "ZBuffer")) {
        m_node->SetVisibilityTest(1);
    }
    else if (!_strcmpi(test.Text(), "RayCast")) {
        m_node->SetVisibilityTest(2);
    }
    else {
        m_node->SetVisibilityTest(0);
    }
    m_node->m_rayCastZBias = section->GetFloat("RayCastZBias", 0.0f);

    CUnkInfluence influence;
    influence.m_constant = section->GetFloat("InfluenceViewAngleOnSize.Constant", 0.0f);
    influence.m_linear = section->GetFloat("InfluenceViewAngleOnSize.Linear", 0.0f);
    influence.m_quadratic = section->GetFloat("InfluenceViewAngleOnSize.Quadratic", 0.0f);
    m_node->SetInfluence(true, CDaviNiCorona::c_size, influence);
    influence.m_constant = section->GetFloat("InfluenceViewAngleOnAngle.Constant", 0.0f);
    influence.m_linear = section->GetFloat("InfluenceViewAngleOnAngle.Linear", 0.0f);
    influence.m_quadratic = section->GetFloat("InfluenceViewAngleOnAngle.Quadratic", 0.0f);
    m_node->SetInfluence(true, CDaviNiCorona::c_angle, influence);
    influence.m_constant = section->GetFloat("InfluenceViewAngleOnOpacity.Constant", 0.0f);
    influence.m_linear = section->GetFloat("InfluenceViewAngleOnOpacity.Linear", 0.0f);
    influence.m_quadratic = section->GetFloat("InfluenceViewAngleOnOpacity.Quadratic", 0.0f);
    m_node->SetInfluence(true, CDaviNiCorona::c_opacity, influence);

    influence.m_constant = section->GetFloat("InfluenceDistanceOnSize.Constant", 0.09f);
    influence.m_linear = section->GetFloat("InfluenceDistanceOnSize.Linear", 0.0f);
    influence.m_quadratic = section->GetFloat("InfluenceDistanceOnSize.Quadratic", 0.0f);
    m_node->SetInfluence(false, CDaviNiCorona::c_size, influence);
    influence.m_constant = section->GetFloat("InfluenceDistanceOnAngle.Constant", 0.0f);
    influence.m_linear = section->GetFloat("InfluenceDistanceOnAngle.Linear", 0.001f);
    influence.m_quadratic = section->GetFloat("InfluenceDistanceOnAngle.Quadratic", 0.0f);
    m_node->SetInfluence(false, CDaviNiCorona::c_angle, influence);
    influence.m_constant = section->GetFloat("InfluenceDistanceOnOpacity.Constant", 0.8f);
    influence.m_linear = section->GetFloat("InfluenceDistanceOnOpacity.Linear", 0.0f);
    influence.m_quadratic = section->GetFloat("InfluenceDistanceOnOpacity.Quadratic", 0.0f);
    m_node->SetInfluence(false, CDaviNiCorona::c_opacity, influence);

    m_node->SetMinSize(section->GetFloat("MinSize", m_node->MinSize()));
    m_node->SetMinOpacity(section->GetFloat("MinOpacity", m_node->MinOpacity()));
    *p_removeChildren = section->GetBool("RemoveChildren", false);
}

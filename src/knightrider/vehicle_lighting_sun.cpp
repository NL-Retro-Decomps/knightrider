// Makes the sun of a level from its settings. CDaviGameObjectType and CDaviGameObjectSunType are the game's names (from
// its RTTI), and so is CVehicleLighting::CreateSun, the name that the function gives to the light (0x00641fcc).
// NiDirectionalLight is the engine's. The others are ours.

#include "vehicle_lighting.h"

#include <math.h>

#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

struct CUnkBackColour;
extern CUnkBackColour g_unk0x0065c9e0; // ni_application_start.cpp: LIKELY black

struct CUnkMatrix33 {
    float m_values[9];
};
extern CUnkMatrix33 g_unk0x0065cee0; // small_vectors.cpp: LIKELY the turn that changes nothing

class CLeaf0x004023f0 {
public:
    float Unk0x004023f0(); // leaf_getters_100c.cpp: the length
};

class CUnk0x004dd880 {
public:
    float Unk0x004dd880(int p_unk); // small_families.cpp: one of the numbers of a setting
};

class CUnkNamedParticles {
public:
    void Unk0x0058c460(const char* p_name); // the engine's: sets the name of a node
};

class CUnk0x004b5270 {
public:
    void* Unk0x004b5270(const DaviString& p_name); // name_lookups.cpp
};

class CUnkLevelObjects {
public:
    void Unk0x004b5560(void* p_object); // level_object_adding.cpp
};

class CUnkTextureNode;
class CDaviGameObject;
struct CUnkMakeInfo;

// GLOBAL: KNIGHTRIDER 0x0063bf58
// ??_R0?AVCDaviGameObjectSunType@@@8

class CDaviGameObjectType {
public:
    virtual ~CDaviGameObjectType();
};

class CDaviGameObjectSunType : public CDaviGameObjectType {
public:
    CDaviGameObject* Unk0x004bdce0(CUnkTextureNode* p_node, void* p_scene, CUnkMakeInfo* p_info); // strip_and_sun_makers.cpp
};

static inline CUnk0x004dd880* Setting(CDaviSettingCategory* p_settings, const char* p_name, const char* p_default)
{
    return reinterpret_cast<CUnk0x004dd880*>(p_settings->Unk0x004dca10(p_name, p_default));
}

// Reading y and z first was found by searching: it keeps the scale in a register until the end.
static inline void Normalize(CUnkTriple3& p_way)
{
    float length = reinterpret_cast<CLeaf0x004023f0*>(&p_way)->Unk0x004023f0();
    if (length > 0.000001f) {
        float scale = g_unk0x0060e420 / length;
        p_way.m_x *= scale;
        float y = p_way.m_y;
        p_way.m_y = y * scale;
        float z = p_way.m_z;
        p_way.m_z = z * scale;
    }
    else {
        p_way.m_x = 0.0f;
        p_way.m_y = 0.0f;
        p_way.m_z = 0.0f;
    }
}

// The first column of the turn is the way the light shines.
// FUNCTION: KNIGHTRIDER 0x00511120
void CVehicleLighting::CreateSun(CUnkDrawContext* p_context, CDaviIniFile* p_file)
{
    char sectionName[] = "sun";
    char ambientName[] = "ambient";
    char diffuseName[] = "diffuse";
    char dimmerName[] = "dimmer";
    char directionName[] = "direction";
    char positionName[] = "position";

    CDaviSettingCategory* settings = reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210(sectionName);
    CDaviRCPtr<NiDirectionalLight> light(new NiDirectionalLight);
    reinterpret_cast<CUnkNamedParticles*>(light.Get())->Unk0x0058c460("CVehicleLighting::CreateSun");

    CUnk0x004dd880* ambientSetting = Setting(settings, ambientName, "0,0,0");
    CUnkTriple3 ambient(
        ambientSetting->Unk0x004dd880(0), ambientSetting->Unk0x004dd880(1), ambientSetting->Unk0x004dd880(2));
    CUnk0x004dd880* diffuseSetting = Setting(settings, diffuseName, "1,1,1");
    CUnkTriple3 diffuse(
        diffuseSetting->Unk0x004dd880(0), diffuseSetting->Unk0x004dd880(1), diffuseSetting->Unk0x004dd880(2));
    float dimmer = reinterpret_cast<IniSection*>(settings)->GetFloatOrAdd(dimmerName, 1.0f);
    CUnk0x004dd880* directionSetting = Setting(settings, directionName, "0,0,0");
    CUnkTriple3 direction(
        directionSetting->Unk0x004dd880(0), directionSetting->Unk0x004dd880(1), directionSetting->Unk0x004dd880(2));
    Normalize(direction);
    CUnk0x004dd880* positionSetting = Setting(settings, positionName, "0,0,0");
    CUnkTriple3 position(
        positionSetting->Unk0x004dd880(0), positionSetting->Unk0x004dd880(1), positionSetting->Unk0x004dd880(2));

    light->SetAmbient(ambient);
    light->SetDiffuse(diffuse);
    light->SetSpecular(reinterpret_cast<const CUnkTriple3&>(g_unk0x0065c9e0));
    light->SetDimmer(dimmer);
    light->m_place = position;
    CUnkTurnValues turn = reinterpret_cast<const CUnkTurnValues&>(g_unk0x0065cee0);
    turn.m_values[0] = direction.m_x;
    turn.m_values[3] = direction.m_y;
    turn.m_values[6] = direction.m_z;
    light->m_turn = turn;
    p_context->m_level->m_view->m_scene->Unk0x9c(light.Get(), true);

    CDaviGameObjectSunType* type = dynamic_cast<CDaviGameObjectSunType*>(static_cast<CDaviGameObjectType*>(
        reinterpret_cast<CUnk0x004b5270*>(p_context->m_level)->Unk0x004b5270("Sun")));
    CDaviGameObject* sun = type->Unk0x004bdce0(
        reinterpret_cast<CUnkTextureNode*>(light.Get()), 0, reinterpret_cast<CUnkMakeInfo*>(p_context));
    reinterpret_cast<CUnkLevelObjects*>(p_context->m_level)->Unk0x004b5560(sun);
}

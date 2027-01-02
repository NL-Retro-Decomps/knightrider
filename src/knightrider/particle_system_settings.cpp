// Making a particle system for a node of the scene, from its settings. CParticleSystem, CParticleSystemType,
// NiParticleSystemNode, CDaviGameState and CDaviGameObjectFloatAnimationProperty are the game's names (from its RTTI
// and its templates), the others are ours. The settings have the game's names.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_memory.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "ini_file.h"

// The header's CDaviGameObject lacks 0x004b9740, which is called here, so its class gets another name in this file.
#define CDaviGameObject CDaviGameObjectApart
#include "particle_system.h"
#undef CDaviGameObject

#include <math.h>

// The defaults of the settings: particle_system_making.cpp.
extern const float g_unk0x00613cb0;
extern const float g_unk0x00613cb4;
extern const float g_unk0x00613cb8;
extern const float g_unk0x00613cbc;
extern const float g_unk0x00613cc0;
extern const float g_unk0x00613cc4;
extern const float g_unk0x00613cc8;
extern const float g_unk0x00613ccc;
extern const float g_unk0x00613cd0;
extern const float g_unk0x00613cd4;
extern const float g_unk0x00613cd8;
extern const float g_unk0x00613cdc;
extern const float g_unk0x00613ce0;
extern const float g_unk0x00613ce4;
extern const float g_unk0x00613ce8;
extern const float g_unk0x00613cec;
extern const float g_unk0x00613cf0;
extern const float g_unk0x00613cf4;
extern const float g_unk0x00613cf8;

// GLOBAL: KNIGHTRIDER 0x00613cd0
const float g_unk0x00613cd0 = 0.0f; // the size factor, in hundredths

struct CUnkPoint3;
struct CUnkTrailPoint;
extern CUnkPoint3 g_unk0x0065c930;     // scene_environment_effect.cpp: along x
extern CUnkTrailPoint g_unk0x0065cb00; // sibling_shapes.cpp: along y
extern CUnkTriple3 g_unk0x0065ce60;    // small_vectors.cpp: zero
extern DaviString g_unk0x0065bc08;     // static_names_split.cpp: "Smoke.tga"

// A node of the scene. Its release does not mark the count.
class CDaviGameState {
public:
    virtual ~CDaviGameState();
    virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4c();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5c();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6c();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7c();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8c();
    virtual void V90(); virtual void V94(); virtual void V98();
    virtual void Attach(CDaviGameState* p_child, bool p_unk);           // vtable+0x9c
    virtual CDaviRCPtr<CDaviGameState> Detach(CDaviGameState* p_child); // vtable+0xa0

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0x18 - 0x08];
    CDaviGameState* m_parent; // 0x18
    char m_unk0x1c[0x60 - 0x1c];
    CUnkMatrix33 m_worldTurn; // 0x60
    CUnkTriple3 m_worldPlace; // 0x84
    char m_unk0x90[0xe4 - 0x90];
    CDaviGameState** m_children; // 0xe4
    int m_unk0xe8;
    unsigned int m_size; // 0xec
};

// The linker kept one copy of equal copy constructors, the one of game_state_tree.cpp: it is declared here.
template <>
CDaviRCPtr<CDaviGameState>::CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

typedef CDaviRCPtr<CDaviGameState> CUnkStatePtr;

// The node that draws the particles; its constructor is in twin_copies.cpp.
class NiParticleSystemNode : public CDaviGameState {
public:
    NiParticleSystemNode(int p_system);
    virtual ~NiParticleSystemNode();

    void Unk0x004e32f0(); // deleting_destructors.cpp

    char m_unk0xf0[0x114 - 0xf0];
};

class CDaviGameObjectFloatAnimationProperty : public CDaviRC {
public:
    CDaviGameObjectFloatAnimationProperty(); // float_animation_property.cpp

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    // In place here, where the release of the file calls CDaviRC::DeleteThis.
    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    char m_unk0x08[0x1c - 0x08];
};

typedef CDaviRCPtr<CDaviGameObjectFloatAnimationProperty> CUnkAnimationPtr;

class CUnkReadThenDone {
public:
    void Unk0x004b8340(IniSection* p_section, void* p_unk); // tiny_calls2.cpp
};

struct CUnkLevelScene {
    char m_unk0x00[0x08];
    CDaviGameState* m_root; // 0x08
};

struct CUnkParticleLevel {
    char m_unk0x00[0x60];
    CUnkLevelScene* m_scene; // 0x60
};

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp: a path
};

class CUnkMemberSet {
public:
    bool Unk0x004dd9c0(CDaviIniRawTextEntry* p_member); // sorted_member_add.cpp
};

class CUnkBitmaps {
public:
    void* Unk0x0048cbf0(const DaviString& p_path); // lighting_settings.cpp: the picture of a file
};

class CUnkNamedParticles {
public:
    void Unk0x0058c460(const char* p_name); // the engine's: sets the name of a node
};

struct CUnkPlace;

class CUnkPlaced {
public:
    void Unk0x004e7ab0(const CUnkPlace& p_place); // small_tables.cpp
};

class CUnkMinePart {
public:
    void Unk0x004e7340(bool p_enabled); // leaf_methods_six.cpp
};

class CDaviGameObjectSPOSimWait {
public:
    void Unk0x004b7820(CDaviGameState* p_node, int p_unk); // object_node_setting.cpp
};

class CDaviGameObject {
public:
    void Unk0x004b9740(void* p_unk, bool p_value); // trigger_factory_methods.cpp
};

class CUnkExtraDataHolder {
public:
    void Unk0x004b7c90(bool p_attached); // leaf_methods_three.cpp
};

class CUnk0x004bdeb0 {
public:
    void* Unk0x004bdeb0(int p_unk); // small_methods.cpp: makes the object with this name
};

class CUnkTextSink {
public:
    void Unk0x004e3650(int p_system, DaviString p_name); // small_passers.cpp
};

struct CUnkReadColour {
    CUnkReadColour() {}

    float m_r;
    float m_g;
    float m_b;
    float m_a;
};

class CUnkColourChange;

DaviString Unk0x0048dda0(void* p_node);                                          // small_forwards.cpp: its name
void Unk0x004e9570(void* p_state, CDaviIniFile* p_file);                         // sound_settings.cpp
void Unk0x004e9200(CDaviGameState* p_node, bool p_children);                     // effect_children_action.cpp
float Unk0x004de9a0(float p_from, float p_to);                                   // driver_settings.cpp: any number between
DaviString Unk0x004dec70(const char* p_text, char p_separator, int p_index);     // text_field.cpp
float __cdecl Unk0x004dea20(const char* p_text, char p_separator, int p_unk);    // small_families.cpp
CUnkReadColour Unk0x004fae20(const DaviString& p_text, CUnkColourChange* p_change); // constructors_with_steps.cpp

// A text of parts with a comma between them; separated_text.h has its constructor only.
class CUnkSeparatedText {
public:
    CUnkSeparatedText(); // leaf_getters_50d.cpp

    DaviString Part(int p_index) const { return Unk0x004dec70(m_text.Text(), m_separator, p_index); }
    float Number(int p_index) const { return Unk0x004dea20(m_text.Text(), m_separator, p_index); }

    DaviString m_text; // 0x00
    char m_separator;  // 0x04
};

struct CUnkQuad;
CUnkQuad* Unk0x004fb660(const CUnkQuad* p_first, const CUnkQuad* p_last, CUnkQuad* p_to); // small_vectors.cpp: copies

struct CUnkFourWords {
    int m_words[4];
};

// Specialized as a whole, so that the compiler calls Reserve and does not put it in place.
template <>
class DaviArray<CUnkFourWords> {
public:
    void Reserve(int p_capacity); // leaf_methods_three.cpp

protected:
    CUnkFourWords* m_items; // 0x00
    int m_count;            // 0x04
    int m_capacity;         // 0x08
};

// The row of colours. The original has the growth in place for the one and calls it for the other.
class CUnkColourRow : public DaviArray<CUnkFourWords> {
public:
    int Grown(int p_needed) const
    {
        int extra = p_needed - m_count;
        int capacity = m_count + (m_count > extra ? m_count : extra);
        if (capacity > 0x7ffffff) {
            capacity = 0x7ffffff;
        }
        return capacity;
    }

    void AddInPlace(const CUnkReadColour& p_colour)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = Grown(m_count + 1);
            CUnkFourWords* items = (CUnkFourWords*) operator new(capacity * sizeof(CUnkFourWords));
            Unk0x004fb660(reinterpret_cast<CUnkQuad*>(m_items), reinterpret_cast<CUnkQuad*>(m_items + m_count),
                reinterpret_cast<CUnkQuad*>(items));
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CUnkReadColour(p_colour);
        m_count++;
    }

    void AddWithCall(const CUnkReadColour& p_colour)
    {
        if (m_count + 1 > m_capacity) {
            Reserve(Grown(m_count + 1));
        }
        new (m_items + m_count) CUnkReadColour(p_colour);
        m_count++;
    }
};

inline float Radians(float p_degrees)
{
    return p_degrees * 0.017453292f;
}

inline void Normalize(CUnkTriple3& p_vector)
{
    float length = static_cast<float>(sqrt(p_vector.Square()));
    if (length > 0.000001f) {
        float scale = 1.0f / length;
        p_vector.m_x *= scale;
        p_vector.m_y *= scale;
        p_vector.m_z *= scale;
    }
    else {
        p_vector.m_x = 0.0f;
        p_vector.m_y = 0.0f;
        p_vector.m_z = 0.0f;
    }
}

inline CUnkTriple3 Cross(const CUnkTriple3& p_a, const CUnkTriple3& p_b)
{
    return CUnkTriple3(p_a.m_y * p_b.m_z - p_a.m_z * p_b.m_y, p_a.m_z * p_b.m_x - p_a.m_x * p_b.m_z,
        p_a.m_x * p_b.m_y - p_a.m_y * p_b.m_x);
}

inline float Length(const CUnkTriple3& p_vector)
{
    return static_cast<float>(sqrt(p_vector.Square()));
}

// The type of a particle system, with what makes one.
class CUnkParticleSystemMaker : public CParticleSystemType {
public:
    CParticleSystem* Unk0x004e3690(
        CUnkStatePtr p_state, CDaviIniFile* p_file, CUnkParticleLevel* p_level, CUnk0x004844c0* p_application);

    int Number() const { return m_unk0x0c; }
};

inline IniSection* SectionOf(CDaviIniFile* p_file, const char* p_name)
{
    return reinterpret_cast<IniSection*>(reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210(p_name));
}

// Makes the particle system of a node. The settings come from the file, or from another file when that one has a name in
// IniFile. The system stands at the place of the node in the world and is drawn by a node of its own.
// Does not match yet: three values are read or pushed on the other side of a store next to them, and the 10.0 of
// MaxVisibleRangeMeters is a constant of this file here, where reccmp expects 0x0060f548 (float_constants.cpp).
// FUNCTION: KNIGHTRIDER 0x004e3690
CParticleSystem* CUnkParticleSystemMaker::Unk0x004e3690(
    CUnkStatePtr p_state, CDaviIniFile* p_file, CUnkParticleLevel* p_level, CUnk0x004844c0* p_application)
{
    CDaviGameState* state = p_state.Get();
    CUnkSeparatedText parts;
    parts.m_separator = ',';
    DaviString name = DaviString::Format("%s_%d", Unk0x0048dda0(p_state.Get()).Text(), Number());
    CParticleSystem* system = static_cast<CParticleSystem*>(
        reinterpret_cast<CUnk0x004bdeb0*>(this)->Unk0x004bdeb0(reinterpret_cast<int>(&name)));
    CUnkTriple3 place = state->m_worldPlace;
    reinterpret_cast<CUnkStatePtr&>(system->m_first) = state;
    reinterpret_cast<CUnkStatePtr&>(system->m_second) = state->m_parent;
    reinterpret_cast<CUnkPlaced*>(system)->Unk0x004e7ab0(reinterpret_cast<const CUnkPlace&>(place));
    system->m_unk0x1b4 = place;
    system->m_rotation = state->m_worldTurn;
    DaviString ini = reinterpret_cast<CDaviSettingList*>(p_file)
                         ->Unk0x004dc210("ParticleSystem")
                         ->Unk0x004dca10("IniFile", "")
                         ->Unk0x004dd850();
    if (ini.Length()) {
        DaviString path = p_application->Unk0x004844c0(ini, "Ini");
        CDaviRCPtr<CDaviIniFile> file = CDaviIniFileSystem::Default()->OpenCounted(path);
        reinterpret_cast<CUnkMemberSet*>(&m_unk0x18)
            ->Unk0x004dd9c0(reinterpret_cast<CDaviIniRawTextEntry*>(file.Get()));
        p_file = file.Get();
    }
    Unk0x004e9570(state, p_file);
    Unk0x004e9200(state, false);
    IniSection* section = SectionOf(p_file, "ParticleSystem");
    system->m_rows = section->GetInt("MaximumNumber", 10);
    system->m_growth = section->GetFloat("GrowthAccelerator", 1.0f);
    system->m_gravity = section->GetFloat("Gravity", g_unk0x00613cb0);
    system->m_radius = section->GetFloat("GenerationRadius", g_unk0x00613cb4);
    system->m_distortion = section->GetBool("Distortion", false);
    system->m_stretchTime = section->GetFloat("StretchTime", g_unk0x00613cb8);
    int blendMode = section->GetInt("BlendMode", system->m_blendMode);
    if (blendMode < 0 || blendMode >= 4) {
        blendMode = system->m_blendMode;
    }
    system->m_blendMode = blendMode;
    system->m_startRotation = Radians(section->GetFloat("StartRotation", g_unk0x00613cbc));
    system->m_groundPlaneType = section->GetInt("GroundPlaneType", 0);
    system->m_groundPlaneZ = section->GetFloat("GroundPlaneZ", g_unk0x00613cc0);
    system->m_airFriction = section->GetFloat("AirFriction", g_unk0x00613cc4);
    system->m_bounceElasticity = section->GetFloat("BounceElasticity", g_unk0x00613cc8);
    system->m_delayTime = section->GetFloat("DelayTime", g_unk0x00613ccc);
    system->m_moving = section->GetBool("Moving", system->m_moving);
    float range = section->GetFloat("MaxVisibleRangeMeters", -1.0f);
    if (range > 0.0f) {
        system->m_maximumRange = range * 10.0f;
    }
    int interpolate = section->GetInt("InterpolatePosition", system->m_interpolate);
    if (interpolate < 0 || interpolate >= 4) {
        interpolate = 0;
    }
    system->m_interpolate = interpolate;
    if (section->GetBool("RemoveChildren", false)) {
        for (unsigned int i = 0; i < state->m_size; i++) {
            CDaviGameState* child = state->m_children[i];
            if (child) {
                CUnkStatePtr kept(child);
                state->Detach(child);
            }
        }
    }
    reinterpret_cast<CUnkMinePart*>(system)->Unk0x004e7340(section->GetBool("Enable", true));
    system->m_name = section->ReadString("CollideResponse", system->m_name);
    system->m_left = section->GetInt("MaxEnableCount", system->m_left);
    system->m_sizeFactor = section->GetFloat("SizeFactor", g_unk0x00613cd0) * 0.01f;
    DaviString topLeft = section->ReadString("TopLeftUV", "0,0");
    parts.m_text = topLeft;
    system->m_topLeft.m_u = parts.Part(0).ToFloat();
    system->m_topLeft.m_v = parts.Part(1).ToFloat();
    DaviString bottomRight = section->ReadString("BottomRightUV", "1,1");
    parts.m_text = bottomRight;
    system->m_bottomRight.m_u = parts.Part(0).ToFloat();
    system->m_bottomRight.m_v = parts.Part(1).ToFloat();
    DaviString offset = section->ReadString("OffsetXYZ", "0,0,0");
    parts.m_text = offset;
    system->m_offset = CUnkTriple3(parts.Number(0), parts.Number(1), parts.Number(2));
    DaviString faceNormal = section->ReadString("FaceNormal", "0,0,0");
    parts.m_text = faceNormal;
    system->m_faceNormal = CUnkTriple3(parts.Number(0), parts.Number(1), parts.Number(2));
    if (!(system->m_faceNormal == g_unk0x0065ce60)) {
        Normalize(system->m_faceNormal);
        const CUnkTriple3& alongX = reinterpret_cast<const CUnkTriple3&>(g_unk0x0065c930);
        const CUnkTriple3& alongY = reinterpret_cast<const CUnkTriple3&>(g_unk0x0065cb00);
        CUnkTriple3 second;
        CUnkTriple3 third;
        if (Length(Cross(system->m_faceNormal, alongX)) < 0.01f) {
            second = Cross(Cross(system->m_faceNormal, alongY), system->m_faceNormal);
            third = Cross(system->m_faceNormal, second);
        }
        else {
            second = Cross(Cross(system->m_faceNormal, alongX), system->m_faceNormal);
            third = Cross(system->m_faceNormal, second);
        }
        system->m_faceTurn.SetColumn(0, system->m_faceNormal);
        system->m_faceTurn.SetColumn(1, second);
        system->m_faceTurn.SetColumn(2, third);
    }
    DaviString direction = section->ReadString("DirectionXYZ", "0,0,1");
    parts.m_text = direction;
    system->m_forward = CUnkTriple3(parts.Number(0), parts.Number(1), parts.Number(2));
    DaviString texture = section->ReadString("TextureName", g_unk0x0065bc08);
    system->m_path = p_application->Unk0x004844c0(texture, "Bitmaps");
    reinterpret_cast<CUnkBitmaps*>(m_textures.Get())->Unk0x0048cbf0(system->m_path);
    system->m_from = section->GetFloat("MinimumLifeTime", -1.0f);
    system->m_to = section->GetFloat("MaximumLifeTime", -1.0f);
    system->m_life.Start(Unk0x004de9a0(system->m_from, system->m_to));
    IniSection* particle = SectionOf(p_file, "Particle");
    system->m_minimumAngle = particle->GetFloat("MinimumAngle", g_unk0x00613cd4);
    system->m_maximumAngle = particle->GetFloat("MaximumAngle", g_unk0x00613cd8);
    system->m_minimumSpeed = particle->GetFloat("MinimumSpeed", g_unk0x00613cdc);
    system->m_maximumSpeed = particle->GetFloat("MaximumSpeed", g_unk0x00613ce0);
    system->m_startSize = particle->GetFloat("StartSize", g_unk0x00613ce4);
    system->m_endSize = particle->GetFloat("EndSize", g_unk0x00613ce8);
    system->m_minimumLifeTime = particle->GetFloat("MinimumLifeTime", g_unk0x00613cec);
    system->m_maximumLifeTime = particle->GetFloat("MaximumLifeTime", g_unk0x00613cf0);
    system->m_minimumRotationSpeed = Radians(particle->GetFloat("MinimumRotationSpeed", g_unk0x00613cf4));
    system->m_maximumRotationSpeed = Radians(particle->GetFloat("MaximumRotationSpeed", g_unk0x00613cf8));
    system->m_rotationMultiplier = particle->GetFloat(
        "RotationSpeedMultiplier", reinterpret_cast<CUnkPresetSetting&>(system->m_rotationMultiplier));
    system->m_minimumAspect = particle->GetFloat("MinAspectRatio", system->m_minimumAspect);
    system->m_maximumAspect = particle->GetFloat("MaxAspectRatio", system->m_maximumAspect);
    int jitter = particle->GetInt("ColorJitter", system->m_colorJitter);
    if (jitter < 0 || jitter >= 4) {
        jitter = 0;
    }
    system->m_colorJitter = jitter;
    system->m_minimumJitterTime = particle->GetFloat("MinColorJitterTime", system->m_minimumJitterTime);
    system->m_maximumJitterTime = particle->GetFloat("MaxColorJitterTime", system->m_maximumJitterTime);
    bool morph = m_morph.m_unk0x10 && section->GetBool("UseColorMorph", m_colorMorph);
    for (int i = -1; i < 10; i++) {
        IniSection* colours =
            i == -1 ? particle : p_file->FindSection(DaviString::Format("ExtraColorSet%d", i).Text());
        if (colours) {
            {
                DaviString text = colours->ReadString("StartColorRGBA", "1,1,1,1");
                reinterpret_cast<CUnkColourRow&>(system->m_startColors)
                    .AddInPlace(Unk0x004fae20(text, morph ? reinterpret_cast<CUnkColourChange*>(&m_morph) : 0));
            }
            {
                DaviString text = colours->ReadString("EndColorRGBA", "1,1,1,1");
                reinterpret_cast<CUnkColourRow&>(system->m_endColors)
                    .AddWithCall(Unk0x004fae20(text, morph ? reinterpret_cast<CUnkColourChange*>(&m_morph) : 0));
            }
        }
    }
    if (system->m_startColors.m_count == 1) {
        system->m_colorJitter = 0;
    }
    NiParticleSystemNode* node = new NiParticleSystemNode(reinterpret_cast<int>(system));
    p_level->m_scene->m_root->Attach(node, true);
    reinterpret_cast<CDaviRCPtr<NiParticleSystemNode>&>(system->m_node) = node;
    reinterpret_cast<CUnkNamedParticles*>(node)->Unk0x0058c460(
        reinterpret_cast<DaviString*>(reinterpret_cast<char*>(system) + 0x70)->Text());
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(system)->Unk0x004b7820(node, 1);
    reinterpret_cast<CDaviGameObject*>(system)->Unk0x004b9740(node, true);
    system->m_node->Unk0x004e32f0();
    reinterpret_cast<CUnkExtraDataHolder*>(system)->Unk0x004b7c90(true);
    IniSection* animation = p_file->FindSection("ParticleSystemEnableAnimation");
    if (animation) {
        reinterpret_cast<CUnkAnimationPtr&>(system->m_effect) = new CDaviGameObjectFloatAnimationProperty;
        reinterpret_cast<CUnkReadThenDone*>(reinterpret_cast<CUnkAnimationPtr&>(system->m_effect).Get())
            ->Unk0x004b8340(animation, state);
    }
    reinterpret_cast<CUnkTextSink*>(this)->Unk0x004e3650(reinterpret_cast<int>(system), name);
    return system;
}

// The constructor of a particle system: what it is without settings. CParticleSystem is the game's name (from its
// RTTI); the others are ours.

#include "particle_system.h"

// What a setting is when the file does not have it. 0x004e3690, which reads the settings, uses the same numbers.
// The angles are in degrees.
extern const float g_unk0x00613cb0; // the gravity
extern const float g_unk0x00613cb4; // the radius within which particles start
extern const float g_unk0x00613cb8; // the time over which a particle is stretched
extern const float g_unk0x00613cbc; // the rotation at the start
extern const float g_unk0x00613cc0; // the height of the ground
extern const float g_unk0x00613cc4; // the friction of the air
extern const float g_unk0x00613cc8; // how much speed a bounce leaves
extern const float g_unk0x00613ccc; // the delay
extern const float g_unk0x00613cd4; // the smallest and the largest angle
extern const float g_unk0x00613cd8;
extern const float g_unk0x00613cdc; // the speeds
extern const float g_unk0x00613ce0;
extern const float g_unk0x00613ce4; // the size at the start and at the end
extern const float g_unk0x00613ce8;
extern const float g_unk0x00613cec; // the times that a particle lives
extern const float g_unk0x00613cf0;
extern const float g_unk0x00613cf4; // the speeds of rotation
extern const float g_unk0x00613cf8;

// GLOBAL: KNIGHTRIDER 0x00613cb0
const float g_unk0x00613cb0 = 9.81f;
// GLOBAL: KNIGHTRIDER 0x00613cb4
const float g_unk0x00613cb4 = 1.0f;
// GLOBAL: KNIGHTRIDER 0x00613cb8
const float g_unk0x00613cb8 = 0.0f;
// GLOBAL: KNIGHTRIDER 0x00613cbc
const float g_unk0x00613cbc = 0.0f;
// GLOBAL: KNIGHTRIDER 0x00613cc0
const float g_unk0x00613cc0 = 0.0f;
// GLOBAL: KNIGHTRIDER 0x00613cc4
const float g_unk0x00613cc4 = 1.0f;
// GLOBAL: KNIGHTRIDER 0x00613cc8
const float g_unk0x00613cc8 = 0.8f;
// GLOBAL: KNIGHTRIDER 0x00613ccc
const float g_unk0x00613ccc = 0.0f;
// GLOBAL: KNIGHTRIDER 0x00613cd4
const float g_unk0x00613cd4 = 0.0f;
// GLOBAL: KNIGHTRIDER 0x00613cd8
const float g_unk0x00613cd8 = 10.0f;
// GLOBAL: KNIGHTRIDER 0x00613cdc
const float g_unk0x00613cdc = 25.0f;
// GLOBAL: KNIGHTRIDER 0x00613ce0
const float g_unk0x00613ce0 = 40.0f;
// GLOBAL: KNIGHTRIDER 0x00613ce4
const float g_unk0x00613ce4 = 5.0f;
// GLOBAL: KNIGHTRIDER 0x00613ce8
const float g_unk0x00613ce8 = 15.0f;
// GLOBAL: KNIGHTRIDER 0x00613cec
const float g_unk0x00613cec = 1.0f;
// GLOBAL: KNIGHTRIDER 0x00613cf0
const float g_unk0x00613cf0 = 2.0f;
// GLOBAL: KNIGHTRIDER 0x00613cf4
const float g_unk0x00613cf4 = 0.0f;
// GLOBAL: KNIGHTRIDER 0x00613cf8
const float g_unk0x00613cf8 = 0.0f;

struct CUnkPoint3;
struct CUnkTrailPoint;
extern CUnkPoint3 g_unk0x0065c930;     // scene_environment_effect.cpp: along x
extern CUnkTrailPoint g_unk0x0065cb00; // sibling_shapes.cpp: along y
extern CUnkTriple3 g_unk0x0065ce60;    // small_vectors.cpp: zero
extern CUnkMatrix33 g_unk0x0065cee0;   // small_vectors.cpp: no rotation
extern DaviString g_unk0x0065bc08;     // static_names_split.cpp: "Smoke.tga"

// All zeros (0x005b2910), so not a rotation.
// GLOBAL: KNIGHTRIDER 0x0065c8a8
CUnkMatrix33 g_unk0x0065c8a8;

static inline float Radians(float p_degrees)
{
    return p_degrees * 0.017453292f;
}

// Which members are a CUnkPreset or a CUnkPresetSetting was found by trying, see zeroed.h.
// FUNCTION: KNIGHTRIDER 0x004e5450
CParticleSystem::CParticleSystem(void* p_unk, CParticleSystemType* p_type)
    : CDaviGameObject(p_unk, p_type), m_airFriction(g_unk0x00613cc4),
      m_side(reinterpret_cast<const CUnkTriple3&>(g_unk0x0065c930)),
      m_up(reinterpret_cast<const CUnkTriple3&>(g_unk0x0065cb00)), m_blendMode(0), m_bounceElasticity(g_unk0x00613cc8),
      m_forward(CUnkTriple3(0.0f, 0.0f, 1.0f)), m_distortion(false), m_unk0xf8(g_unk0x0065ce60), m_shown(true),
      m_faceNormal(g_unk0x0065ce60), m_moving(false), m_interpolate(0), m_radius(g_unk0x00613cb4),
      m_gravity(g_unk0x00613cb0), m_groundPlaneType(0), m_groundPlaneZ(g_unk0x00613cc0), m_unk0x12c(-1.0f),
      m_unk0x130(-1.0f), m_life(g_unk0x00613b5c), m_rows(10), m_growth(1.0f), m_to(-1.0f), m_from(-1.0f),
      m_offset(g_unk0x0065ce60), m_rotation(g_unk0x0065cee0), m_faceTurn(g_unk0x0065c8a8), m_centre(g_unk0x0065ce60),
      m_unk0x1c0(g_unk0x0065ce60), m_startRotation(Radians(g_unk0x00613cbc)), m_unk0x1d8(1.0f),
      m_sizeFactor(0.0f), m_stretchTime(g_unk0x00613cb8), m_unk0x1e4(false), m_unk0x1e5(true), m_changed(true),
      m_name("Off"), m_path(g_unk0x0065bc08), m_left(-1), m_minimumAngle(g_unk0x00613cd4),
      m_maximumAngle(g_unk0x00613cd8), m_minimumLifeTime(g_unk0x00613cec), m_maximumLifeTime(g_unk0x00613cf0),
      m_minimumRotationSpeed(Radians(g_unk0x00613cf4)), m_maximumRotationSpeed(Radians(g_unk0x00613cf8)),
      m_rotationMultiplier(1.0f), m_minimumAspect(1.0f), m_maximumAspect(1.0f), m_colorJitter(0),
      m_minimumJitterTime(0.1f), m_maximumJitterTime(0.2f), m_drawnTime(g_unk0x00613b5c), m_maximumRange(-1.0f),
      m_startSize(g_unk0x00613ce4), m_endSize(g_unk0x00613ce8), m_minimumSpeed(g_unk0x00613cdc),
      m_maximumSpeed(g_unk0x00613ce0), m_ballRadius(0.0f), m_topLeft(0.0f, 0.0f), m_bottomRight(1.0f, 1.0f),
      m_delayTime(g_unk0x00613ccc), m_waited(0.0f), m_unk0x274(0), m_drawnStep(-1), m_drawnTimes(0), m_unk0x28c(0),
      m_places(0), m_unk0x3d8(0)
{
}

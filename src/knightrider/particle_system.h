#ifndef PARTICLE_SYSTEM_H
#define PARTICLE_SYSTEM_H

// The particle systems and their type, as their constructors (0x004e5450, 0x004e3350) and the drawing (0x004e75f0,
// 0x004e6250) show them. CParticleSystem, CParticleSystemType, CDaviGameObject and CDaviNiTextureCache are the game's
// names (from its RTTI); all others are ours.
//
// CONFIRMED: a member with a word in quotes after its offset is a setting: 0x004e3690 reads the word from the sections
// "ParticleSystem" and "Particle" into that offset.
//
// Older files describe the same classes under other names: in key_close_and_pool.cpp CUnkParticleSource is the system
// and CUnkParticlePool the type; in deleting_destructors.cpp CUnkParticleSystemType is the system, not the type.

#include "countdown.h"
#include "davi_string.h"
#include "object_types.h"
#include "zeroed.h"

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkTriple3 operator-(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    CUnkTriple3 operator+(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }
    CUnkTriple3 operator*(float p_factor) const
    {
        return CUnkTriple3(m_x * p_factor, m_y * p_factor, m_z * p_factor);
    }
    CUnkTriple3 Unk0x0047a1a0(const CUnkTriple3& p_other) const; // small_vectors.cpp: the sum, as a call
    bool operator==(const CUnkTriple3& p_other) const
    {
        return m_x == p_other.m_x && m_y == p_other.m_y && m_z == p_other.m_z;
    }
    float Square() const { return m_x * m_x + m_y * m_y + m_z * m_z; }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

// The same three numbers, with the constructor that the original calls (tiny_methods.cpp).
struct CUnkThree {
    CUnkThree(float p_a, float p_b, float p_c); // 0x0041fcd0

    float m_a; // 0x00
    float m_b; // 0x04
    float m_c; // 0x08
};

struct CUnkMatrix33 {
    void SetColumn(int p_column, const CUnkTriple3& p_values)
    {
        m_values[p_column] = p_values.m_x;
        m_values[p_column + 3] = p_values.m_y;
        m_values[p_column + 6] = p_values.m_z;
    }

    float m_values[9];
};

struct CUnkVector4 {
    float m_x;
    float m_y;
    float m_z;
    float m_w;
};

// A setting that has a value from the start, as CUnkPreset, but read in place, as 0x004e75f0 does. This form was found
// by trying.
class CUnkPresetSetting {
public:
    CUnkPresetSetting(float p_value) : m_value(p_value) {}

    void operator=(float p_value) { m_value = p_value; }
    operator const float&() const { return m_value; }

private:
    float m_value; // 0x00
};

struct CUnkPicturePlace {
    CUnkPicturePlace() {}
    CUnkPicturePlace(float p_u, float p_v) : m_u(p_u), m_v(p_v) {}

    float m_u;
    float m_v;
};

// A row that the constructor only empties.
template <class T>
struct CUnkParticleRow {
    CUnkParticleRow() : m_items(0), m_count(0), m_capacity(0) {}

    T& operator[](int p_index) const { return m_items[p_index]; }
    int Count() const { return m_count; }

    T* m_items;     // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

// The textures, LIKELY kept by their names (0x0048cbf0 finds one for a path).
class CDaviNiTextureCache : public CDaviRC {
public:
    CDaviNiTextureCache() : m_unk0x08(0), m_unk0x0c(0), m_unk0x10(0) {}
    virtual ~CDaviNiTextureCache();

    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
};

// How colours are changed: 0x004abf90 reads it from the section "MorphColor", with the words in quotes. 0x004e3690
// hands it to 0x004fae20 for every start and end colour that it reads (0x004e44e7, 0x004e45df), or 0 when it is not
// used. Its constructor is in small_constructors.cpp.
struct CUnkStateCopy {
    CUnkStateCopy(); // 0x004abe90

    CUnkVector4 m_value; // 0x00: "MorphColorRGB"
    bool m_unk0x10;      // 0x10: "Use"
    bool m_unk0x11;      // 0x11: "MorphOverLightingAllowed"
    float m_unk0x14;     // 0x14: "CurrentValue"
};

class CNiDirectedTriangles;
class CUnkParticle;
class CUnkPlainCounted;
class CUnkPictureProperty;
class NiAlphaProperty;
class CUnkNiTexture;

// Four pointers, cleared one after the other.
struct CUnkBlendSlots {
    CUnkBlendSlots()
    {
        for (int i = 0; i < 4; i++) {
            m_slots[i] = 0;
        }
    }

    NiAlphaProperty* m_slots[4]; // 0x00
};

// The table of 37 chains with the properties of the textures, as in object_factories3.cpp.
class CUnkOwnedTable {
public:
    virtual void Unk0x00();

    CUnkOwnedTable();

    ~CUnkOwnedTable(); // deleting_destructors.cpp

    int m_count;    // 0x04
    int m_size;     // 0x08
    void* m_chains; // 0x0c
};

// Its destructor is in particle_type_end.cpp.
class CParticleSystemType : public CDaviGameObjectType {
public:
    CParticleSystemType(CDaviNiTextureCache* p_textures);
    virtual ~CParticleSystemType();

    CUnkPictureProperty* Unk0x004e4af0(CUnkNiTexture* p_texture); // particle_texture_table.cpp
    NiAlphaProperty* Unk0x004e4970(int p_blend);                  // particle_blend_properties.cpp
    CNiDirectedTriangles* Unk0x004e5070(int p_vertices);          // particle_geometry_pool.cpp

    CUnkStateCopy m_morph;                          // 0x34
    bool m_colorMorph;                              // 0x4c: "UseColorMorphByDefault" (0x004e7af0)
    CDaviRCPtr<CDaviNiTextureCache> m_textures;     // 0x50
    CUnkZeroed<CUnkPlainCounted*> m_depthProperty;  // 0x54: the NiZBufferProperty, made by 0x004e4830
    CUnkZeroed<CUnkPlainCounted*> m_colorProperty;  // 0x58: the NiVertexColorProperty, made by 0x004e48d0
    CUnkBlendSlots m_blends;                        // 0x5c
    CUnkOwnedTable m_properties;                    // 0x6c
    CUnkParticleRow<CUnkParticle*> m_freeParticles; // 0x7c
    CUnkParticleRow<CNiDirectedTriangles*> m_free;  // 0x88
    // Geometries that were handed back (0x004e59f0 calls 0x004e5390), until 0x004e5250 moves them to the free ones.
    CUnkParticleRow<CNiDirectedTriangles*> m_returned; // 0x94
    // In the game these are counted pointers (particle_geometry_pool.cpp); the constructor only empties the row.
    CUnkParticleRow<CNiDirectedTriangles*> m_all;   // 0xa0
    int m_usedParticles;                            // 0xac
    int m_used;                                     // 0xb0
    int m_vertices;                                 // 0xb4
};

// The constructor of the three factors below, in leaf_getters_100c.cpp.
class CLeaf0x004e7b20 {
public:
    CLeaf0x004e7b20* Unk0x004e7b20(); // sets the three to 1

    float m_unk0x00;
    float m_unk0x04;
    float m_unk0x08;
};

// What the settings of a particle system are multiplied by.
struct CUnkThreeOnes {
    CUnkThreeOnes() { reinterpret_cast<CLeaf0x004e7b20*>(this)->Unk0x004e7b20(); }

    float m_number;        // 0x00: "MaximumNumber" (0x004e65ef)
    float m_rotationSpeed; // 0x04: the speed of rotation of a particle (0x004e69f6)
    float m_velocity;      // 0x08: the velocity that a particle starts with (0x004e5d60)
};

// One particle; its constructor is in key_close_and_pool.cpp.
class CUnkParticle {
public:
    CUnkTriple3 m_place; // 0x00
    char m_unk0x0c[0x30 - 0x0c];
    CUnkVector4 m_color; // 0x30
    char m_unk0x40[0x50 - 0x40];
    float m_size; // 0x50
    char m_unk0x54[0x58 - 0x54];
    float m_aspect; // 0x58: what the width is of the height (0x004e2ba0)
    char m_unk0x5c[0x64 - 0x5c];
    float m_angle; // 0x64
};

// The step of the level that is being drawn.
struct CUnkLevelTime {
    float m_time; // 0x00
};

struct CUnkLevelStep {
    float Time() const { return m_time->m_time; }

    char m_unk0x00[0x4c];
    int m_step; // 0x4c: changes with each step
    char m_unk0x50[0x54 - 0x50];
    CUnkLevelTime* m_time; // 0x54
};

class CDaviGameObject {
public:
    CDaviGameObject(void* p_name, void* p_type); // game_object_constructor.cpp
    virtual ~CDaviGameObject();

    char m_unk0x04[0x34 - 0x04];
    CUnkLevelStep* m_level; // 0x34
    char m_unk0x38[0x6c - 0x38];
    CParticleSystemType* m_type; // 0x6c
    char m_unk0x70[0xc4 - 0x70];
};

class NiParticleSystemNode;
class CUnkParticleCamera;
struct CUnkParticleStep;

// Its destructor is in particle_system_end.cpp.
class CParticleSystem : public CDaviGameObject {
public:
    CParticleSystem(void* p_unk, CParticleSystemType* p_type);
    virtual ~CParticleSystem();

    // Virtual in the game: vtable+0x18 of 0x00613f38. Not declared so here: the other virtual functions are missing.
    bool Unk0x004e75f0(NiParticleSystemNode* p_node, CUnkParticleCamera* p_camera);
    void Unk0x004e6250();
    // Virtual in the game too: vtable+0x04 of 0x00613f38.
    void Unk0x004e6e60(const CUnkParticleStep* p_step); // particle_system_step.cpp
    void Unk0x004e64b0(const CUnkParticleStep* p_step); // particle_system_step.cpp: steps the particles

    float m_airFriction;                                 // 0xc4: "AirFriction"
    CUnkTriple3 m_side;                                  // 0xc8
    CUnkTriple3 m_up;                                    // 0xd4
    int m_blendMode;                                     // 0xe0: "BlendMode"
    float m_bounceElasticity;                            // 0xe4: "BounceElasticity"
    CUnkTriple3 m_forward;                               // 0xe8: "DirectionXYZ"
    bool m_distortion;                                   // 0xf4: "Distortion"
    CUnkTriple3 m_unk0xf8;                               // 0xf8
    bool m_shown;                                        // 0x104
    CUnkTriple3 m_faceNormal;                            // 0x108: "FaceNormal"; zero for particles that face the camera
    bool m_moving;                                       // 0x114: "Moving"
    int m_interpolate;                                   // 0x118: "InterpolatePosition"
    float m_radius;                                      // 0x11c: "GenerationRadius"
    float m_gravity;                                     // 0x120: "Gravity"
    int m_groundPlaneType;                               // 0x124: "GroundPlaneType"
    float m_groundPlaneZ;                                // 0x128: "GroundPlaneZ"
    float m_unk0x12c;                                    // 0x12c
    float m_unk0x130;                                    // 0x130
    CUnkCountdown m_life;                                // 0x134
    int m_rows;                                          // 0x144: "MaximumNumber"
    float m_growth;                                      // 0x148: "GrowthAccelerator"
    float m_to;                                          // 0x14c: "MaximumLifeTime" of the system
    float m_from;                                        // 0x150: "MinimumLifeTime" of the system
    CUnkTriple3 m_offset;                                // 0x154: "OffsetXYZ"
    CUnkMatrix33 m_rotation;                             // 0x160
    CUnkMatrix33 m_faceTurn;                             // 0x184: made from the normal
    CUnkTriple3 m_centre;                                // 0x1a8: of the ball around the particles (0x004e32f0)
    CUnkTriple3 m_unk0x1b4;                              // 0x1b4
    CUnkTriple3 m_unk0x1c0;                              // 0x1c0
    CUnkZeroed<CUnkPlainCounted*> m_first;               // 0x1cc: the node that 0x004e3690 is given (0x004e373c)
    CUnkZeroed<CUnkPlainCounted*> m_second;              // 0x1d0: the parent of that node (0x004e376d)
    float m_startRotation;                               // 0x1d4: "StartRotation", in radians
    CUnkPreset<float> m_unk0x1d8;                        // 0x1d8
    float m_sizeFactor;                                  // 0x1dc: "SizeFactor"
    float m_stretchTime;                                 // 0x1e0: "StretchTime"
    CUnkPreset<bool> m_unk0x1e4;                         // 0x1e4
    bool m_unk0x1e5;                                     // 0x1e5
    bool m_changed;                                      // 0x1e6: the first geometry has to take over the particles
    DaviString m_name;                                   // 0x1e8: "CollideResponse"
    DaviString m_path;                                   // 0x1ec: "TextureName"
    int m_left;                                          // 0x1f0: "MaxEnableCount"
    float m_minimumAngle;                                // 0x1f4: "MinimumAngle"
    float m_maximumAngle;                                // 0x1f8: "MaximumAngle"
    CUnkParticleRow<CUnkVector4> m_startColors;          // 0x1fc: "StartColorRGBA"
    CUnkParticleRow<CUnkVector4> m_endColors;            // 0x208: "EndColorRGBA"
    float m_minimumLifeTime;                             // 0x214: "MinimumLifeTime" of a particle
    float m_maximumLifeTime;                             // 0x218: "MaximumLifeTime" of a particle
    float m_minimumRotationSpeed;                        // 0x21c: "MinimumRotationSpeed", in radians
    float m_maximumRotationSpeed;                        // 0x220: "MaximumRotationSpeed", in radians
    CUnkPreset<float> m_rotationMultiplier;              // 0x224: "RotationSpeedMultiplier"
    float m_minimumAspect;                               // 0x228: "MinAspectRatio"
    float m_maximumAspect;                               // 0x22c: "MaxAspectRatio"
    int m_colorJitter;                                   // 0x230: "ColorJitter"
    float m_minimumJitterTime;                           // 0x234: "MinColorJitterTime"
    float m_maximumJitterTime;                           // 0x238: "MaxColorJitterTime"
    float m_drawnTime;                                   // 0x23c: of the level, when it was last drawn
    CUnkPresetSetting m_maximumRange;                    // 0x240: "MaxVisibleRangeMeters" times ten; above 0 for a limit
    float m_startSize;                                   // 0x244: "StartSize"
    float m_endSize;                                     // 0x248: "EndSize"
    float m_minimumSpeed;                                // 0x24c: "MinimumSpeed"
    float m_maximumSpeed;                                // 0x250: "MaximumSpeed"
    float m_ballRadius;                                  // 0x254: of the ball around the particles (0x004e32f0)
    CUnkPicturePlace m_topLeft;                          // 0x258: "TopLeftUV"
    CUnkPicturePlace m_bottomRight;                      // 0x260: "BottomRightUV"
    float m_delayTime;                                   // 0x268: "DelayTime"
    float m_waited;                                      // 0x26c: of the delay (0x004e711a, 0x004e7141)
    int m_unk0x270;                                      // 0x270
    int m_unk0x274;                                      // 0x274
    int m_drawnStep;                                     // 0x278: of the level, when it was last drawn
    CUnkParticleRow<CNiDirectedTriangles*> m_geometries; // 0x27c: see m_drawnTimes
    int m_drawnTimes;                                    // 0x288: LIKELY in this step; never counted (0x004e75f0)
    int m_unk0x28c;                                      // 0x28c
    int m_places;                                        // 0x290: the vertices of a geometry, six to a particle
    CUnkZeroed<NiParticleSystemNode*> m_node;            // 0x294
    CUnkParticleRow<CUnkParticle*> m_particles;          // 0x298
    CUnkZeroed<CUnkPlainCounted*> m_target;              // 0x2a4
    CUnkZeroed<CUnkPlainCounted*> m_emitter;             // 0x2a8
    char m_unk0x2ac[0x3d8 - 0x2ac];
    int m_unk0x3d8;                         // 0x3d8
    CUnkZeroed<CUnkPlainCounted*> m_effect; // 0x3dc: for "ParticleSystemEnableAnimation" (0x004e4716 to 0x004e4779)
    CUnkThreeOnes m_factors;                // 0x3e0
};

#endif

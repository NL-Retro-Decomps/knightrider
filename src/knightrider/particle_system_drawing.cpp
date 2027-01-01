// Drawing a particle system: two triangles for each particle, in the geometry of its type. CParticleSystem,
// CNiDirectedTriangles and NiParticleSystemNode are the game's names (from its RTTI); the others are ours.

#include <math.h>
#include <string.h>

#include "particle_geometry.h"
#include "particle_system.h"

class CUnkPropertyA;
class CUnkPropertyB;

// What the two make is CONFIRMED by the RTTI of the vtables that they set: 0x0060e468 and 0x0060e4d8.
class CUnkPropertyOwnerA {
public:
    CUnkPropertyA* Unk0x004e4830(); // lazy_properties.cpp: the NiZBufferProperty
};

class CUnkPropertyOwnerB {
public:
    CUnkPropertyB* Unk0x004e48d0(); // lazy_properties.cpp: the NiVertexColorProperty
};

class CUnkBitmaps {
public:
    void* Unk0x0048cbf0(const DaviString& p_path); // lighting_settings.cpp
};

class CUnkNiTexture {
public:
    virtual ~CUnkNiTexture();

    int m_refs; // 0x04
};

// A pointer to a texture, which is released by a call.
class CUnkTextureRef {
public:
    CUnkTextureRef(CUnkNiTexture* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->m_refs++;
        }
    }
    ~CUnkTextureRef()
    {
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
    }

    CUnkNiTexture* m_object; // 0x00
};

class CDaviIniFile;

// The linker kept this copy of Add for all rows of pointers.
template <>
class DaviArray<CDaviIniFile*> {
public:
    void Add(CDaviIniFile* const& p_item); // row_appends.cpp
};

// The way from one place to another, in the form of shadow_skin_triangle_picking.cpp (0x004b2b90). Found by trying, as
// is Square() for the length in 0x004e75f0: only together do they load the third number as late as the original.
__forceinline CUnkTriple3 Apart(const CUnkTriple3& p_to, const CUnkTriple3& p_from)
{
    return reinterpret_cast<const CUnkTriple3&>(
        CUnkThree(p_to.m_x - p_from.m_x, p_to.m_y - p_from.m_y, p_to.m_z - p_from.m_z));
}

// The node that a particle system is drawn with. Its table is 0x00613e34.
class NiParticleSystemNode {
public:
    virtual ~NiParticleSystemNode();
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
    virtual void Attach(CNiDirectedTriangles* p_child, bool p_unk); // vtable+0x9c
    virtual void Va0(); virtual void Va4(); virtual void Va8(); virtual void Vac();
    virtual void Unk0x004e3320(float p_time); // vtable+0xb0: deleting_destructors.cpp, takes over the ball

    char m_unk0x04[0x1c - 0x04];
    CUnkTriple3 m_centre; // 0x1c
    float m_radius;       // 0x28
};

// The camera. Its three directions are columns of the rotation that turns particles to it; which is which is LIKELY
// (the engine's order: ahead, up, to the right).
class CUnkParticleCamera {
public:
    char m_unk0x00[0x84];
    CUnkTriple3 m_place; // 0x84
    char m_unk0x90[0x130 - 0x90];
    CUnkTriple3 m_ahead; // 0x130
    CUnkTriple3 m_up;    // 0x13c
    CUnkTriple3 m_right; // 0x148
};

// What the original adds to the radius of the ball around the particles, which takes their middles only.
// float_constants.cpp: 10.0
extern const float g_unk0x0060f548;
extern CUnkTriple3 g_unk0x0065ce60; // small_vectors.cpp: zero

// Gives the first geometry the colours of the particles and the picture places, and measures the ball around them.
// Every particle has six corners; the last three get the colours of the first three.
// FUNCTION: KNIGHTRIDER 0x004e6250
void CParticleSystem::Unk0x004e6250()
{
    if (m_changed) {
        m_changed = false;
        CNiDirectedTriangles* geometry = m_geometries[0];
        float farthest = 0.0f;
        CUnkVector4* colors = geometry->m_data->m_colors;
        CUnkPicturePlace* pictures = geometry->m_data->m_pictures;
        CUnkTriple3 centre = m_centre;
        int count = m_particles.Count();
        for (int i = 0; i < count; i++) {
            const CUnkParticle* particle = m_particles[i];
            float square = (particle->m_place - centre).Square();
            if (square > farthest) {
                farthest = square;
            }
            int first = i * 6;
            colors[first] = particle->m_color;
            colors[first + 1] = particle->m_color;
            colors[first + 2] = particle->m_color;
            memcpy(&colors[first + 3], &colors[first], 3 * sizeof(CUnkVector4));
            if (i == 0) {
                pictures[first].m_u = m_topLeft.m_u;
                pictures[first].m_v = m_topLeft.m_v;
                pictures[first + 1].m_u = m_topLeft.m_u;
                pictures[first + 1].m_v = m_bottomRight.m_v;
                pictures[first + 2].m_u = m_bottomRight.m_u;
                pictures[first + 2].m_v = m_topLeft.m_v;
                pictures[first + 3].m_u = m_bottomRight.m_u;
                pictures[first + 3].m_v = m_topLeft.m_v;
                pictures[first + 4].m_u = m_topLeft.m_u;
                pictures[first + 4].m_v = m_bottomRight.m_v;
                pictures[first + 5].m_u = m_bottomRight.m_u;
                pictures[first + 5].m_v = m_bottomRight.m_v;
            }
            else {
                memcpy(&pictures[first], &pictures[(i - 1) * 6], 6 * sizeof(CUnkPicturePlace));
            }
        }
        m_ballRadius = static_cast<float>(sqrt(farthest)) + g_unk0x0060f548;
        geometry->Triangles()->SetActiveTriangles(m_particles.Count() * 6 / 3);
        geometry->m_data->SetActiveVertices(m_particles.Count() * 6);
        geometry->m_data->m_unk0x2e = 0xffff;
    }
}

typedef void (CUnkCarriedSet::*CUnkAddProperty)(CDaviRCPtr<NiNode>);

// As in bolt_effect.h: the cast only changes the type of the argument, whose constructor (0x00490050) is then a call.
inline void AddProperty(CNiDirectedTriangles* p_geometry, void* p_property)
{
    (p_geometry->m_properties.*reinterpret_cast<CUnkAddProperty>(&CUnkCarriedSet::Unk0x0043b270))(
        static_cast<NiNode*>(p_property));
}

// Draws the particles for one camera; false when there is nothing to see. A quirk of the original: a system with
// exactly one particle is not drawn either.
// LIKELY it was meant so: a system can be drawn more than once in one step of the level, each time with a geometry of
// its own, of which only the last one stays visible; the first takes the particles over, the others copy from that
// one. But LIKELY the original forgets to count: m_drawnTimes is only set to 0 (0x004e57fb, 0x004e76d6), and no other
// function was found that writes it. So every drawing uses the first geometry, and the part that copies (0x004e7823)
// never runs.
// FUNCTION: KNIGHTRIDER 0x004e75f0
bool CParticleSystem::Unk0x004e75f0(NiParticleSystemNode* p_node, CUnkParticleCamera* p_camera)
{
    if (!m_shown || m_particles.Count() <= 1) {
        return false;
    }
    if (m_maximumRange > 0.0f) {
        CUnkTriple3 apart = Apart(p_camera->m_place, p_node->m_centre);
        if (static_cast<float>(sqrt(apart.Square())) - p_node->m_radius > m_maximumRange) {
            return false;
        }
    }
    m_drawnTime = m_level->Time();
    if (m_drawnStep != m_level->m_step) {
        m_drawnStep = m_level->m_step;
        m_drawnTimes = 0;
    }
    if (m_drawnTimes >= m_geometries.Count()) {
        CParticleSystemType* type = m_type;
        CNiDirectedTriangles* made = type->Unk0x004e5070(m_places);
        CUnkTextureRef texture(static_cast<CUnkNiTexture*>(
            reinterpret_cast<CUnkBitmaps*>(type->m_textures.Get())->Unk0x0048cbf0(m_path)));
        reinterpret_cast<CUnkPooledChain*>(&made->m_properties)->Unk0x004a6a90();
        AddProperty(made, type->Unk0x004e4af0(texture.m_object));
        AddProperty(made, reinterpret_cast<CUnkPropertyOwnerB*>(type)->Unk0x004e48d0());
        AddProperty(made, reinterpret_cast<CUnkPropertyOwnerA*>(type)->Unk0x004e4830());
        AddProperty(made, type->Unk0x004e4970(m_blendMode));
        m_node->Attach(made, true);
        m_node->Unk0x004e3320(-1.0f);
        reinterpret_cast<CUnkSceneNodeTimer*>(made)->Unk0x0056b1f0();
        reinterpret_cast<CUnkSceneNodeTimer*>(made)->Unk0x0056b5b0();
        reinterpret_cast<DaviArray<CDaviIniFile*>*>(&m_geometries)
            ->Add(reinterpret_cast<CDaviIniFile* const&>(made));
    }
    if (m_drawnTimes == 0) {
        Unk0x004e6250();
    }
    else {
        CNiDirectedTriangles* first = m_geometries[0];
        CNiDirectedTriangles* copy = m_geometries[m_drawnTimes];
        int vertices = first->m_data->ActiveVertices();
        memcpy(copy->m_data->m_colors, first->m_data->m_colors, vertices * sizeof(CUnkVector4));
        memcpy(copy->m_data->m_placesOfCorners, first->m_data->m_placesOfCorners, vertices * sizeof(CUnkTriple3));
        memcpy(copy->m_data->m_pictures, first->m_data->m_pictures, vertices * sizeof(CUnkPicturePlace));
        copy->m_data->m_unk0x0a = first->m_data->m_unk0x0a;
        unsigned short triangles = first->Triangles()->ActiveTriangles();
        copy->Triangles()->SetActiveTriangles(triangles);
        copy->m_data->SetActiveVertices(vertices);
    }
    int count = m_geometries.Count();
    for (int i = 0; i < count; i++) {
        m_geometries[i]->m_flags |= 1;
    }
    CNiDirectedTriangles* geometry = m_geometries[m_drawnTimes];
    geometry->m_flags &= ~1;
    if (!(m_faceNormal == g_unk0x0065ce60)) {
        geometry->Unk0x004e2ba0(m_faceTurn);
    }
    else {
        CUnkMatrix33 turn;
        turn.SetColumn(0, p_camera->m_ahead);
        turn.SetColumn(1, p_camera->m_right);
        turn.SetColumn(2, p_camera->m_up);
        geometry->Unk0x004e2ba0(turn);
    }
    CUnkTriple3 centre = m_centre;
    const CUnkTriple3* places = geometry->m_data->m_placesOfCorners;
    int vertices = geometry->m_data->ActiveVertices();
    float farthest = 0.0f;
    for (int j = 0; j < vertices; j++) {
        float square = (places[j] - centre).Square();
        if (square > farthest) {
            farthest = square;
        }
    }
    m_ballRadius = static_cast<float>(sqrt(farthest)) + g_unk0x0060f548;
    geometry->V94();
    geometry->m_data->m_unk0x2e = 0xffff;
    return true;
}

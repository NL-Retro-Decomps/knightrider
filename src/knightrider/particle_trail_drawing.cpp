// Draws the trails behind particles as one shape. CEffectParticleTrail, CEffectParticleGenerateTrailParams,
// CEffectParticleGenerateTrailParamsShape and NiTriShapeData are the game's names (from its RTTI), the others are ours.

struct CUnkTrailVector {
    float m_x;
    float m_y;
    float m_z;
};

struct CUnkTrailColour {
    float m_r;
    float m_g;
    float m_b;
    float m_a;
};

struct CUnkTrailPicture {
    float m_u;
    float m_v;
};

struct CUnkTrailBall {
    CUnkTrailVector m_middle; // 0x00
    float m_radius;           // 0x0c
};

class NiTriShapeData {
public:
    virtual ~NiTriShapeData();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }
    void Unk0x005adaf0(unsigned short p_corners, unsigned short* p_indices);

    int m_refs; // 0x04
    char m_unk0x08[0x0c - 0x08];
    CUnkTrailBall m_ball;         // 0x0c
    CUnkTrailVector* m_places;    // 0x1c
    void* m_normals;              // 0x20
    CUnkTrailColour* m_colours;   // 0x24
    CUnkTrailPicture* m_pictures; // 0x28
    unsigned short m_unk0x2c;
    unsigned short m_unk0x2e;
    char m_unk0x30[0x3c - 0x30];
    unsigned short* m_corners; // 0x3c
};

// This empty body is not the engine's: it only gives the call a name.
#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x005adaf0
// NiTriShapeData::Unk0x005adaf0

void NiTriShapeData::Unk0x005adaf0(unsigned short p_corners, unsigned short* p_indices)
{
}
#pragma auto_inline(on)

NiTriShapeData* Unk0x004f3f60(int p_points, int p_triangles, int p_unused); // particle_quad_geometry.cpp

struct CUnkTrailDataPtr {
    void operator=(NiTriShapeData* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_object;
    }
    NiTriShapeData* operator->() const { return m_object; }
    NiTriShapeData* Get() const { return m_object; }

    NiTriShapeData* m_object;
};

// Where the points of the trails go.
// VTABLE: KNIGHTRIDER 0x006146c4
class CEffectParticleGenerateTrailParams {
public:
    CEffectParticleGenerateTrailParams(CUnkTrailVector* p_places, CUnkTrailPicture* p_pictures, CUnkTrailColour* p_colours)
        : m_places(p_places), m_pictures(p_pictures), m_colours(p_colours)
    {
    }
    virtual void Start(int p_points) = 0; // vtable+0x00
    virtual void Strip(bool p_skip) = 0;  // vtable+0x04

    CUnkTrailVector* m_places;    // 0x04
    CUnkTrailPicture* m_pictures; // 0x08
    CUnkTrailColour* m_colours;   // 0x0c
};

// VTABLE: KNIGHTRIDER 0x006146b8
class CEffectParticleGenerateTrailParamsShape : public CEffectParticleGenerateTrailParams {
public:
    CEffectParticleGenerateTrailParamsShape(NiTriShapeData* p_data)
        : CEffectParticleGenerateTrailParams(p_data->m_places, p_data->m_pictures, p_data->m_colours),
          m_corners(p_data->m_corners), m_point(0), m_count(0)
    {
    }
    virtual void Start(int p_points); // 0x004cd610, which does nothing
    virtual void Strip(bool p_skip); // 0x004f8ae0, in small_fills.cpp

    unsigned short* m_corners; // 0x10
    unsigned short m_point;    // 0x14
    unsigned short m_count;    // 0x16
    int m_unk0x18;
};

class CUnkMeshes {
public:
    void Unk0x004f82d0(int* p_points, int* p_triangles, int* p_meshes); // small_arrays.cpp: counts them
};

class CUnkTrailShape {
public:
    virtual void v00(), v04(), v08(), v0c(), v10(), v14(), v18(), v1c(), v20(), v24(), v28(), v2c(), v30(), v34();
    virtual void v38(), v3c(), v40(), v44(), v48(), v4c(), v50(), v54(), v58(), v5c(), v60(), v64(), v68(), v6c();
    virtual void v70(), v74(), v78(), v7c(), v80(), v84(), v88(), v8c(), v90(), v94(), v98(), v9c(), va0(), va4(), va8();
    virtual void SetData(NiTriShapeData* p_data); // vtable+0xac
};

struct CUnkTrailSettings {
    char m_unk0x00[0x72];
    bool m_shown; // 0x72
};

struct CUnkTrailTotals {
    char m_unk0x00[0x08];
    int m_unk0x08;
    int m_unk0x0c;
};

struct CUnkTrailLevel {
    char m_unk0x00[0x38];
    CUnkTrailTotals* m_totals; // 0x38
};

// The game calls it CEffectParticleTrail.
class CUnkKeyedParticles {
public:
    void Unk0x004f8330(CEffectParticleGenerateTrailParams* p_params, int p_value);
    bool Unk0x004f8940(int p_value);

    char m_unk0x00[0x6c];
    CUnkTrailLevel* m_level; // 0x6c
    char m_unk0x70[0xe0 - 0x70];
    CUnkTrailSettings* m_settings; // 0xe0
    char m_unk0xe4[0xf0 - 0xe4];
    CUnkTrailShape* m_shape; // 0xf0
    CUnkTrailDataPtr m_data; // 0xf4
    int m_maxPoints;         // 0xf8
    int m_maxTriangles;      // 0xfc
};

#pragma auto_inline(off)
// Fills the points, the colours and the pictures.
// STUB: KNIGHTRIDER 0x004f8330
void CUnkKeyedParticles::Unk0x004f8330(CEffectParticleGenerateTrailParams* p_params, int p_value)
{
}
#pragma auto_inline(on)

// The shape only gets new data when the trails need more points than it has room for. The same number goes to both totals.
// FUNCTION: KNIGHTRIDER 0x004f8940
bool CUnkKeyedParticles::Unk0x004f8940(int p_value)
{
    if (!m_settings->m_shown) {
        return false;
    }
    int triangles;
    int points;
    int meshes;
    reinterpret_cast<CUnkMeshes*>(this)->Unk0x004f82d0(&points, &triangles, &meshes);
    if (!triangles || !points) {
        return false;
    }
    if (triangles > m_maxTriangles || points > m_maxPoints) {
        CUnkTrailBall ball = m_data->m_ball;
        m_data = Unk0x004f3f60(points, triangles, 0);
        m_shape->SetData(m_data.Get());
        m_maxTriangles = triangles;
        m_maxPoints = points;
        m_data->m_ball = ball;
    }
    CEffectParticleGenerateTrailParamsShape params(m_data.Get());
    Unk0x004f8330(&params, p_value);
    m_data->Unk0x005adaf0(params.m_count, m_data->m_corners);
    m_data->m_unk0x2e = 0xffff;
    m_level->m_totals->m_unk0x0c += triangles;
    m_level->m_totals->m_unk0x08 += triangles;
    return true;
}

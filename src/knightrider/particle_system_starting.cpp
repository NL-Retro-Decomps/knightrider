// Setting up a particle system: its settings, and the shapes that its particles and their trails are drawn with.
// CEffectParticleSystemSettings, NiTriShapeData and NiTriStripsData are the game's names (from its RTTI); members,
// functions and the other names are ours.

#define DAVI_RC_CALLS_DELETE_THIS

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CDaviIniFile;
class CDaviGameState;

DaviString Unk0x0048dda0(void* p_node); // small_forwards.cpp: the name of the node

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: lets go
};

// The engine's classes, as far as they are counted.
class NiTriStripsData {
public:
    virtual ~NiTriStripsData();

    void AddRef() { m_refs++; }
    void Release() { reinterpret_cast<CUnkOwnCounted*>(this)->Unk0x00403d90(); }

    int m_refs; // 0x04
};

class NiTriShapeData {
public:
    virtual ~NiTriShapeData();

    void AddRef() { m_refs++; }
    __forceinline void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// particle_quad_geometry.cpp
NiTriShapeData* Unk0x004f3f60(int p_points, int p_triangles, int p_unused);
NiTriStripsData* Unk0x004f4190(int p_strips);

class CUnkBuiltThing {
public:
    virtual ~CUnkBuiltThing();

    void AddRef() { m_refs++; }
    __forceinline void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkWideThing {
public:
    virtual ~CUnkWideThing();

    void AddRef() { m_refs++; }
    __forceinline void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// Both in leaf_methods_three.cpp: each makes a shape for the data and gives it its properties.
class CUnkBuiltOwner {
public:
    CUnkBuiltThing* Unk0x004f7770(int p_value, int p_a, int p_b, int p_c);
};

class CUnkWideOwner {
public:
    CUnkWideThing* Unk0x004f77c0(int p_value, int p_a, int p_b, int p_c);
};

class CUnkParticleReader {
public:
    void Unk0x004f72b0(void* p_unk, CDaviIniFile* p_file, int p_last); // medium_passers.cpp
};

class CEffectParticleSystemSettings : public CDaviRC {
public:
    CEffectParticleSystemSettings(CDaviRC* p_owner); // menu_and_particle_settings.cpp

    CEffectParticleSystemSettings* Unk0x004f7310(void* p_unk, CDaviIniFile* p_file, int p_last); // a copy

    char m_unk0x08[0x30 - 0x08];
    CDaviRC* m_trail; // 0x30
    char m_unk0x34[0xb0 - 0x34];
};

class CDaviGameObject {
public:
    void Unk0x004b9740(void* p_unk, bool p_value); // trigger_factory_methods.cpp
};

class CDaviGameObjectSPOSimWait {
public:
    void Unk0x004b7820(CDaviGameState* p_node, int p_unk); // object_node_setting.cpp
};

struct CUnkEffectKind {
    char m_unk0x00[0x34];
    CDaviRC* m_owner; // 0x34
};

inline int AddressOfName(const DaviString& p_name)
{
    return reinterpret_cast<int>(&p_name);
}

class CUnkEffectObject {
public:
    void Unk0x004f43f0(void* p_state, CDaviIniFile* p_file, int p_a, int p_from);

    void Show(void* p_node) { reinterpret_cast<CDaviGameObject*>(this)->Unk0x004b9740(p_node, true); }

    char m_unk0x00[0x3c];
    int m_unk0x3c; // 0x3c
    char m_unk0x40[0x6c - 0x40];
    CUnkEffectKind* m_kind; // 0x6c
    char m_unk0x70[0xe0 - 0x70];
    CDaviRCPtr<CEffectParticleSystemSettings> m_settings; // 0xe0
    CDaviRCPtr<CUnkWideThing> m_shape;                    // 0xe4
    CDaviRCPtr<NiTriStripsData> m_data;                   // 0xe8
    int m_room;                                           // 0xec: for how many particles there is data
    CDaviRCPtr<CUnkBuiltThing> m_trailShape;              // 0xf0
    CDaviRCPtr<NiTriShapeData> m_trailData;               // 0xf4
    int m_trailPoints;                                    // 0xf8
    int m_trailTriangles;                                 // 0xfc
};

// Reads the settings, or copies those that are given, and makes the shapes: for the trails only when there are settings
// for them. Does not match exactly yet: two registers before the reading of the settings.
// FUNCTION: KNIGHTRIDER 0x004f43f0
void CUnkEffectObject::Unk0x004f43f0(void* p_state, CDaviIniFile* p_file, int p_a, int p_from)
{
    m_room = 10;
    CEffectParticleSystemSettings* from = reinterpret_cast<CEffectParticleSystemSettings*>(p_from);
    if (!from) {
        m_settings = new CEffectParticleSystemSettings(m_kind->m_owner);
        reinterpret_cast<CUnkParticleReader*>(m_settings.Get())->Unk0x004f72b0(p_state, p_file, p_a);
    }
    else {
        m_settings = from->Unk0x004f7310(p_state, p_file, p_a);
    }
    m_data = Unk0x004f4190(m_room);
    m_shape = reinterpret_cast<CUnkWideOwner*>(m_settings.Get())
                  ->Unk0x004f77c0(reinterpret_cast<int>(m_data.Get()), AddressOfName(Unk0x0048dda0(p_state)), p_a, 0);
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(this)->Unk0x004b7820(
        reinterpret_cast<CDaviGameState*>(m_shape.Get()), m_unk0x3c);
    Show(m_shape.Get());
    if (m_settings->m_trail) {
        m_trailPoints = 10;
        m_trailTriangles = 10;
        m_trailData = Unk0x004f3f60(m_trailPoints, m_trailTriangles, 0);
        m_trailShape =
            reinterpret_cast<CUnkBuiltOwner*>(m_settings.Get())
                ->Unk0x004f7770(
                    reinterpret_cast<int>(m_trailData.Get()), AddressOfName(Unk0x0048dda0(p_state)), p_a, 1);
        Show(m_trailShape.Get());
    }
}

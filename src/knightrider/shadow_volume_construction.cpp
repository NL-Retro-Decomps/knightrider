// Making a shadow that is cast by a closed shape: the shapes of a file (or a block) joined into one, its edges, and the
// shape of the shadow itself, which gets its points later. CDaviNiDynamicShadowVolume, NiTArray, NiTriBasedGeom,
// NiProperty and NiAlphaProperty are the game's names (from its RTTI), CUnkPropertyA is its NiZBufferProperty and
// CUnkPropertyB its NiVertexColorProperty. The others are ours.

#include "bolt_effect.h"
#include "davi_sorted_array.h"
#include "davi_string.h"
#include "mini_map.h"
class CDaviObjectWithRefProp;

// Also a function of its own (0x00403de0), which the original calls here.
struct CUnkHullPoint {
    CUnkHullPoint() {}
    CUnkHullPoint(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

// A colour, with the constructor that the original calls (bolt_skin_stepping.cpp).
struct CUnkSkinColour {
    CUnkSkinColour(float p_r = 0.0f, float p_g = 0.0f, float p_b = 0.0f, float p_a = 0.0f); // 0x005f6fd0

    float m_r; // 0x00
    float m_g; // 0x04
    float m_b; // 0x08
    float m_a; // 0x0c
};

struct CUnkPicturePlace {
    CUnkPicturePlace() {}
    CUnkPicturePlace(float p_u, float p_v) : m_u(p_u), m_v(p_v) {}

    float m_u; // 0x00
    float m_v; // 0x04
};

struct CUnkPoolEntry16 {
    CUnkPoolEntry16(); // 0x0058eec0, small_vectors.cpp

    CUnkHullPoint m_vector; // 0x00
    int m_unk0x0c;        // 0x0c
};

class CUnkPropertyB : public NiProperty {
public:
    CUnkPropertyB()
    {
        m_unk0x18 = 0;
        m_unk0x1c = 1;
    }
    virtual ~CUnkPropertyB();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    int m_unk0x18; // 0x18
    int m_unk0x1c; // 0x1c
};

class NiAlphaProperty : public NiProperty {
public:
    NiAlphaProperty()
    {
        SetBit(false, 0);
        SetField(6, 0xf, 1);
        SetField(7, 0xf, 5);
        SetBit(false, 9);
        SetField(0, 7, 10);
        m_testReference = 0;
        m_unk0x1c = 1;
    }

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }
    // For the destructor that the linker may take from this file: see particle_blend_properties.cpp.
    void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); }

    void SetThirteenth() { m_flags |= 1 << 13; }
    void SetSource(unsigned short p_factor) { m_flags = (m_flags & ~(0xf << 1)) | (p_factor << 1); }
    void SetTarget(unsigned short p_factor) { m_flags = (m_flags & ~(0xf << 5)) | (p_factor << 5); }

    unsigned char m_testReference; // 0x18
    int m_unk0x1c;                 // 0x1c
};
class CUnk0x00517f80 {
public:
    void Unk0x00517f80(CUnkPlain* p_value); // leaf_methods_assignments.cpp: takes another object
};

// One map of the texturing property, as in camera_target_locator_polygon.cpp.
class NiTexturingProperty {
public:
    NiTexturingProperty(); // leaf_getters.cpp
    virtual ~NiTexturingProperty();

    struct Picture : public CUnk0x00517f80 {
        CUnkPlain* m_object;
    } m_picture;     // 0x04
    int m_unk0x08;   // 0x08
    int m_unk0x0c;   // 0x0c
    int m_unk0x10;   // 0x10
    short m_unk0x14; // 0x14
    short m_unk0x16; // 0x16
};

template <class T>
class CUnkSlotArray {
public:
    virtual ~CUnkSlotArray();
    void SetAt(unsigned int p_index, const T& p_element); // counted_slot_arrays.cpp

    T* m_base;              // 0x04
    unsigned int m_maxSize; // 0x08
    unsigned int m_size;    // 0x0c
    unsigned int m_used;    // 0x10
    unsigned int m_growBy;  // 0x14
};

class CUnkPictureSlots : public CUnkSlotArray<int> {
public:
    NiTexturingProperty* At(unsigned int p_index) const
    {
        return reinterpret_cast<NiTexturingProperty*>(m_base[p_index]);
    }
    void Put(unsigned int p_index, NiTexturingProperty* const& p_picture)
    {
        SetAt(p_index, reinterpret_cast<const int&>(p_picture));
    }
};

// The texturing property itself, LIKELY the program's own NiTexturingProperty.
class CUnkPictureProperty : public NiProperty {
public:
    CUnkPictureProperty(); // 0x0059f4d0, the engine's
    virtual ~CUnkPictureProperty();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    NiTexturingProperty* Map()
    {
        NiTexturingProperty* map = m_maps.At(0);
        if (!map) {
            map = new NiTexturingProperty;
            m_maps.Put(0, map);
        }
        return map;
    }

    int m_mode;              // 0x18
    bool m_unk0x1c;          // 0x1c
    CUnkPictureSlots m_maps; // 0x20
    int m_unk0x38;           // 0x38
};

// A counted pointer whose release is a call.
template <class T>
class CUnkMemberPtr {
public:
    CUnkMemberPtr() : m_object(0) {}
    CUnkMemberPtr(T* p_object) : m_object(p_object)
    {
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->m_refCount++;
        }
    }

    void operator=(T* p_object)
    {
        if (p_object) {
            reinterpret_cast<CUnkOwnCounted*>(p_object)->m_refCount++;
        }
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
        m_object = p_object;
    }
    T* Get() const { return m_object; }
    T* operator->() const { return m_object; }

    T* m_object; // 0x00
};

// The shape of shadow_hulls.cpp, made of triangles.
class CUnkHullShape {
public:
    CUnkHullShape(unsigned short p_count, CUnkHullPoint* p_points, CUnkHullPoint* p_normals, void* p_colours,
                  void* p_texture, unsigned short p_triangles, unsigned short* p_corners); // 0x005ac830
    virtual ~CUnkHullShape();

    // As in bolt_effect.h: the cast has the counted pointer made by a call.
    void AddProperty(NiProperty* p_property)
    {
        (m_properties.*reinterpret_cast<CUnkAddProperty>(&CUnkCarriedSet::Unk0x0043b270))(
            reinterpret_cast<NiNode*>(p_property));
    }
    void Carry(CUnkPlainCounted* p_property) { m_properties.Unk0x0043b270(p_property); }

    char m_unk0x04[0x14 - 0x04];
    unsigned short m_flags; // 0x14
    char m_unk0x16[0xbc - 0x16];
    CUnkCarriedSet m_properties; // 0xbc
    char m_unk0xc0[0x100 - 0xc0];
};

class CUnkNamedParticles {
public:
    void Unk0x0058c460(const char* p_name); // the engine's: sets the name of a node
};

class CUnkProjectedShadowBase {
public:
    CUnkProjectedShadowBase(CDaviObjectWithRefProp* p_object); // 0x00602040
    virtual ~CUnkProjectedShadowBase();

    char m_unk0x04[0x4c - 0x04];
};

class CUnkEdgeShape;

// The edges of a shape: shadow_edge_maker.cpp.
class CUnkEdgeMaker {
public:
    CUnkEdgeMaker(CUnkEdgeShape* p_shape); // 0x00605e60

    char m_unk0x00[0x14];
};

class CDaviNiDynamicShadowVolume : public CUnkProjectedShadowBase {
public:
    CDaviNiDynamicShadowVolume(const DaviString& p_nif, const DaviString& p_node, float p_minHeight, float p_maxHeight,
                               void* p_bitmap, void* p_object);
    virtual ~CDaviNiDynamicShadowVolume();

    float m_width;                         // 0x4c: of what throws the shadow
    float m_height;                        // 0x50
    float m_unk0x54;                       // 0x54
    float m_minHeight;                     // 0x58
    float m_unk0x5c;                       // 0x5c
    short m_unk0x60;                       // 0x60
    char m_unk0x62[0x6c - 0x62];
    CUnkMemberPtr<CUnkHullShape> m_shape;  // 0x6c
    CUnkMemberPtr<CUnkPlain> m_bitmap;     // 0x70
    CUnkHullPoint m_unk0x74;               // 0x74
    CUnkMemberPtr<CUnkHullShape> m_caster; // 0x80
    CUnkHullPoint m_unk0x84;               // 0x84
    float m_unk0x90;                       // 0x90
    CUnkHullPoint m_unk0x94;               // 0x94
    CUnkEdgeMaker* m_edges;                // 0xa0
    int m_unk0xa4;                         // 0xa4
    CUnkPoolEntry16 m_planes[36];          // 0xa8
};

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp: a path
};
int Unk0x00484500(); // trivial_methods.cpp: the application

class CDaviGameState;

// The linker kept one copy constructor for all counted pointers (0x004b4340).
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

    CDaviGameState* m_object;
};

typedef CDaviRCPtr<CDaviGameState> CUnkPassedPart;

// The release, put in place.
class CUnkReleased : public CUnkOwnCounted {
public:
    void Release()
    {
        if (--m_refCount == 0) {
            delete this;
        }
    }
};

struct CUnkPart {
    CUnkPart() : m_object(0) {}
    ~CUnkPart()
    {
        if (m_object) {
            static_cast<CUnkReleased*>(m_object)->Release();
        }
    }

    CUnkOwnCounted* m_object;
};

// The pointers to functions only serve the match, as in placeholder_replacing.cpp: each file has its own class for a
// node.
class CUnkKindObject;
bool Unk0x0048e130(const DaviString& p_path, CDaviRCPtr<CUnkKindObject> p_parent, const DaviString& p_name,
                   CDaviRCPtr<CUnkKindObject>& p_part); // named_part_attaching.cpp
typedef bool (*CUnkPartLoad)(const DaviString& p_path, CUnkPassedPart p_parent, const DaviString& p_name,
                             CUnkPart& p_part);

// The linker kept one constructor for these rows (0x004a8570, ini_statistics.cpp).
struct IniUse;
template <>
class DaviArray<IniUse*> {
public:
    DaviArray();

    IniUse** m_items; // 0x00
    int m_count;      // 0x04
    int m_capacity;   // 0x08
};

struct CUnkMeasuredHolder;
int Unk0x006078f0(CUnkMeasuredHolder* p_holder, const float* p_value);                               // leaf_methods_three.cpp
void Unk0x00607720(CUnkHullShape* p_shape, DaviSortedArray<CUnkHullShape*, float>& p_hulls);          // shadow_hulls.cpp
CUnkHullShape* Unk0x00607410(const CUnkHullPoint& p_size, const CUnkHullPoint& p_middle); // light_reach_testing.cpp
void* Unk0x0048eb40(void* p_row); // small_passers.cpp: joins a row of shapes into one

// The shapes with the largest first, as DaviSortedArray in davi_sorted_array.h; its memory comes from the pools.
class CUnkSortedHulls : public DaviArray<IniUse*> {
public:
    typedef int (*Compare)(CUnkMeasuredHolder* p_hull, const float* p_radius);

    CUnkSortedHulls(Compare p_compare) : m_descending(1), m_compare(p_compare), m_unique(false) {}
    ~CUnkSortedHulls() { FreeItems(m_items, m_capacity); }

    static void FreeItems(IniUse** p_items, int p_count)
    {
        DaviMemory::Get()->Free(p_items, p_count * sizeof(IniUse*));
    }
    int Count() const { return m_count; }
    void* const& operator[](int p_index) const { return reinterpret_cast<void* const&>(m_items[p_index]); }

    int m_descending;  // 0x0c
    Compare m_compare; // 0x10
    bool m_unique;     // 0x14
};

class CUnkWalkedNode;
struct CUnkWalkPath;
typedef void (*CUnkVisit)(CUnkWalkedNode* p_node, void* p_user, CUnkWalkPath* p_path);
void Unk0x0048dcc0(CUnkWalkedNode* p_node, CUnkVisit p_visit, void* p_user, CUnkWalkPath* p_path); // scene_node_walks.cpp

class CUnkPooledRow {
public:
    unsigned int Unk0x00517e50(unsigned int p_index, void* const& p_item); // pooled_row_setting.cpp: sets, and grows
};

void** Unk0x0047d5e0(unsigned int p_count);

class NiTriBasedGeom;

// A row of the engine's.
template <class T>
class NiTArray {
public:
    NiTArray(unsigned int p_size, unsigned int p_grow)
    {
        m_capacity = p_size;
        m_grow = p_grow;
        m_end = 0;
        m_used = 0;
        m_items = reinterpret_cast<T*>(Unk0x0047d5e0(p_size));
    }
    virtual ~NiTArray() { FreeItems(m_items, m_capacity); }

    static void FreeItems(T* p_items, int p_count)
    {
        if (p_items) {
            DaviMemory::Get()->Free(p_items, p_count * sizeof(T));
        }
    }

    void Add(void* const& p_item) { reinterpret_cast<CUnkPooledRow*>(this)->Unk0x00517e50(m_end, p_item); }
    unsigned int Size() const { return m_end; }
    T At(unsigned int p_index) const { return m_items[p_index]; }
    void RemoveAll()
    {
        for (unsigned int i = 0; i < m_end; i++) {
            m_items[i] = 0;
        }
        m_end = 0;
        m_used = 0;
    }

    T* m_items;              // 0x04
    unsigned int m_capacity; // 0x08
    unsigned int m_end;      // 0x0c: one after the last that is set
    unsigned int m_used;     // 0x10
    unsigned int m_grow;     // 0x14
};

// The shapes in the file under the name of the node are joined; without them a block of the size of the object is used.
// FUNCTION: KNIGHTRIDER 0x00607be0
CDaviNiDynamicShadowVolume::CDaviNiDynamicShadowVolume(const DaviString& p_nif, const DaviString& p_node,
                                                       float p_minHeight, float p_maxHeight, void* p_bitmap,
                                                       void* p_object)
    : CUnkProjectedShadowBase(reinterpret_cast<CDaviObjectWithRefProp*>(p_object)), m_width(50.0f), m_height(80.0f),
      m_unk0x54(0.0f), m_minHeight(p_minHeight), m_unk0x5c(p_minHeight), m_unk0x60(0),
      m_bitmap(reinterpret_cast<CUnkPlain*>(p_bitmap)), m_unk0x74(50000.0f, 0.0f, 50000.0f),
      m_unk0x84(0.0f, 0.0f, -1.0f), m_unk0x90(100.0f), m_unk0x94(0.0f, 0.0f, 0.0f), m_edges(0), m_unk0xa4(0)
{
    CUnkSortedHulls hulls(Unk0x006078f0);
    DaviString path = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(p_nif, "nif");
    CUnkPart parent;
    CUnkPart part;
    bool loaded = reinterpret_cast<CUnkPartLoad>(Unk0x0048e130)(path, reinterpret_cast<const CUnkPassedPart&>(parent),
                                                                p_node, part);
    NiTArray<NiTriBasedGeom*> shapes(1, 1);
    if (loaded) {
        Unk0x0048dcc0(reinterpret_cast<CUnkWalkedNode*>(part.m_object), reinterpret_cast<CUnkVisit>(Unk0x00607720),
                      &hulls, 0);
        for (int i = 0; i < hulls.Count(); i++) {
            shapes.Add(hulls[i]);
        }
    }
    else {
        CUnkHullPoint size(m_width * 0.5f, m_height * 0.5f, 1.0f);
        CUnkHullPoint middle(0.0f, 0.0f, 10.0f);
        CUnkHullShape* block = Unk0x00607410(size, middle);
        shapes.Add(reinterpret_cast<void* const&>(block));
    }
    m_caster = static_cast<CUnkHullShape*>(Unk0x0048eb40(&shapes));
    for (unsigned short j = 0; j < shapes.Size(); j++) {
        CUnkHullShape* shape = reinterpret_cast<CUnkHullShape*>(shapes.At(j));
        if (shape) {
            delete shape;
        }
    }
    shapes.RemoveAll();
    m_edges = new CUnkEdgeMaker(reinterpret_cast<CUnkEdgeShape*>(m_caster.Get()));
    reinterpret_cast<CUnkNamedParticles*>(m_caster.Get())->Unk0x0058c460("caster");

    unsigned short* corners = new unsigned short[4096];
    for (unsigned short k = 0; k < 4096; k++) {
        corners[k] = k;
    }
    m_shape = new CUnkHullShape(4096, new CUnkHullPoint[4096], 0, new CUnkSkinColour[4096], new CUnkPicturePlace[4096],
                                1365, corners);
    reinterpret_cast<CUnkNamedParticles*>(m_shape.m_object)->Unk0x0058c460("shadowquad");

    if (p_bitmap) {
        CUnkPictureProperty* picture = new CUnkPictureProperty;
        picture->m_mode = 2;
        picture->Map()->m_unk0x0c = 1;
        picture->Map()->m_picture.Unk0x00517f80(reinterpret_cast<CUnkPlain*>(p_bitmap));
        picture->Map()->m_unk0x08 = 0;
        m_shape->AddProperty(picture);
    }

    CUnkPropertyA* depth = new CUnkPropertyA;
    depth->SetBit(true, 0);
    depth->SetBit(false, 1);
    m_shape->AddProperty(depth);

    CUnkPropertyB* colouring = new CUnkPropertyB;
    colouring->m_unk0x1c = 0;
    colouring->m_unk0x18 = 1;
    m_shape->Carry(reinterpret_cast<CUnkPlainCounted*>(colouring));

    NiAlphaProperty* blending = new NiAlphaProperty;
    blending->SetBit(true, 0);
    blending->SetThirteenth();
    blending->SetSource(6);
    blending->SetTarget(7);
    m_shape->Carry(reinterpret_cast<CUnkPlainCounted*>(blending));

    reinterpret_cast<CUnkSceneNodeTimer*>(m_shape.m_object)->Unk0x0056b1f0();
    reinterpret_cast<CUnkSceneParent*>(m_shape.m_object)->Update(-1.0f, true);

    m_caster->Carry(reinterpret_cast<CUnkPlainCounted*>(colouring));
    m_caster->Carry(reinterpret_cast<CUnkPlainCounted*>(depth));
    m_caster->m_flags |= 1;
    reinterpret_cast<CUnkSceneNodeTimer*>(m_caster.m_object)->Unk0x0056b1f0();
    reinterpret_cast<CUnkSceneParent*>(m_caster.m_object)->Update(-1.0f, true);
}

// The memory for a row of pointers.
#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0047d5e0
void** Unk0x0047d5e0(unsigned int p_count)
{
    DaviMemory* memory = DaviMemory::Get();
    return static_cast<void**>(memory->Allocate(p_count * sizeof(void*)));
}
#pragma auto_inline(on)

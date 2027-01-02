// Gathering the shapes of a batch manager: each shape with its name goes to the batch of its picture. CBatchMgr, CBatch and
// CBatchGeom are the game's names (from its RTTI), the others are ours.

#include "davi_array.h"
#include "davi_memory.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// The same as in davi_rc.h, but with a constructor that is called.
class CDaviObject {
public:
    ~CDaviObject() {}
};
class CDaviObjectVirtual : public CDaviObject {
public:
    virtual ~CDaviObjectVirtual() {}
};
class CDaviObjectVirtualNoCopy : public CDaviObjectVirtual {
};
class CDaviRC : public CDaviObjectVirtualNoCopy {
public:
    CDaviRC(); // 0x00422330

    int m_refs; // 0x04
};

class NiNode;
class CDaviGameState;
class CFixedProperty;
class CUnkAddItemA;
struct CUnkSelfDeleting;
class CUnkFreedItem;
class CSoundDef2d;

// The linker kept these copies for all counted pointers.
template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // 0x00490050, leaf_getters_100c.cpp

    NiNode* m_object; // 0x00
};
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr(); // 0x0043b940, ini_file_system.cpp

    void* m_object; // 0x00
};
template <>
class DaviArray<CDaviRCPtr<CUnkAddItemA> > {
public:
    void Add(const CDaviRCPtr<CUnkAddItemA>& p_item); // 0x0048fdc0, davi_array_adds.cpp

    CDaviRCPtr<CUnkAddItemA>* m_items; // 0x00
    int m_count;                       // 0x04
    int m_capacity;                    // 0x08
};
template <>
class DaviArray<CDaviRCPtr<CUnkSelfDeleting> > {
public:
    void Clear(bool p_free); // 0x004c5970, leaf_methods_three.cpp
};
template <class T>
class CUnkResourceStore {
public:
    int IndexOf(const DaviString& p_name) const; // 0x004b3b80, sorted_resources.cpp
};

// A counted pointer on its way, with both steps as calls.
struct CUnkHeld {
    CUnkHeld(void* p_object)
    {
        reinterpret_cast<CDaviRCPtr<NiNode>*>(this)->CDaviRCPtr<NiNode>::CDaviRCPtr(static_cast<NiNode*>(p_object));
    }
    ~CUnkHeld() { reinterpret_cast<CDaviRCPtr<CFixedProperty>*>(this)->~CDaviRCPtr(); }

    void* m_object; // 0x00
};

struct CUnkWalked;

// The types of the engine.
class CUnkRtti;
extern CUnkRtti g_unk0x0065cd78; // leaf_methods_eleven.cpp: of a shape
extern int g_unk0x0065d060;      // scene_texture_counting.cpp: of NiSourceTexture

// The type of what a shape shows.
// GLOBAL: KNIGHTRIDER 0x0065cd28
int g_unk0x0065cd28;

class CUnkWalker {
public:
    bool Unk0x0043abd0(const CUnkWalked* p_sought); // tiny_calls.cpp: is it of this type
};

static inline bool IsOfType(void* p_object, const void* p_type)
{
    return static_cast<CUnkWalker*>(p_object)->Unk0x0043abd0(static_cast<const CUnkWalked*>(p_type));
}

class CUnkMaybeTarget {
public:
    void* Unk0x004aa1b0(); // animation_ref_forwards.cpp: LIKELY how the picture's points are kept
};

struct CUnkPictureMap {
    int m_unk0x00;
    CUnkMaybeTarget* m_picture; // 0x04
};

class CLeaf0x004aa1a0 {
public:
    int Unk0x004aa1a0(); // leaf_getters_100.cpp: a number for its picture
};

struct CUnkTexturing {
    CUnkMaybeTarget* Picture() const { return m_maps[0]->m_picture; }

    char m_unk0x00[0x24];
    CUnkPictureMap** m_maps; // 0x24
};

struct CUnkBlending {
    bool Blends() const { return m_flags & 1; }
    bool Tests() const { return (m_flags >> 9) & 1; }

    char m_unk0x00[0x14];
    unsigned short m_flags; // 0x14
};

struct CUnkVector4 {
    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
    float m_w; // 0x0c
};

// What a shape shows: its points and their colours.
class CUnkShapeData {
public:
    void Unk0x0057c4b0(bool p_unk);

    char m_unk0x00[0x08];
    unsigned short m_count; // 0x08
    char m_unk0x0a[0x24 - 0x0a];
    CUnkVector4* m_colors; // 0x24
};

#pragma auto_inline(off)
// This empty body is not the engine's: it only gives the call a name.
// LIBRARY: KNIGHTRIDER 0x0057c4b0
// CUnkShapeData::Unk0x0057c4b0

void CUnkShapeData::Unk0x0057c4b0(bool p_unk)
{
}
#pragma auto_inline(on)

// A ball around something.
struct CUnkReach {
    void Unk0x005b6190(const CUnkReach* p_other);

    float m_centre[3]; // 0x00
    float m_radius;    // 0x0c
};

#pragma auto_inline(off)
// The same: LIKELY makes the ball large enough for the other one.
// LIBRARY: KNIGHTRIDER 0x005b6190
// CUnkReach::Unk0x005b6190

void CUnkReach::Unk0x005b6190(const CUnkReach* p_other)
{
}
#pragma auto_inline(on)

struct CUnkWalkControl;

class CUnkWalkThing {
public:
    CUnkWalkControl* Unk0x0056ae80(int p_kind); // node_fading.cpp: its property of that kind
};

class CUnkNamedParticles {
public:
    void Unk0x0058c460(const char* p_name); // vehicle_lighting_construction.cpp: sets its name
};

class CUnkBatchShape {
public:
    virtual void V00(), V01(), V02(), V03(), V04(), V05(), V06(), V07(), V08(), V09(), V0a(), V0b(), V0c(), V0d(), V0e();
    virtual void V0f(), V10(), V11(), V12(), V13(), V14(), V15(), V16(), V17(), V18(), V19(), V1a(), V1b(), V1c(), V1d();
    virtual void V1e(), V1f(), V20(), V21(), V22(), V23(), V24(), V25(), V26(), V27(), V28(), V29(), V2a(), V2b(), V2c();
    virtual void Unk0xb4();

    CUnkTexturing* Texturing()
    {
        return reinterpret_cast<CUnkTexturing*>(reinterpret_cast<CUnkWalkThing*>(this)->Unk0x0056ae80(8));
    }
    CUnkBlending* Blending()
    {
        return reinterpret_cast<CUnkBlending*>(reinterpret_cast<CUnkWalkThing*>(this)->Unk0x0056ae80(0));
    }

    char m_unk0x04[0x1c - 0x04];
    CUnkReach m_reach; // 0x1c
    char m_unk0x2c[0xe8 - 0x2c];
    CUnkShapeData* m_data; // 0xe8
};

static inline CUnkBatchShape* AsShape(void* p_object)
{
    return static_cast<CUnkBatchShape*>(p_object ? (IsOfType(p_object, &g_unk0x0065cd78) ? p_object : 0) : 0);
}

// Kinds 1 and 3 LIKELY mean that the picture says how much can be seen through it.

static inline bool HidesHoles(CUnkBatchShape* p_shape)
{
    CUnkTexturing* texturing = p_shape->Texturing();
    CUnkBlending* blending = p_shape->Blending();
    if (!texturing) {
        return false;
    }
    bool result = false;
    if (texturing->Picture() && IsOfType(texturing->Picture(), &g_unk0x0065d060)) {
        CUnkMaybeTarget* picture = texturing->Picture();
        if (picture->Unk0x004aa1b0()) {
            int kind = *static_cast<int*>(picture->Unk0x004aa1b0());
            if (kind == 1 || kind == 3) {
                if (!blending || (!blending->Blends() && !blending->Tests())) {
                    result = true;
                }
            }
        }
    }
    return result;
}

static inline bool IsSolid(CUnkBatchShape* p_shape)
{
    CUnkTexturing* texturing = p_shape->Texturing();
    CUnkBlending* blending = p_shape->Blending();
    if (!texturing) {
        return true;
    }
    bool result = true;
    if (texturing->Picture() && IsOfType(texturing->Picture(), &g_unk0x0065d060)) {
        CUnkMaybeTarget* picture = texturing->Picture();
        if (picture->Unk0x004aa1b0()) {
            int kind = *static_cast<int*>(picture->Unk0x004aa1b0());
            if (kind == 1 || kind == 3) {
                if (blending && (blending->Blends() || blending->Tests())) {
                    result = false;
                }
            }
        }
    }
    return result;
}

// As in deleting_destructors4.cpp.
class CUnkBatchData {
public:
    virtual ~CUnkBatchData();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

template <>
class CDaviRCPtr<CUnkBatchData> {
public:
    CDaviRCPtr(void* p_object)
    {
        reinterpret_cast<CDaviRCPtr<NiNode>*>(this)->CDaviRCPtr<NiNode>::CDaviRCPtr(static_cast<NiNode*>(p_object));
    }
    ~CDaviRCPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkBatchData* m_object; // 0x00
};

class CBatchGeom : public CDaviRC {
public:
    CBatchGeom(CUnkBatchShape* p_shape) : m_unk0x08(-1), m_shape(p_shape), m_unk0x11(false)
    {
        m_unk0x10 = p_shape->m_data ? IsOfType(p_shape->m_data, &g_unk0x0065cd28) : false;
    }

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }
    void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); }

    int m_unk0x08;                     // 0x08
    CDaviRCPtr<CUnkBatchData> m_shape; // 0x0c
    bool m_unk0x10;                    // 0x10
    bool m_unk0x11;                    // 0x11
};

class CUnkNumberedName {
public:
    DaviString Unk0x004a9970() const; // tiny_calls2.cpp
};

class CUnkEffectStateUser {
public:
    void Unk0x004a9990(void* p_effect); // release_destructors.cpp
};

class CBatch : public CDaviRC {
public:
    CBatch(const int& p_unk0, int p_unk1); // counted_constructors.cpp
    virtual ~CBatch();

    DaviArray<CDaviRCPtr<CUnkAddItemA> > m_geoms; // 0x08
    char m_unk0x14[0x28 - 0x14];
    bool m_unk0x28; // 0x28
};

typedef CDaviRCPtr<CDaviGameState> CUnkRowItem;

class CUnkSortedPointers {
public:
    int Unk0x004b3980(const CUnkRowItem& p_item, const void* p_key); // batch_row_adding.cpp
};

struct CUnkSortedEntries {
    int IndexOf(const int& p_key) const
    {
        return reinterpret_cast<const CUnkResourceStore<CSoundDef2d>*>(this)->IndexOf(
            reinterpret_cast<const DaviString&>(p_key));
    }
    void Add(const CUnkHeld& p_item, const int& p_key)
    {
        reinterpret_cast<CUnkSortedPointers*>(this)->Unk0x004b3980(
            reinterpret_cast<const CUnkRowItem&>(p_item), &p_key);
    }

    CBatch** m_items; // 0x00
    char m_unk0x04[0x18 - 0x04];
};

// The shapes that were found.
struct CUnkFoundRow {
    CUnkFoundRow() : m_items(0), m_count(0), m_capacity(0) {}
    ~CUnkFoundRow() { reinterpret_cast<DaviArray<CDaviRCPtr<CUnkSelfDeleting> >*>(this)->Clear(true); }

    void** m_items; // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

class CUnkWalkedNode;
void Unk0x0048e4a0(CUnkWalkedNode* p_node, const char* p_name, DaviArray<CDaviRCPtr<CUnkFreedItem> >* p_row,
                   int p_exact); // scene_node_walks.cpp

static inline float Brightness(CUnkVector4 p_color)
{
    return p_color.m_x * 0.299f + p_color.m_y * 0.587f + p_color.m_z * 0.114f;
}

class CBatchMgr : public CDaviRC {
public:
    virtual ~CBatchMgr();

    int Unk0x004a9dc0(void* p_source);

    CUnkSortedEntries m_entries; // 0x08
    int m_unk0x20;
    int m_unk0x24;
    bool m_unk0x28;
    CUnkReach m_reach; // 0x2c
    void* m_unk0x3c;
};

// FUNCTION: KNIGHTRIDER 0x004a9dc0
int CBatchMgr::Unk0x004a9dc0(void* p_source)
{
    CUnkFoundRow found;
    DaviString name = DaviString::Format("BatchMgr%d", m_unk0x24);
    Unk0x0048e4a0(static_cast<CUnkWalkedNode*>(p_source), name.Text(),
        reinterpret_cast<DaviArray<CDaviRCPtr<CUnkFreedItem> >*>(&found), 1);
    for (int i = 0; i < found.m_count; i++) {
        CUnkBatchShape* shape = AsShape(found.m_items[i]);
        bool hides = HidesHoles(shape);
        bool solid = IsSolid(shape);
        CBatchGeom* geom = new CBatchGeom(shape);
        if (hides) {
            shape->m_data->Unk0x0057c4b0(true);
            shape->Unk0xb4();
            CUnkVector4* colors = shape->m_data->m_colors;
            if (colors) {
                for (int j = 0; j < shape->m_data->m_count; j++) {
                    float brightness = Brightness(colors[j]);
                    if (brightness < 0.5f) {
                        brightness = 0.0f;
                    }
                    colors[j].m_w = brightness;
                }
            }
        }
        CUnkTexturing* texturing = shape->Texturing();
        int key = !texturing ? 0 : reinterpret_cast<CLeaf0x004aa1a0*>(texturing)->Unk0x004aa1a0();
        int index = m_entries.IndexOf(key);
        CBatch* batch;
        if (index < 0) {
            CUnkHeld made(new CBatch(key, m_unk0x24));
            m_entries.Add(made, key);
            batch = static_cast<CBatch*>(made.m_object);
        }
        else {
            batch = m_entries.m_items[index];
        }
        reinterpret_cast<CUnkNamedParticles*>(geom->m_shape.m_object)->Unk0x0058c460(
            reinterpret_cast<CUnkNumberedName*>(batch)->Unk0x004a9970().Text());
        batch->m_geoms.Add(reinterpret_cast<const CDaviRCPtr<CUnkAddItemA>&>(CUnkHeld(geom)));
        batch->m_unk0x28 = solid;
        if (hides) {
            reinterpret_cast<CUnkEffectStateUser*>(batch)->Unk0x004a9990(m_unk0x3c);
        }
        if (i == 0) {
            m_reach = shape->m_reach;
        }
        else {
            m_reach.Unk0x005b6190(&shape->m_reach);
        }
    }
    return found.m_count;
}

// Loading the shadow skin from a stream; shadow_skin_save.cpp saves it. NiDaviShadowSkinStreamable and
// CShadowSkinTriangles are the game's names (from its RTTI); members and the other names are ours.

#include "davi_array.h"

struct CUnkSource {
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Read(void* p_to, int p_size); // 0x08
};

class CUnkArchive {
public:
    char m_unk0x00[0x48];
    CUnkSource* m_input; // 0x48
};

void Unk0x004b40d0(CUnkSource* p_source, int* p_to, int p_count); // tiny_calls2.cpp

class CUnkTextLoader {
public:
    void Unk0x0056c1c0(CUnkArchive* p_archive); // the engine's: the load of the class below this one
};

// The original calls the constructor and the release of CDaviRC here; with davi_rc.h they are put in place.
class CDaviRC {
public:
    CDaviRC();
    virtual ~CDaviRC();

    void AddRef() { m_refs++; }
    void Release();

    int m_refs; // 0x04
};

template <class T>
class CDaviRCPtr;

class NiNode;
class CFixedProperty;
class CDaviGameState;
class CUnkAddItemA;
class CUnkRowObject;
struct IniEntry;
struct IniSection;
struct IniUse;

// The linker kept one copy of equal functions, and these are the types that the kept ones have in this project.
template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // 0x00490050

    NiNode* m_object;
};

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr(); // 0x0043b940

    void* m_object;
};

template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other); // 0x004b4340

    void* m_object;
};

template <>
class DaviArray<IniUse*> {
public:
    DaviArray(); // 0x004a8570

    int* m_items;   // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

template <>
class DaviArray<IniEntry*> {
public:
    void Clear(bool p_free); // 0x004b3c10
};

template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const; // 0x0052ef10
};

template <>
class DaviArray<CDaviRCPtr<CUnkRowObject> > {
public:
    void Reserve(int p_capacity); // 0x004fb510
};

template <>
class DaviArray<CDaviRCPtr<CUnkAddItemA> > {
public:
    void Add(const CDaviRCPtr<CUnkAddItemA>& p_item); // 0x0048fdc0
};

class CUnkGrowingList {
public:
    void Unk0x004b3850(int p_capacity); // leaf_methods_three.cpp
};

class CUnkNumberRow {
public:
    void InsertAt(int p_index, int p_count, const int& p_item); // numbered_row_inserting.cpp
};

class CLeaf0x00490320 {
public:
    int Unk0x00490320(int p_unk); // leaf_getters_100b.cpp: the room for a row of triples
};

// A row of numbers.
struct CUnkCornerRow : public DaviArray<IniUse*> {
    void Clear() { reinterpret_cast<DaviArray<IniEntry*>*>(this)->Clear(true); }

    // The count is a reference only for the match, which a plain number loses.
    void Resize(const unsigned int& p_count)
    {
        reinterpret_cast<CUnkGrowingList*>(this)->Unk0x004b3850(p_count);
        reinterpret_cast<CUnkNumberRow*>(this)->InsertAt(0, p_count, 0);
    }
};

struct CUnkLoadContext;

class CUnkIndexed {
public:
    void Unk0x004b3140(CUnkLoadContext* p_context, int p_unk, int p_unk2); // index_load.cpp: as LoadFirst below
};

// Its table is annotated in member_constructors2.cpp.
class CShadowSkinTriangles : public CDaviRC {
public:
    CShadowSkinTriangles() : m_triangles(0) {}
    virtual ~CShadowSkinTriangles();

    void LoadFirst(CUnkArchive* p_archive)
    {
        unsigned int count;
        Unk0x004b40d0(p_archive->m_input, reinterpret_cast<int*>(&count), 1);
        m_firstCorners.Clear();
        if (count > 0) {
            m_firstCorners.Resize(count);
            Unk0x004b40d0(p_archive->m_input, m_firstCorners.m_items, count);
        }
    }

    CUnkCornerRow m_firstCorners; // 0x08
    // A CDaviRCPtr<CUnkTrianglePoints> in shadow_skin_triangle_moving.cpp. Here it is only set to 0.
    void* m_triangles; // 0x14
};

// A pointer that counts: made in place, released by a call.
struct CUnkTrianglesPtr {
    CUnkTrianglesPtr(CShadowSkinTriangles* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkTrianglesPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CShadowSkinTriangles* m_object;
};

// The same, made and released by calls.
struct CUnkTrianglesPtrByCall : public CDaviRCPtr<NiNode> {
    CUnkTrianglesPtrByCall(CShadowSkinTriangles* p_object) : CDaviRCPtr<NiNode>(reinterpret_cast<NiNode*>(p_object)) {}
    ~CUnkTrianglesPtrByCall()
    {
        reinterpret_cast<CDaviRCPtr<CFixedProperty>*>(this)->~CDaviRCPtr<CFixedProperty>();
    }
};

struct CUnkTrianglesRow {
    void MakeRoomFor(int p_count)
    {
        if (p_count > m_capacity) {
            reinterpret_cast<DaviArray<CDaviRCPtr<CUnkRowObject> >*>(this)->Reserve(p_count);
        }
    }

    void Add(const CUnkTrianglesPtr& p_item)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<CDaviRCPtr<CUnkRowObject> >*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        new (m_items + m_count)
            CDaviRCPtr<CDaviGameState>(reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_item));
        m_count++;
    }

    void AddByCall(const CUnkTrianglesPtrByCall& p_item)
    {
        reinterpret_cast<DaviArray<CDaviRCPtr<CUnkAddItemA> >*>(this)->Add(
            reinterpret_cast<const CDaviRCPtr<CUnkAddItemA>&>(p_item));
    }

    CShadowSkinTriangles** m_items; // 0x00
    int m_count;                    // 0x04
    int m_capacity;                 // 0x08
};

// A point. shadow_skin_save.cpp has it as CUnkSkinPoint; the name here is that of the row whose Reserve is called.
struct CUnkTriple {
    float m_x;
    float m_y;
    float m_z;
};

template <>
class DaviArray<CUnkTriple> {
public:
    void Reserve(int p_capacity); // 0x004b3e90
};

struct CUnkTripleRow {
    void MakeRoomFor(int p_count)
    {
        if (p_count > m_capacity) {
            reinterpret_cast<DaviArray<CUnkTriple>*>(this)->Reserve(p_count);
        }
    }

    void Add(const CUnkTriple& p_item)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<CUnkTriple>*>(this)->Reserve(
                reinterpret_cast<CLeaf0x00490320*>(this)->Unk0x00490320(m_count + 1));
        }
        new (m_items + m_count) CUnkTriple(p_item);
        m_count++;
    }

    CUnkTriple* m_items; // 0x00
    int m_count;         // 0x04
    int m_capacity;      // 0x08
};

class NiDaviShadowSkinStreamable {
public:
    void Unk0x004a94c0(CUnkArchive* p_archive);

    char m_unk0x00[0xe0];
    CUnkTripleRow m_points;    // 0xe0
    CUnkTrianglesRow m_first;  // 0xec
    CUnkTrianglesRow m_second; // 0xf8
};

const int c_version = 100;

// Nothing is read from a stream of another version. The number at the end is read but not looked at.
// FUNCTION: KNIGHTRIDER 0x004a94c0
void NiDaviShadowSkinStreamable::Unk0x004a94c0(CUnkArchive* p_archive)
{
    reinterpret_cast<CUnkTextLoader*>(this)->Unk0x0056c1c0(p_archive);
    int version;
    p_archive->m_input->Read(&version, 4);
    if (version == c_version) {
        unsigned int pointCount;
        p_archive->m_input->Read(&pointCount, 4);
        m_points.MakeRoomFor(pointCount);
        for (unsigned int i = 0; i < pointCount; i++) {
            CUnkTriple point;
            p_archive->m_input->Read(&point, sizeof(point));
            m_points.Add(point);
        }
        unsigned int count;
        p_archive->m_input->Read(&count, 4);
        m_first.MakeRoomFor(count);
        m_second.MakeRoomFor(count);
        for (unsigned int j = 0; j < count; j++) {
            CShadowSkinTriangles* first = new CShadowSkinTriangles;
            first->LoadFirst(p_archive);
            m_first.Add(first);
            CShadowSkinTriangles* second = new CShadowSkinTriangles;
            reinterpret_cast<CUnkIndexed*>(second)->Unk0x004b3140(
                reinterpret_cast<CUnkLoadContext*>(p_archive), version, pointCount);
            m_second.AddByCall(second);
        }
        int end;
        Unk0x004b40d0(p_archive->m_input, &end, 1);
    }
}

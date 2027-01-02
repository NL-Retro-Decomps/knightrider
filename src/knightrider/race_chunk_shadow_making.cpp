// Gives the chunks of a track the triangles of their shadows. NiDaviShadowSkinStreamable, CShadowSkinTriangles and CDaviRC
// are the game's names (from its RTTI), the others are ours.

#include "davi_array.h"

// The original calls the constructor and the release of CDaviRC here; with davi_rc.h they are put in place.
class CDaviRC {
public:
    CDaviRC();
    virtual ~CDaviRC();

    void AddRef() { m_refs++; }
    void Release();

    int m_refs; // 0x04
};

#include "davi_rc_ptr.h"

struct IniEntry;
struct IniUse;
class CDaviIniFile;
class CUnkMarked;
class CUnkPlain;

// The linker kept one copy of equal functions, and these are the types that the kept ones have in this project.
template <>
class DaviArray<IniUse*> {
public:
    DaviArray(); // 0x004a8570

    int* m_items;         // 0x00
    unsigned int m_count; // 0x04
    int m_capacity;       // 0x08
};

template <>
class DaviArray<IniEntry*> {
public:
    void Clear(bool p_free); // 0x004b3c10
};

template <>
class DaviArray<CDaviIniFile*> {
public:
    void Add(CDaviIniFile* const& p_item); // row_appends.cpp
};

class CUnkGrowingList {
public:
    void Unk0x004b3850(int p_capacity); // leaf_methods_three.cpp
};

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_value); // leaf_methods_assignments.cpp: holds it
};

class CUnk0x00517f80 {
public:
    void Unk0x00517f80(CUnkPlain* p_value); // the same file: holds it
};

void Unk0x004a8db0(CDaviRCPtr<CDaviRC>* p_first, CDaviRCPtr<CDaviRC>* p_last); // race_chunk_destructor.cpp

class CUnkTripleRow {
public:
    void Unk0x004b3e20(const CUnkTripleRow& p_other); // row_growth_and_walks.cpp: takes a copy, when this one is empty
};

struct CUnkTriple3 {
    float m_x;
    float m_y;
    float m_z;
};

// A counted object that is released in place.
class CUnkReleasedInPlace {
public:
    virtual ~CUnkReleasedInPlace();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }
    __forceinline void DeleteThis()
    {
        m_refs = -1;
        delete this;
    }

    int m_refs; // 0x04
};

struct CUnkPointRow {
    void operator=(const CUnkPointRow& p_other)
    {
        if (&p_other != this) {
            reinterpret_cast<DaviArray<IniEntry*>*>(this)->Clear(true);
            reinterpret_cast<CUnkTripleRow*>(this)->Unk0x004b3e20(reinterpret_cast<const CUnkTripleRow&>(p_other));
        }
    }
    void Clear()
    {
        DestroyItems(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CUnkTriple3* m_items; // 0x00
    unsigned int m_count; // 0x04
    int m_capacity;       // 0x08
};

class CShadowSkinTriangles;

// A counted pointer that is set by a call, as the original does in most places here.
template <class T>
struct CUnkSetByCall {
    void operator=(T* p_object)
    {
        reinterpret_cast<CUnk0x004c5b50*>(this)->Unk0x004c5b50(reinterpret_cast<CUnkMarked*>(p_object));
    }

    T* m_object;
};

// Rows with the triangles for each chunk.
struct CUnkTrianglesRow {
    CShadowSkinTriangles* operator[](int p_index) const { return m_items[p_index]; }
    void Clear()
    {
        Unk0x004a8db0(reinterpret_cast<CDaviRCPtr<CDaviRC>*>(m_items),
            reinterpret_cast<CDaviRCPtr<CDaviRC>*>(m_items + m_count));
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CShadowSkinTriangles** m_items; // 0x00
    int m_count;                    // 0x04
    int m_capacity;                 // 0x08
};

// As in shadow_skin_loading.cpp, which loads it.
class NiDaviShadowSkinStreamable {
public:
    char m_unk0x00[0xe0];
    CUnkPointRow m_points;     // 0xe0
    CUnkTrianglesRow m_first;  // 0xec
    CUnkTrianglesRow m_second; // 0xf8
};

// The corners of triangles, three for each.
class CUnkTrianglePoints : public CUnkReleasedInPlace {
public:
    unsigned int Triangles() const { return m_points.m_count / 3; }

    CUnkPointRow m_points;              // 0x08
    NiDaviShadowSkinStreamable* m_skin; // 0x14: where it came from, when that has triangles for each chunk
};

struct CUnkInPlace {};

// Its table is annotated in member_constructors2.cpp.
class CShadowSkinTriangles : public CDaviRC {
public:
    CShadowSkinTriangles(); // member_constructors2.cpp
    // The same. The original puts it in place in two of the four places; the argument only tells them apart.
    CShadowSkinTriangles(CUnkInPlace) : m_triangles(0) {}
    virtual ~CShadowSkinTriangles();

    void Unk0x004b2b90(CUnkTrianglePoints* p_triangles, const CUnkTriple3& p_firstPlace, const CUnkTriple3& p_firstWay,
        const CUnkTriple3& p_secondPlace, const CUnkTriple3& p_secondWay); // shadow_skin_triangle_picking.cpp
    void Unk0x004b29f0(CShadowSkinTriangles* p_from, CShadowSkinTriangles* p_first,
        CShadowSkinTriangles* p_second); // shadow_skin_triangle_moving.cpp

    void SetTriangles(CUnkTrianglePoints* p_triangles)
    {
        reinterpret_cast<CUnkSetByCall<CUnkTrianglePoints>&>(m_triangles) = p_triangles;
    }
    // Takes all triangles.
    __forceinline void TakeAll(CUnkTrianglePoints* p_triangles)
    {
        SetTriangles(p_triangles);
        reinterpret_cast<CUnkGrowingList&>(m_firstCorners).Unk0x004b3850(p_triangles->Triangles());
        for (unsigned int i = 0; i < p_triangles->Triangles(); i++) {
            int corner = i * 3;
            reinterpret_cast<DaviArray<CDaviIniFile*>&>(m_firstCorners)
                .Add(reinterpret_cast<CDaviIniFile* const&>(corner));
        }
    }

    DaviArray<IniUse*> m_firstCorners; // 0x08: for each picked triangle, the index of its first corner
    CUnkTrianglePoints* m_triangles;   // 0x14
};

struct CUnkShadowPtr {
    __forceinline void Set(CShadowSkinTriangles* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_object;
    }

    CShadowSkinTriangles* m_object;
};

// As in road_chunks_near_place.cpp.
struct CUnkRoadChunk {
    char m_unk0x00[0x08];
    CUnkTriple3 m_place; // 0x08
    char m_unk0x14[0x50 - 0x14];
    CUnkTriple3 m_direction;                      // 0x50
    CUnkSetByCall<CShadowSkinTriangles> m_first;  // 0x5c
    CUnkSetByCall<CShadowSkinTriangles> m_second; // 0x60
};

// The chunks of the track: the class that road_chunks_near_place.cpp has as CUnkRoadFollower.
class CUnkChunkAdder {
public:
    void Unk0x004af700(CDaviRCPtr<CUnkTrianglePoints> p_points);

    static int Wrap(int p_index, int p_count) { return (p_index + p_count * 10) % p_count; }
    // One object for the whole track.
    __forceinline void MakeWhole()
    {
        CUnkTrianglePoints* points = reinterpret_cast<CUnkTrianglePoints*>(m_triangles.Get());
        CShadowSkinTriangles* whole = new CShadowSkinTriangles;
        whole->TakeAll(points);
        m_shadow.Set(whole);
    }

    char m_unk0x00[0x08];
    CUnkRoadChunk** m_chunks; // 0x08
    int m_count;              // 0x0c
    char m_unk0x10[0x24 - 0x10];
    CDaviRCPtr<CDaviRC> m_triangles; // 0x24: the CUnkTrianglePoints
    char m_unk0x28[0xb7 - 0x28];
    bool m_forEachChunk;          // 0xb7: whether each chunk has shadow triangles of its own
    CUnkShadowPtr m_shadow;       // 0xb8: the CShadowSkinTriangles of the whole track, when 0xb7 is off
};

// With a skin that has the triangles for each chunk, those are used. Otherwise they are picked here: first for each chunk the
// triangles between its plane and that of the next, and then, for the next one, what is left.
// FUNCTION: KNIGHTRIDER 0x004af700
void CUnkChunkAdder::Unk0x004af700(CDaviRCPtr<CUnkTrianglePoints> p_points)
{
    m_triangles = reinterpret_cast<CDaviRC*>(p_points.Get());
    if (m_triangles.Get()) {
        CUnkTrianglePoints* points = reinterpret_cast<CUnkTrianglePoints*>(m_triangles.Get());
        NiDaviShadowSkinStreamable* skin = points->m_skin;
        if (skin) {
            points->m_points = skin->m_points;
            skin->m_points.Clear();
            if (!m_forEachChunk) {
                MakeWhole();
            }
            else {
                for (int i = 0; i < m_count; i++) {
                    skin->m_first[i]->SetTriangles(p_points.Get());
                    m_chunks[i]->m_first = skin->m_first[i];
                    skin->m_second[i]->SetTriangles(p_points.Get());
                    m_chunks[i]->m_second = skin->m_second[i];
                }
            }
            skin->m_first.Clear();
            skin->m_second.Clear();
            reinterpret_cast<CUnk0x00517f80*>(&reinterpret_cast<CUnkTrianglePoints*>(m_triangles.Get())->m_skin)
                ->Unk0x00517f80(0);
        }
        else if (!m_forEachChunk) {
            MakeWhole();
        }
        else {
            int i;
            for (i = 0; i < m_count; i++) {
                int index = Wrap(i, m_count);
                int next = Wrap(i + 1, m_count);
                CShadowSkinTriangles* picked = new CShadowSkinTriangles(CUnkInPlace());
                picked->Unk0x004b2b90(p_points.Get(), m_chunks[index]->m_place, m_chunks[index]->m_direction,
                    m_chunks[next]->m_place, m_chunks[next]->m_direction);
                m_chunks[index]->m_first = picked;
            }
            for (i = 0; i < m_count; i++) {
                int index = Wrap(i, m_count);
                int next = Wrap(i + 1, m_count);
                CShadowSkinTriangles* rest = new CShadowSkinTriangles(CUnkInPlace());
                rest->Unk0x004b29f0(
                    m_chunks[next]->m_first.m_object, m_chunks[index]->m_first.m_object, m_chunks[index]->m_second.m_object);
                reinterpret_cast<CDaviRCPtr<CUnkReleasedInPlace>&>(m_chunks[next]->m_second) =
                    reinterpret_cast<CUnkReleasedInPlace*>(rest);
            }
        }
    }
}

// The convex hull of a shape, made by the physics engine, and the row in which the hulls are kept by size. The names are
// ours.

#include "davi_array_insert.h"
#include "davi_memory.h"
#include "davi_sorted_array.h"

struct CUnkHullPoint {
    CUnkHullPoint() {}
    CUnkHullPoint(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkHullPoint operator+(const CUnkHullPoint& p_other) const
    {
        return CUnkHullPoint(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkHullTurn {
    CUnkHullPoint Unk0x005b2e00(const CUnkHullPoint& p_point) const;

    float m_entry[3][3]; // 0x00
};

struct CUnkHullShapeData {
    char m_unk0x00[0x08];
    unsigned short m_count; // 0x08
    char m_unk0x0a[0x18 - 0x0a];
    float Radius() const { return m_radius; }

    float m_radius;          // 0x18
    CUnkHullPoint* m_points; // 0x1c
};

struct CUnkHullType {
    const char* m_name;
    const CUnkHullType* m_base;
};

class CUnkHullShape {
public:
    CUnkHullShape(unsigned short p_count, CUnkHullPoint* p_points, CUnkHullPoint* p_normals, void* p_colours,
                  void* p_texture, unsigned short p_triangles, unsigned short* p_corners); // 0x005ac830
    virtual void V00();
    virtual const CUnkHullType* GetType() const; // vtable+0x04

    bool IsKindOf(const void* p_type) const
    {
        for (const CUnkHullType* type = GetType(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }

    char m_unk0x04[0x60 - 0x04];
    CUnkHullTurn m_turn;   // 0x60
    CUnkHullPoint m_place; // 0x84
    char m_unk0x90[0xe8 - 0x90];
    CUnkHullShapeData* m_data; // 0xe8
    char m_unk0xec[0x100 - 0xec];
};

struct CUnkShapeType;
extern CUnkShapeType g_unk0x0065ca88; // the type of a shape, of shape_triangles.cpp
extern int g_unk0x0065d0b0;           // the type of a shape made of triangles, of kind_and_state_steps.cpp

static inline CUnkHullShape* CastHull(const void* p_type, CUnkHullShape* p_shape)
{
    return p_shape ? (p_shape->IsKindOf(p_type) ? p_shape : 0) : 0;
}

// A point of the physics engine, with a fourth number.
struct CUnkSolidPoint {
    CUnkSolidPoint() {}
    void Set(double p_x, double p_y, double p_z)
    {
        m_x = (float) p_x;
        m_y = (float) p_y;
        m_z = (float) p_z;
    }

    float m_x;
    float m_y;
    float m_z;
    float m_w;
};

void Unk0x0044b260(void* p_block);
void Unk0x0044b2a0(void* p_block); // leaf_methods_three.cpp

// The growing row of the physics engine.
class CUnkSolidPoints {
public:
    CUnkSolidPoints() : m_capacity(0), m_count(0), m_items(0) {}
    ~CUnkSolidPoints()
    {
        if (m_items != reinterpret_cast<CUnkSolidPoint**>(this + 1) && m_items) {
            Unk0x0044b260(m_items);
        }
    }

    void Unk0x0044b450();
    void Add(CUnkSolidPoint* p_point)
    {
        if (m_count >= m_capacity) {
            Unk0x0044b450();
        }
        m_items[m_count] = p_point;
        m_count++;
    }

    unsigned short m_capacity; // 0x00
    unsigned short m_count;    // 0x02
    CUnkSolidPoint** m_items;  // 0x04
};

// A side of a triangle, which knows the point it starts at.
struct CUnkSolidSide {
    unsigned int m_start : 16;
    unsigned int m_other : 16;
};

struct CUnkSolidTriangle {
    int m_unk0x00;
    CUnkSolidSide m_sides[3]; // 0x04
};

struct CUnkSolidPart {
    int m_points; // 0x00: from here to the points
    int m_unk0x04;
    int m_unk0x08;
    unsigned short m_triangles; // 0x0c
    unsigned short m_unk0x0e;

    CUnkSolidPoint* Points() { return reinterpret_cast<CUnkSolidPoint*>(reinterpret_cast<char*>(this) + m_points); }
    CUnkSolidTriangle* Triangles() { return reinterpret_cast<CUnkSolidTriangle*>(this + 1); }
};

struct CUnkSolidBranch {
    int m_unk0x00;
    int m_part; // 0x04: from here to the part

    CUnkSolidPart* Part()
    {
        if (m_part) {
            return reinterpret_cast<CUnkSolidPart*>(reinterpret_cast<char*>(this) + m_part);
        }
        return 0;
    }
};

struct CUnkSolid {
    char m_unk0x00[0x20];
    int m_root; // 0x20: from here to the first branch

    CUnkSolidBranch* Root() { return reinterpret_cast<CUnkSolidBranch*>(reinterpret_cast<char*>(this) + m_root); }
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x005ceec0
void* Unk0x005ceec0(void* p_points)
{
    return 0;
}

// STUB: KNIGHTRIDER 0x0044b260
void Unk0x0044b260(void* p_block)
{
}

// STUB: KNIGHTRIDER 0x005ac830
CUnkHullShape::CUnkHullShape(unsigned short p_count, CUnkHullPoint* p_points, CUnkHullPoint* p_normals, void* p_colours,
                             void* p_texture, unsigned short p_triangles, unsigned short* p_corners)
{
}
#pragma auto_inline(on)

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x006071b0
CUnkHullShape* Unk0x006071b0(CUnkHullShape* p_shape)
{
    CUnkSolidPoint* solidPoints = new CUnkSolidPoint[p_shape->m_data->m_count];
    CUnkSolidPoints row;
    CUnkHullPoint* from = p_shape->m_data->m_points;
    for (int i = 0; i < p_shape->m_data->m_count; i++) {
        row.Add(&solidPoints[i]);
        solidPoints[i].Set(from[i].m_x, from[i].m_y, from[i].m_z);
    }
    CUnkSolid* solid = static_cast<CUnkSolid*>(Unk0x005ceec0(&row));
    unsigned int t;
    CUnkSolidPart* part = solid->Root()->Part();
    unsigned short count = 0;
    unsigned short triangles = part->m_triangles;
    CUnkSolidPoint* solidPoint = part->Points();

    int s;
    for (t = 0; t < triangles; t++) {
        for (s = 0; s < 3; s++) {
            int start = part->Triangles()[t].m_sides[s].m_start;
            if (start > count) {
                count = start;
            }
        }
    }
    count++;

    CUnkHullPoint* points = new CUnkHullPoint[count];
    unsigned short* corners = new unsigned short[triangles * 3];
    for (t = 0; t < triangles; t++) {
        for (s = 0; s < 3; s++) {
            int start = part->Triangles()[t].m_sides[s].m_start;
            corners[t * 3 + s] = start;
            points[start] = CUnkHullPoint(solidPoint[start].m_x, solidPoint[start].m_y, solidPoint[start].m_z);
        }
    }
    Unk0x0044b2a0(solid);
    delete[] solidPoints;
    return new CUnkHullShape(count, points, 0, 0, 0, triangles, corners);
}
#pragma auto_inline(on)

template <class T>
inline T* AllocateRow(int& p_capacity)
{
    int size = p_capacity * sizeof(T);
    int given;
    T* items = (T*) DaviMemory::Get()->Allocate(size, &given);
    if (items && given != size) {
        p_capacity = (unsigned int) given / sizeof(T);
    }
    return items;
}

template <class T>
inline void FreeRow(T* p_items, int p_capacity)
{
    DaviMemory::Get()->Free(p_items, p_capacity * sizeof(T));
}

// The row of davi_array_insert.h, but this one takes its block from the pools, as in sorted_resources.cpp.
class CUnkPooledHulls : public CUnkInsertRow<CUnkHullShape*> {
public:
    typedef CUnkHullShape* Item;

    __forceinline void InsertPooled(Item* p_where, int p_count, const Item& p_item)
    {
        Item* end = m_items + m_count;
        if (m_count + p_count > m_capacity) {
            int capacity = RoomFor(p_count);
            Item* items = AllocateRow<Item>(capacity);
            Item* to = CopyRow(m_items, p_where, items);
            to = FillItems(p_item, p_count, to);
            CopyRow(p_where, end, to);
            DestroyItems(m_items, end);
            FreeRow(m_items, m_capacity);
            m_items = items;
            m_count += p_count;
            m_capacity = capacity;
        }
        else {
            int tail = end - p_where;
            if (tail < p_count) {
                CopyRow(p_where, end, p_where + p_count);
                FillItems(p_item, p_count - tail, end);
                AssignItems(p_item, tail, p_where);
                m_count += p_count;
            }
            else if (p_count > 0) {
                CopyRow(end - p_count, end, end);
                MoveItemsUp(p_where, end - p_count, end);
                AssignItems(p_item, p_count, p_where);
                m_count += p_count;
            }
        }
    }
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0060a320
template <>
void DaviArray<CUnkHullShape*>::Insert(CUnkHullShape** p_where, int p_count, CUnkHullShape* const& p_item)
{
    static_cast<CUnkPooledHulls*>(this)->InsertPooled(p_where, p_count, p_item);
}
#pragma auto_inline(on)

// As in davi_sorted_array.h, but the found mark is cleared after the last place is known. Found by trying.
template <>
inline int DaviSortedArray<CUnkHullShape*, float>::Search(const float& p_key, bool& p_found) const
{
    if (Count() == 0) {
        p_found = false;
        return 0;
    }
    int first = 0;
    int up = m_descending ? 1 : -1;
    int last = Count() - 1;
    p_found = false;
    int middle;
    int order;
    do {
        middle = (first + last) / 2;
        order = m_compare((*this)[middle], p_key);
        if (order == 0) {
            p_found = true;
        }
        else {
            order = order < 0 ? -1 : 1;
            if (order == up) {
                first = middle + 1;
            }
            else {
                last = middle - 1;
            }
        }
    } while (!p_found && first <= last);
    if (!p_found && order == up) {
        return middle + 1;
    }
    return middle;
}

// FUNCTION: KNIGHTRIDER 0x00607720
void Unk0x00607720(CUnkHullShape* p_shape, DaviSortedArray<CUnkHullShape*, float>& p_hulls)
{
    if (p_shape && p_shape->IsKindOf(&g_unk0x0065ca88)) {
        CUnkHullShape* shape = CastHull(&g_unk0x0065ca88, p_shape);
        CUnkHullPoint* points = shape->m_data->m_points;
        for (int i = 0; i < shape->m_data->m_count; i++) {
            points[i] = shape->m_place + shape->m_turn.Unk0x005b2e00(points[i]);
        }
        CUnkHullShape* hull = Unk0x006071b0(CastHull(&g_unk0x0065d0b0, p_shape));
        float radius = shape->m_data->Radius();
        CUnkHullShape* kept = hull; // this copy was found by trying: it puts the radius first
        p_hulls.Add(kept, radius);
    }
}

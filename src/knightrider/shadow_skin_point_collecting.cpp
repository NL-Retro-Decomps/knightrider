// Collects the corners of the triangles below a node, for its shadow. CShadowSkin is the game's name (from its RTTI); that
// this function belongs to it is STRONGLY SUPPORTED: the caller, 0x004b30b0, takes the object from a CDaviShadowSkinIterator
// (+0x14), and node_iterators.cpp puts a CShadowSkin there. The other names are ours.

#include "davi_array.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}
    CUnkTriple3 operator+(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkTurn {
    CUnkTriple3 Unk0x005b2e00(const CUnkTriple3& p_point) const; // turns a point

    float m_rows[9];
};

class CUnkSceneNode {
public:
    virtual ~CUnkSceneNode();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0x2c - 0x08];
    CUnkTurn m_turn;     // 0x2c
    CUnkTriple3 m_place; // 0x50
};

struct CUnkBlock12 {
    int m_unk0x00[3];
};

CUnkBlock12* Unk0x00490790(const CUnkBlock12* p_first, const CUnkBlock12* p_last, CUnkBlock12* p_to); // small_tables.cpp

// A growing row of points, of which the copying to a larger row is a call.
struct CUnkPointRow {
    int NextCapacity(int p_needed) const
    {
        int extra = p_needed - m_count;
        int capacity = m_count + (m_count > extra ? m_count : extra);
        const int limit = static_cast<int>(0x7fffffff / sizeof(CUnkTriple3));
        if (capacity > limit) {
            capacity = limit;
        }
        return capacity;
    }
    __forceinline void Reserve(int p_capacity)
    {
        CUnkTriple3* items = static_cast<CUnkTriple3*>(operator new(p_capacity * sizeof(CUnkTriple3)));
        Unk0x00490790(reinterpret_cast<CUnkBlock12*>(m_items), reinterpret_cast<CUnkBlock12*>(m_items + m_count),
            reinterpret_cast<CUnkBlock12*>(items));
        operator delete(m_items);
        m_items = items;
        m_capacity = p_capacity;
    }
    __forceinline void Add(const CUnkTriple3& p_item)
    {
        if (m_count + 1 > m_capacity) {
            Reserve(NextCapacity(m_count + 1));
        }
        new (m_items + m_count) CUnkTriple3(p_item);
        m_count++;
    }

    CUnkTriple3* m_items; // 0x00
    int m_count;          // 0x04
    int m_capacity;       // 0x08
};

// The triangles below a node, collected when they are asked for (named_tables.cpp, leaf_methods_three.cpp).
class CUnkNamedTables {
public:
    CUnkNamedTables(int p_owner); // 0x004c5280

    int m_owner;             // 0x00
    DaviString m_name;       // 0x04
    DaviArray<int> m_first;  // 0x08
    DaviArray<int> m_second; // 0x14
    bool m_dirty;            // 0x20
};

class CUnkLazyLists {
public:
    void* Unk0x004c5660();
};

class CShadowSkin {
public:
    void Unk0x004b2880(CDaviRCPtr<CUnkSceneNode> p_node);

    int m_unk0x00[2];
    CUnkPointRow m_points; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x004b2880
void CShadowSkin::Unk0x004b2880(CDaviRCPtr<CUnkSceneNode> p_node)
{
    CUnkNamedTables tables(reinterpret_cast<int>(p_node.Get()));
    const DaviArray<CUnkTriple3>& points =
        *static_cast<DaviArray<CUnkTriple3>*>(reinterpret_cast<CUnkLazyLists*>(&tables)->Unk0x004c5660());
    for (int i = 0; i < points.Count(); i++) {
        m_points.Add(p_node->m_turn.Unk0x005b2e00(points[i]) + p_node->m_place);
    }
}

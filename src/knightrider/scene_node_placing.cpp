// Working out where a node and all below it are in the world. The names are ours.

struct CUnkThree {
    CUnkThree(float p_a, float p_b, float p_c); // tiny_methods.cpp

    float m_a;
    float m_b;
    float m_c;
};

struct CUnkTriple3 {
    CUnkTriple3 Unk0x0047a1a0(const CUnkTriple3& p_other) const; // small_vectors.cpp: the sum

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkPoint3 {
    CUnkPoint3 Unk0x00402e80(const CUnkPoint3& p_other) const; // small_arrays.cpp: the difference

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkVector {
    CUnkVector() {}
    CUnkVector(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkVector operator+(const CUnkVector& p_other) const
    {
        return CUnkVector(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }
    CUnkVector operator-(const CUnkVector& p_other) const
    {
        return CUnkVector(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

// The sum again, made by the constructor of another class.
inline CUnkThree SumMade(const CUnkVector& p_first, const CUnkVector& p_second)
{
    return CUnkThree(p_first.m_x + p_second.m_x, p_first.m_y + p_second.m_y, p_first.m_z + p_second.m_z);
}

// A rotation of the engine.
struct CUnkTurn {
    CUnkTurn Unk0x005b2c70(const CUnkTurn& p_other) const;       // rotation_results.cpp: the product
    // Turns a point. Other files have one type for both points. Here the result is a CUnkTriple3 because it goes
    // straight to 0x0047a1a0, a method of that class; CUnkVector, the type of the places, is the same three numbers.
    CUnkTriple3 Unk0x005b2e00(const CUnkVector& p_point) const;

    float m_entry[3][3]; // 0x00
};

class CUnkRayRow {
public:
    CUnkRayRow(); // small_base_destructors.cpp: the constructor of a rotation, which the engine has

    CUnkTurn m_turn;
};

struct CUnkPlacing {
    CUnkTurn m_turn;    // 0x00
    CUnkVector m_place; // 0x24
    float m_scale;      // 0x30
};

// The same, for the node itself: the original calls the constructor of its rotation, and has none for that of a child.
struct CUnkNewPlacing {
    const CUnkPlacing& Placing() const { return reinterpret_cast<const CUnkPlacing&>(*this); }

    CUnkRayRow m_row;   // 0x00
    CUnkVector m_place; // 0x24
    float m_scale;      // 0x30
};

struct CUnkBall {
    CUnkVector m_middle; // 0x00
    float m_radius;      // 0x0c
};

struct CUnkRtti {
    const char* m_name;
    const CUnkRtti* m_base; // 0x04
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp

// A node of the scene; only a group has the children.
class CUnkPlacedNode {
public:
    virtual ~CUnkPlacedNode();
    virtual const CUnkRtti* GetRtti() const; // vtable+0x04

    bool IsKindOf(const void* p_rtti) const
    {
        for (const CUnkRtti* rtti = GetRtti(); rtti; rtti = rtti->m_base) {
            if (rtti == p_rtti) {
                return true;
            }
        }
        return false;
    }

    char m_unk0x04[0x18 - 0x04];
    CUnkPlacedNode* m_parent; // 0x18
    CUnkBall m_bound;         // 0x1c
    CUnkPlacing m_own;        // 0x2c
    CUnkPlacing m_world;      // 0x60
    char m_unk0x94[0xe4 - 0x94];
    CUnkPlacedNode** m_children; // 0xe4
    int m_unk0xe8;
    unsigned int m_childCount; // 0xec
};

static inline CUnkPlacedNode* CastGroup(CUnkPlacedNode* p_node)
{
    return p_node->IsKindOf(&g_unk0x0065cdb0) ? p_node : 0;
}

// The place of a node in the world is that of its parent with its own after it, always at a scale of one. Its bound moves
// along with it. The same is written out again for a child that is no group. LIKELY the original had one inline function
// for both; the compiler then called the sum and the difference for the node and put them in place for the child. The
// two separate blocks, and the order of the sums, were found by trying.
// FUNCTION: KNIGHTRIDER 0x00485c60
void Unk0x00485c60(CUnkPlacedNode* p_node, bool p_below)
{
    {
        CUnkVector& place = p_node->m_world.m_place;
        CUnkVector before = place;
        const CUnkPlacing& own = p_node->m_own;
        const CUnkPlacing& parent = p_node->m_parent->m_world;
        CUnkNewPlacing world;
        world.m_scale = 1.0f;
        world.m_row.m_turn = parent.m_turn.Unk0x005b2c70(own.m_turn);
        reinterpret_cast<CUnkTriple3&>(world.m_place) =
            reinterpret_cast<const CUnkTriple3&>(parent.m_place).Unk0x0047a1a0(parent.m_turn.Unk0x005b2e00(own.m_place));
        p_node->m_world = world.Placing();
        CUnkVector& middle = p_node->m_bound.m_middle;
        reinterpret_cast<CUnkPoint3&>(middle) =
            reinterpret_cast<const CUnkPoint3&>(static_cast<const CUnkThree&>(SumMade(place, middle)))
                .Unk0x00402e80(reinterpret_cast<const CUnkPoint3&>(before));
    }
    if (p_below) {
        for (unsigned int i = 0; i < p_node->m_childCount; i++) {
            CUnkPlacedNode* child = p_node->m_children[i];
            if (child) {
                CUnkPlacedNode* group = CastGroup(child);
                if (group) {
                    Unk0x00485c60(group, true);
                }
                else {
                    CUnkVector& place = child->m_world.m_place;
                    CUnkVector before = place;
                    const CUnkPlacing& parent = child->m_parent->m_world;
                    const CUnkPlacing& own = child->m_own;
                    CUnkPlacing world;
                    world.m_scale = 1.0f;
                    world.m_turn = parent.m_turn.Unk0x005b2c70(own.m_turn);
                    reinterpret_cast<CUnkTriple3&>(world.m_place) =
                        reinterpret_cast<const CUnkTriple3&>(parent.m_place)
                            .Unk0x0047a1a0(parent.m_turn.Unk0x005b2e00(own.m_place));
                    child->m_world = world;
                    child->m_bound.m_middle = place + child->m_bound.m_middle - before;
                }
            }
        }
    }
}

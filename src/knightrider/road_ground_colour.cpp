// Finding the ground below a place on the road, and its colour. All names are ours.

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkTriple3 operator-(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    void operator+=(const CUnkTriple3& p_other)
    {
        m_x += p_other.m_x;
        m_y += p_other.m_y;
        m_z += p_other.m_z;
    }
    float SquareOfLength() const { return m_x * m_x + m_y * m_y + m_z * m_z; }

    float m_x;
    float m_y;
    float m_z;
};

// The same with a constructor that is a call (tiny_methods.cpp).
struct CUnkThree {
    CUnkThree(float p_a, float p_b, float p_c);

    float m_a;
    float m_b;
    float m_c;
};

struct CUnkPlace3 {
    float x, y, z;
};

struct CUnkColour3 {
    float r, g, b;
};

// GLOBAL: KNIGHTRIDER 0x0065d090
CUnkColour3 g_unk0x0065d090;

struct CUnkGroundColour {
    CUnkGroundColour(float p_r, float p_g, float p_b, float p_a) : m_r(p_r), m_g(p_g), m_b(p_b), m_a(p_a) {}

    float m_r;
    float m_g;
    float m_b;
    float m_a;
};

// A corner whose place is relative to its part of the road (packed_vertex.cpp).
class CUnkPackedCorner {
public:
    CUnkPackedCorner(const CUnkPlace3& p_place, const CUnkColour3& p_colour);

    void GetColour(CUnkGroundColour* p_colour) const
    {
        p_colour->m_r = m_r * (1.0f / 255.0f);
        p_colour->m_g = m_g * (1.0f / 255.0f);
        p_colour->m_b = m_b * (1.0f / 255.0f);
    }
    void GetPlace(CUnkTriple3* p_place) const
    {
        p_place->m_x = m_x;
        p_place->m_y = m_y;
        p_place->m_z = m_z;
    }

    short m_x; // 0x00
    short m_y;
    short m_z;
    unsigned char m_r; // 0x06
    unsigned char m_g;
    unsigned char m_b;
    bool m_flag; // 0x09: what the caller gets with the colour
};

class CLeaf0x004af680 {
public:
    void Unk0x004af680(int* p_unk); // leaf_getters_100c.cpp: the place in whole numbers
};

int Unk0x004b3460(const float* p_point); // leaf_methods_eight.cpp: whether a corner can hold the place

class CUnk0x00482b70 {
public:
    bool Unk0x00482b70(const float* p_center, float p_radius); // small_methods2.cpp
};

inline int SumOfSquares(int p_a, int p_b, int p_c)
{
    return p_a * p_a + p_b * p_b + p_c * p_c;
}

struct CUnkGroundMesh {
    char m_unk0x00[0x08];
    unsigned short m_count; // 0x08
    char m_unk0x0a[0x1c - 0x0a];
    CUnkTriple3* m_places; // 0x1c
    int m_unk0x20;
    CUnkGroundColour* m_colours; // 0x24
};

struct CUnkGroundShape {
    char m_unk0x00[0xe8];
    CUnkGroundMesh* m_mesh; // 0xe8
};

struct CUnkGroundPiece {
    char m_unk0x00[0x0c];
    CUnkGroundShape* m_shape; // 0x0c
    CUnk0x00482b70 m_area;    // 0x10
};

struct CUnkPackedGround {
    char m_unk0x00[0x08];
    CUnkPackedCorner* m_corners; // 0x08
    int m_count;                 // 0x0c
};

struct CUnkRoadPart {
    char m_unk0x00[0x08];
    CUnkTriple3 m_place; // 0x08
    char m_unk0x14[0x28 - 0x14];
    CUnkGroundPiece** m_pieces; // 0x28
    int m_pieceCount;           // 0x2c
    char m_unk0x30[0x64 - 0x30];
    CUnkPackedGround* m_packed; // 0x64
};

struct CUnkFollowState {
    char m_unk0x00[0x08];
    int m_index; // 0x08
};

class CUnkRoadFollower {
public:
    int Unk0x004ae240(const CUnkTriple3& p_place, int p_index); // race_position_start.cpp
    int Unk0x004af260(const CUnkTriple3& p_place, CUnkGroundColour* p_colour, bool* p_flag, CUnkTriple3* p_ground,
        const CUnkFollowState* p_state);

    char m_unk0x00[0x08];
    CUnkRoadPart** m_parts; // 0x08
    int m_count;            // 0x0c
    char m_unk0x10[0x28 - 0x10];
    int m_version; // 0x28: LIKELY, up to -3 the corners are relative to their part
};

// Looks for the corner nearest to the place in the part of the road there and in the ones before and after it, and
// gives the index of the part. Without a corner the ground is 20 below the place, and grey.
// FUNCTION: KNIGHTRIDER 0x004af260
int CUnkRoadFollower::Unk0x004af260(const CUnkTriple3& p_place, CUnkGroundColour* p_colour, bool* p_flag,
    CUnkTriple3* p_ground, const CUnkFollowState* p_state)
{
    int index = p_state->m_index;
    index = Unk0x004ae240(p_place, index);
    CUnkGroundColour grey(0.6f, 0.6f, 0.6f, 1.0f);
    float nearest = 3.402823466e+38f;
    *p_ground = p_place;
    p_ground->m_z -= 20.0f;
    *p_colour = grey;
    *p_flag = false;
    for (int i = -1; i < 2; i++) {
        int at = (i + m_count * 10 + index) % m_count;
        CUnkRoadPart* part = m_parts[at];
        if (part->m_pieceCount) {
            for (int j = 0; j < part->m_pieceCount; j++) {
                CUnkGroundPiece* piece = part->m_pieces[j];
                if (piece->m_area.Unk0x00482b70(&p_place.m_x, 20.0f)) {
                    CUnkGroundShape* shape = part->m_pieces[j]->m_shape;
                    if (shape) {
                        CUnkGroundMesh* mesh = shape->m_mesh;
                        CUnkGroundColour* colours = mesh->m_colours;
                        if (colours) {
                            CUnkTriple3* places = mesh->m_places;
                            int count = mesh->m_count;
                            int found = -1;
                            for (int k = 0; k < count; k++) {
                                float distance = (places[k] - p_place).SquareOfLength();
                                if (distance < nearest) {
                                    nearest = distance;
                                    found = k;
                                }
                            }
                            if (found != -1) {
                                *p_colour = colours[found];
                                *p_flag = false;
                                *p_ground = places[found];
                            }
                        }
                    }
                }
            }
        }
        else {
            CUnkPackedGround* packed = part->m_packed;
            if (packed) {
                const CUnkTriple3& middle = m_parts[at]->m_place;
                CUnkThree place = reinterpret_cast<const CUnkThree&>(p_place);
                if (m_version <= -3) {
                    place = CUnkThree(place.m_a - middle.m_x, place.m_b - middle.m_y, place.m_c - middle.m_z);
                }
                // leaf_methods_eight.cpp gives all of eax, but the original only looks at the lowest byte of it here.
                if (reinterpret_cast<bool (*)(const float*)>(Unk0x004b3460)(&place.m_a)) {
                    CUnkPackedCorner corner(reinterpret_cast<const CUnkPlace3&>(place), g_unk0x0065d090);
                    int whole[3];
                    reinterpret_cast<CLeaf0x004af680*>(&corner)->Unk0x004af680(whole);
                    int found = -1;
                    int least = 0x3947b240; // 31000 squared
                    for (int k = 0; k < packed->m_count; k++) {
                        int distance = SumOfSquares(packed->m_corners[k].m_z - whole[2],
                            packed->m_corners[k].m_y - whole[1], packed->m_corners[k].m_x - whole[0]);
                        if (distance < least) {
                            least = distance;
                            found = k;
                        }
                    }
                    if (found != -1) {
                        float distance = least;
                        if (distance < nearest) {
                            packed->m_corners[found].GetColour(p_colour);
                            packed->m_corners[found].GetPlace(p_ground);
                            *p_flag = packed->m_corners[found].m_flag;
                            if (m_version <= -3) {
                                *p_ground += m_parts[at]->m_place;
                            }
                            nearest = distance;
                        }
                    }
                }
            }
        }
    }
    return index;
}

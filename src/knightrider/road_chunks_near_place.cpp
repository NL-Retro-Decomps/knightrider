// What of the road belongs to a place: the nodes of its roads, the triangles of the shadows of three chunks, and the chunks
// that are shown. CRoadNode, CDaviRaceChunkSystem and CShadowSkinTriangles are the game's names (from their RTTI), the
// others are ours.

#include <math.h>

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0
// These two only serve the match. Elsewhere the numbers at their addresses are literals (float_constants.cpp).
extern const float g_unk0x0060e3cc; // float_constants.cpp: 0.0
extern const float g_unk0x0060e45c; // float_constants.cpp: 0.5

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkTriple3 operator+(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }
    float Dot(const CUnkTriple3& p_other) const { return m_z * p_other.m_z + (m_x * p_other.m_x + m_y * p_other.m_y); }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

// Makes the direction level and its length one, or makes it zero, and gives the length that it had without the height.
inline float Level(CUnkTriple3& p_vector)
{
    float length = static_cast<float>(sqrt(p_vector.m_x * p_vector.m_x + p_vector.m_y * p_vector.m_y));
    if (length > 0.000001f) {
        float scale = g_unk0x0060e420 / length;
        p_vector.m_x *= scale;
        p_vector.m_y *= scale;
        p_vector.m_z = g_unk0x0060e3cc;
    }
    else {
        length = 0.0f;
        p_vector.m_x = 0.0f;
        p_vector.m_y = 0.0f;
        p_vector.m_z = g_unk0x0060e3cc;
    }
    return length;
}

struct CUnkSum3 {
    CUnkSum3& Unk0x00403510(const CUnkSum3& p_other); // tiny_methods.cpp: adds
};

struct CUnkDirection {
    float Unk0x00402ed0(); // leaf_methods_eight.cpp: makes the length one
};

class CUnk0x00482b70 {
public:
    bool Unk0x00482b70(const float* p_center, float p_radius); // small_methods2.cpp
};

class CLeaf0x004aeb10 {
public:
    int Unk0x004aeb10(int p_unk1, int p_unk2); // leaf_getters_100c.cpp: the sum, round the track
};

// A run of chunks, as in chunk_ranges.cpp. There the numbers are unsigned; the comparisons here are signed (0x004aea64).
struct CUnkChunkRange {
    int m_from;
    int m_to;
};

struct CUnkChunkRangeRow {
    CUnkChunkRange* m_items; // 0x00
    int m_count;             // 0x04
    int m_capacity;          // 0x08
};

class CRoadNode {
public:
    bool IsNear(const CUnkTriple3& p_place, float p_radius) { return m_area.Unk0x00482b70(&p_place.m_x, p_radius); }

    char m_unk0x00[0x08];
    void* m_node;          // 0x08
    void* m_shape;         // 0x0c: as in road_ground_colour.cpp
    CUnk0x00482b70 m_area; // 0x10
};

struct CUnkRoadRow {
    CRoadNode** m_items; // 0x00
    int m_count;         // 0x04
};

class CShadowSkinTriangles; // shadow_skin_triangle_picking.cpp
class CUnkTrianglePoints;   // the same file

// 0x004af700 sets 0x5c and 0x60. Where it makes the objects itself, they get the vtable of CShadowSkinTriangles
// (0x004afa06, 0x004afaa1), and 0x004b2b90 fills the first and 0x004b29f0 the second.
// leaf_methods_three.cpp and race_chunk_construction.cpp still have m_stepsBack for 0x40 and m_steps for 0x44. 0x004ae700
// shows that 0x40 is the one for a view along the road (0x004ae914).
struct CUnkRoadChunk {
    void Show()
    {
        if (m_hidden) {
            m_hidden = false;
            m_changed = true;
        }
    }
    // Gives one group of triangles, or both, and how many.
    int Give(bool p_both, void** p_to) const
    {
        p_to[0] = m_unk0x60;
        int count = 1;
        if (p_both) {
            p_to[1] = m_unk0x5c;
            count = 2;
        }
        return count;
    }

    char m_unk0x00[0x18];
    bool m_hidden;  // 0x18: as in chunk_system_drawing.cpp
    bool m_changed; // 0x19
    char m_unk0x1a[0x28 - 0x1a];
    CUnkRoadRow m_roads; // 0x28
    char m_unk0x30[0x40 - 0x30];
    int m_stepsAhead; // 0x40
    int m_stepsBack;  // 0x44
    char m_unk0x48[0x50 - 0x48];
    CUnkTriple3 m_direction;         // 0x50
    CShadowSkinTriangles* m_unk0x5c; // 0x5c
    CShadowSkinTriangles* m_unk0x60; // 0x60
};

// The name is that of race_position_start.cpp, but LIKELY this is the camera: the cameras of corona_showing.cpp and
// particle_system_drawing.cpp have their place and the way they look at the same offsets.
struct CUnkFollowedVehicle {
    char m_unk0x00[0x84];
    CUnkTriple3 m_place; // 0x84
    char m_unk0x90[0x130 - 0x90];
    CUnkTriple3 m_ahead; // 0x130
};

struct CUnkFollowState {
    char m_unk0x00[0x08];
    int m_index; // 0x08
};

struct CUnkFollowPart {
    char m_unk0x00[0x14];
    unsigned short m_flags; // 0x14
};

struct CUnkFollowRow {
    bool Contains(int p_index) const
    {
        for (int i = 0; i < m_ranges.m_count; i++) {
            if (m_ranges.m_items[i].m_from <= p_index && m_ranges.m_items[i].m_to >= p_index) {
                return true;
            }
        }
        return false;
    }

    CUnkFollowPart* m_part;     // 0x00
    CUnkChunkRangeRow m_ranges; // 0x04
};

struct CUnkFollowRows {
    CUnkFollowRow& operator[](int p_index) const { return m_items[p_index]; }

    CUnkFollowRow* m_items; // 0x00
    int m_count;            // 0x04
};

// Written with the comparisons the other way round than in CUnkFollowRow: found by trying, as the original has them.
struct CUnkRowObject {
    bool Contains(int p_index) const
    {
        for (int i = 0; i < m_ranges.m_count; i++) {
            if (p_index >= m_ranges.m_items[i].m_from && p_index <= m_ranges.m_items[i].m_to) {
                return true;
            }
        }
        return false;
    }

    char m_unk0x00[0x08];
    CUnkChunkRangeRow m_ranges; // 0x08
};

inline const int& Smaller(const int& p_a, const int& p_b)
{
    return p_b < p_a ? p_b : p_a;
}

// The chunks of the track, under the name that race_position_start.cpp has for them. STRONGLY SUPPORTED: this is the class
// that the RTTI calls CDaviRaceChunkSystem, as the members lie at the same offsets (chunk_system_end.cpp).
class CUnkRoadFollower {
public:
    int Unk0x004ae240(const CUnkTriple3& p_place, int p_index); // race_position_start.cpp: the chunk at a place
    void Unk0x004ae700(const CUnkFollowedVehicle* p_camera, CUnkFollowState* p_state);
    void Unk0x004af010(const CUnkTriple3& p_place, const CUnkTriple3& p_offset, float p_radius, unsigned int p_most,
        void** p_found, unsigned int* p_count, const CUnkFollowState* p_state);
    void Unk0x004af150(const CUnkTriple3& p_place, const CUnkTriple3& p_offset, float p_radius, unsigned int p_most,
        void** p_found, unsigned int* p_count, const CUnkFollowState* p_state);

    // The sum of the directions of a number of chunks, made one long.
    CUnkTriple3 Direction(int p_start, int p_most) const
    {
        int count = Smaller(Count(), p_most);
        CUnkTriple3 direction(0.0f, 0.0f, 0.0f);
        for (int i = 0; i < count; i++) {
            reinterpret_cast<CUnkSum3&>(direction).Unk0x00403510(reinterpret_cast<const CUnkSum3&>(
                m_chunks[reinterpret_cast<CLeaf0x004aeb10*>(const_cast<CUnkRoadFollower*>(this))
                    ->Unk0x004aeb10(p_start, i)]->m_direction));
        }
        reinterpret_cast<CUnkDirection&>(direction).Unk0x00402ed0();
        return direction;
    }
    int Count() const { return m_count; }
    // The number of a chunk a few steps further or back, round the track.
    int Around(int p_index, int p_steps) const { return (p_steps + m_count * 10 + p_index) % m_count; }
    static int Wrap(int p_index, int p_count) { return (p_index + p_count * 10) % p_count; }

    char m_unk0x00[0x08];
    CUnkRoadChunk** m_chunks; // 0x08
    int m_count;              // 0x0c
    int m_capacity;           // 0x10
    CUnkFollowRows m_rows;    // 0x14
    char m_unk0x1c[0x24 - 0x1c];
    CUnkTrianglePoints* m_triangles; // 0x24: 0x004af700 makes the shadow triangles from it
    char m_unk0x28[0x3c - 0x28];
    CUnkRowObject** m_held; // 0x3c
    int m_heldCount;        // 0x40
    char m_unk0x44[0x80 - 0x44];
    CUnkTriple3 m_unk0x80; // 0x80
    CUnkTriple3 m_unk0x8c; // 0x8c
    float m_unk0x98;       // 0x98
    int m_index;           // 0x9c
    int m_unk0xa0;         // 0xa0
    int m_last;            // 0xa4
    int m_ahead;           // 0xa8: these three are settings (race_chunk_viz_loading.cpp)
    int m_back;            // 0xac
    int m_opposite;        // 0xb0
    char m_unk0xb4[0xb7 - 0xb4];
    bool m_unk0xb7;                 // 0xb7: whether each chunk has shadow triangles of its own
    CShadowSkinTriangles* m_shadow; // 0xb8: those of the whole track; 0x004af700 makes it only when 0xb7 is off
};

// Shows the chunks round the camera, and what belongs to the chunk where it is. The chunk tells how many steps that is, one
// number for a view along the road and one for a view against it (0x004ae914). The way the camera looks, compared with the
// direction of the road (0x004ae8a5), tells how they are shared out: along the road they are ahead, against it behind, and
// in between on both sides. Ahead there are at most the number of the chunk (0x004ae9c8) and behind at most m_opposite; then
// each side gets at least m_back.
// Does not match yet: the camera and the index are in each other's registers, the original copies y of the second vector for
// its square (0x004ae84a), the inner product begins with the other y (0x004ae8a5), and the address of a row is added up the
// other way round (0x004aea54). Making that length and the inner product in steps, as chunk_system_sun.cpp does, did not
// help, and neither did a DaviArray for m_rows.
// FUNCTION: KNIGHTRIDER 0x004ae700
void CUnkRoadFollower::Unk0x004ae700(const CUnkFollowedVehicle* p_camera, CUnkFollowState* p_state)
{
    int index = p_state->m_index;
    index = Unk0x004ae240(p_camera->m_place, index);
    m_index = index;
    p_state->m_index = index;
    m_unk0x80 = p_camera->m_ahead;

    m_unk0x8c = Direction(m_index, 5);

    CUnkTriple3 road = m_unk0x8c;
    Level(road);
    CUnkTriple3 view = m_unk0x80;
    Level(view);
    m_unk0x98 = road.Dot(view);
    if (m_unk0x98 > 0.707f) {
        m_unk0x98 = 1.0f;
    }
    if (m_unk0x98 < -0.707f) {
        m_unk0x98 = -1.0f;
    }
    int most = m_unk0x98 > 0.0f ? m_chunks[m_index]->m_stepsAhead : m_chunks[m_index]->m_stepsBack;
    // Found by trying: with the same 0.5 twice the compiler adds one first and then halves, unlike the original
    // (0x004ae936). With the two limits written out it multiplies for `back` in the order of the original (0x004ae9bf).
    float part = m_unk0x98 * 0.5f + g_unk0x0060e45c;
    if (part < 0.0f) {
        part = 0.0f;
    }
    else if (part > g_unk0x0060e420) {
        part = 1.0f;
    }
    float rest = g_unk0x0060e420 - part;
    if (rest < 0.0f) {
        rest = 0.0f;
    }
    else if (rest > g_unk0x0060e420) {
        rest = g_unk0x0060e420;
    }
    int ahead = static_cast<int>(most * part);
    int back = static_cast<int>(most * rest);
    if (ahead > most) {
        ahead = most;
    }
    if (back > m_opposite) {
        back = m_opposite;
    }
    if (back < m_back) {
        back = m_back;
    }
    if (ahead < m_back) {
        ahead = m_back;
    }
    int whole = m_count * 10;
    m_unk0xa0 = m_index - back;
    m_last = m_index + ahead - 1;
    int i;
    for (i = m_index - back; i < m_index + ahead; i++) {
        m_chunks[(i + whole) % m_count]->Show();
    }
    for (i = 0; i < m_rows.m_count; i++) {
        if (m_rows[i].Contains(m_index)) {
            m_rows[i].m_part->m_flags &= 0xfffe;
        }
    }
    for (i = 0; i < m_heldCount; i++) {
        CUnkRowObject* const object = m_held[i];
        if (object->Contains(m_index)) {
            for (int j = 0; j < object->m_ranges.m_count; j++) {
                CUnkChunkRange range = object->m_ranges.m_items[j];
                for (int k = range.m_from; k <= range.m_to; k++) {
                    m_chunks[k]->Show();
                }
            }
        }
    }
}

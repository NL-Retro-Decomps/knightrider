// Tells the voice of a sound where the sound is and how it moves, as the ear hears it. CSndSource3d and CVoice3d are the
// game's names (from its RTTI); members, functions and the other names are ours.

class CLeaf0x004023f0 {
public:
    float Unk0x004023f0(); // leaf_getters_100c.cpp: the length
};

struct CUnkPoint3 {
    CUnkPoint3 Unk0x004034c0(float p_divisor) const; // small_arrays.cpp: divides by a number

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

// Three numbers, with the constructor that the original calls (tiny_methods.cpp).
struct CUnkThree {
    CUnkThree(float p_a, float p_b, float p_c); // 0x0041fcd0

    float m_a; // 0x00
    float m_b; // 0x04
    float m_c; // 0x08
};

struct CUnkTriple3 {
    CUnkTriple3 Unk0x0047a1a0(const CUnkTriple3& p_other) const; // small_vectors.cpp: the sum

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkVector {
    CUnkVector() {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

// A direction at right angles to both, or zero.
inline CUnkVector UnitCross(const CUnkVector& p_a, const CUnkVector& p_b)
{
    CUnkPoint3 cross;
    cross.m_x = p_b.m_z * p_a.m_y - p_b.m_y * p_a.m_z;
    cross.m_y = p_a.m_z * p_b.m_x - p_a.m_x * p_b.m_z;
    cross.m_z = p_a.m_x * p_b.m_y - p_a.m_y * p_b.m_x;
    float length = reinterpret_cast<CLeaf0x004023f0&>(cross).Unk0x004023f0();
    if (length > 0.000001f) {
        return reinterpret_cast<const CUnkVector&>(cross.Unk0x004034c0(length));
    }
    return reinterpret_cast<const CUnkVector&>(CUnkThree(0.0f, 0.0f, 0.0f));
}

struct CUnkTurn {
    CUnkTurn() {}
    CUnkTurn Unk0x005b3070() const; // rotation_results.cpp: the other way round

    // __forceinline only for the match.
    __forceinline void SetColumn(int p_column, const CUnkVector& p_values)
    {
        m_entry[0][p_column] = p_values.m_x;
        m_entry[1][p_column] = p_values.m_y;
        m_entry[2][p_column] = p_values.m_z;
    }
    __forceinline void Set(const CUnkVector& p_front, const CUnkVector& p_up)
    {
        CUnkVector side = UnitCross(p_front, p_up);
        SetColumn(0, side);
        SetColumn(1, p_up);
        SetColumn(2, p_front);
    }

    float m_entry[3][3]; // 0x00
};

CUnkVector operator*(const CUnkVector& p_vector, const CUnkTurn& p_turn); // 0x005b2e80, the engine's

// A point as somebody sees it who stands at a place and is turned.
inline CUnkVector SeenFrom(const CUnkVector& p_point, const CUnkVector& p_place, const CUnkTurn& p_turn)
{
    CUnkVector way = reinterpret_cast<const CUnkVector&>(
        CUnkThree(p_point.m_x - p_place.m_x, p_point.m_y - p_place.m_y, p_point.m_z - p_place.m_z));
    return way * p_turn.Unk0x005b3070();
}

// Which of the frames of the sound system: the first is the ear's. LIKELY, from how the two below use it.
class CUnk0x004cbf90 {
public:
    CUnk0x004cbf90(void* p_value); // table_lookups.cpp

    void* m_unk0x00;
};

struct CUnkVector3;

// Here two files have another name for three numbers.
#define AS_VECTOR3(vector) (reinterpret_cast<CUnkVector3*>(&(vector)))


class CUnkFrames {
public:
    void Unk0x004d2ae0(CUnkVector3* p_fourth, CUnkVector3* p_first, CUnkVector3* p_second, CUnkVector3* p_third,
        CUnk0x004cbf90 p_index); // small_lists.cpp
};

class CUnk0x004d2870 : public CUnkFrames {
public:
    char m_unk0x00[0x38];
    bool m_enabled; // 0x38
};

extern CUnk0x004d2870* g_unk0x0065b5f4;
CUnk0x004d2870* Unk0x004d3fa0(); // small_calls.cpp: gives the same object

struct CUnkTriple;
struct CUnkFloatTriple;

class CVoice3d {
public:
    void Unk0x004d85e0(const CUnkTriple& p_value);      // voice_controls.cpp
    void Unk0x004d8620(const CUnkFloatTriple& p_place); // voice_controls.cpp
};

class CSndSource3d {
public:
    void Unk0x004d3c50();
    void Unk0x004d3fb0();

    char m_unk0x00[0x48];
    CVoice3d* m_voice;  // 0x48
    CUnkVector m_place; // 0x4c
    char m_unk0x58[0x70 - 0x58];
    CUnkVector m_motion;    // 0x70
    CUnk0x004cbf90 m_frame; // 0x7c
};

// FUNCTION: KNIGHTRIDER 0x004d3c50
void CSndSource3d::Unk0x004d3c50()
{
    if (g_unk0x0065b5f4->m_enabled && m_voice) {
        CUnkVector result;
        if (m_frame.m_unk0x00) {
            CUnkVector place;
            CUnkVector front;
            CUnkVector up;
            CUnkVector motion;
            g_unk0x0065b5f4->Unk0x004d2ae0(AS_VECTOR3(place), AS_VECTOR3(front), AS_VECTOR3(up), AS_VECTOR3(motion), m_frame);
            CUnkVector earPlace;
            CUnkVector earFront;
            CUnkVector earUp;
            CUnkVector earMotion;
            Unk0x004d3fa0()->Unk0x004d2ae0(
                AS_VECTOR3(earPlace), AS_VECTOR3(earFront), AS_VECTOR3(earUp), AS_VECTOR3(earMotion), 0);
            CUnkTurn earTurn;
            earTurn.Set(earFront, earUp);
            CUnkTurn turn;
            turn.Set(front, up);
            CUnkVector own = SeenFrom(m_place, place, turn);
            result = reinterpret_cast<const CUnkVector&>(reinterpret_cast<const CUnkTriple3&>(own * earTurn)
                .Unk0x0047a1a0(reinterpret_cast<const CUnkTriple3&>(earPlace)));
        }
        else {
            result = m_place;
        }
        m_voice->Unk0x004d85e0(reinterpret_cast<const CUnkTriple&>(result));
    }
}

// FUNCTION: KNIGHTRIDER 0x004d3fb0
void CSndSource3d::Unk0x004d3fb0()
{
    if (g_unk0x0065b5f4->m_enabled && m_voice) {
        CUnkVector result;
        if (m_frame.m_unk0x00) {
            CUnkVector place;
            CUnkVector front;
            CUnkVector up;
            CUnkVector motion;
            g_unk0x0065b5f4->Unk0x004d2ae0(AS_VECTOR3(place), AS_VECTOR3(front), AS_VECTOR3(up), AS_VECTOR3(motion), m_frame);
            CUnkVector earPlace;
            CUnkVector earFront;
            CUnkVector earUp;
            CUnkVector earMotion;
            Unk0x004d3fa0()->Unk0x004d2ae0(
                AS_VECTOR3(earPlace), AS_VECTOR3(earFront), AS_VECTOR3(earUp), AS_VECTOR3(earMotion), 0);
            CUnkTurn earTurn;
            earTurn.Set(earFront, earUp);
            CUnkTurn turn;
            turn.Set(front, up);
            CUnkVector own = SeenFrom(m_motion, motion, turn);
            result = reinterpret_cast<const CUnkVector&>(reinterpret_cast<const CUnkTriple3&>(own * earTurn)
                .Unk0x0047a1a0(reinterpret_cast<const CUnkTriple3&>(earMotion)));
        }
        else {
            result = m_motion;
        }
        m_voice->Unk0x004d8620(reinterpret_cast<const CUnkFloatTriple&>(result));
    }
}

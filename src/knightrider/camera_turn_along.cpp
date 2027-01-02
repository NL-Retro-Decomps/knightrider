// The turn of a camera that looks along a direction. The class names are the game's (from its RTTI); the names of the
// functions and members are ours.

#include "camera_property_static_base.h"

#include <math.h>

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

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    // The length put in place. The result as a double: found by trying.
    double LengthHere() const { return sqrt(m_x * m_x + m_y * m_y + m_z * m_z); }
    float Length() { return reinterpret_cast<CLeaf0x004023f0*>(this)->Unk0x004023f0(); }
    void Normalise()
    {
        double z = m_z;
        double y = m_y;
        float length = static_cast<float>(sqrt(m_x * m_x + (y * y + z * z)));
        if (length > 0.000001f) {
            float scale = 1.0f / length;
            m_x *= scale;
            m_y *= scale;
            m_z *= scale;
        }
        else {
            m_x = 0.0f;
            m_y = 0.0f;
            m_z = 0.0f;
        }
    }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

// The same three numbers, with the constructor that the original calls (tiny_methods.cpp).
struct CUnkThree : public CUnkTriple3 {
    CUnkThree(float p_a, float p_b, float p_c); // 0x0041fcd0
};

struct CUnkColumn;

class CUnkColumnMatrix {
public:
    void Unk0x0041eb40(unsigned int p_column, const CUnkColumn& p_in); // matrix_columns.cpp
};

struct CUnkTurn {
    CUnkTurn() {}
    void SetColumn(int p_column, const CUnkTriple3& p_values)
    {
        m_entry[0][p_column] = p_values.m_x;
        m_entry[1][p_column] = p_values.m_y;
        m_entry[2][p_column] = p_values.m_z;
    }

    float m_entry[3][3]; // 0x00
};

inline CUnkTriple3 Divide(const CUnkTriple3& p_vector, float p_divisor)
{
    return reinterpret_cast<const CUnkTriple3&>(
        reinterpret_cast<const CUnkPoint3&>(p_vector).Unk0x004034c0(p_divisor));
}

// The direction at right angles to both, or zero when they lie along one line. In the original LIKELY one function: the
// three differ only in what the compiler put in place. The copies here only serve the match: in the first the length is
// in place, in the second it is a call, and in the third the constructor 0x0041fcd0 is a call too.
inline CUnkTriple3 UnitCrossFirst(const CUnkTriple3& p_a, const CUnkTriple3& p_b)
{
    // Member by member, not with the constructor: only then the squares are added in the order of the original.
    CUnkTriple3 cross;
    cross.m_x = p_a.m_y * p_b.m_z - p_a.m_z * p_b.m_y;
    cross.m_y = p_a.m_z * p_b.m_x - p_a.m_x * p_b.m_z;
    cross.m_z = p_a.m_x * p_b.m_y - p_a.m_y * p_b.m_x;
    float length = cross.LengthHere();
    if (length > 0.000001f) {
        return Divide(cross, length);
    }
    return CUnkThree(0.0f, 0.0f, 0.0f);
}

inline CUnkTriple3 UnitCrossSecond(const CUnkTriple3& p_a, const CUnkTriple3& p_b)
{
    CUnkTriple3 cross(p_a.m_y * p_b.m_z - p_a.m_z * p_b.m_y, p_a.m_z * p_b.m_x - p_a.m_x * p_b.m_z,
        p_a.m_x * p_b.m_y - p_a.m_y * p_b.m_x);
    float length = cross.Length();
    if (length > 0.000001f) {
        return Divide(cross, length);
    }
    return CUnkThree(0.0f, 0.0f, 0.0f);
}

inline CUnkTriple3 UnitCrossThird(const CUnkTriple3& p_a, const CUnkTriple3& p_b)
{
    CUnkThree cross(p_a.m_y * p_b.m_z - p_a.m_z * p_b.m_y, p_a.m_z * p_b.m_x - p_a.m_x * p_b.m_z,
        p_a.m_x * p_b.m_y - p_a.m_y * p_b.m_x);
    float length = cross.Length();
    if (length > 0.000001f) {
        return Divide(cross, length);
    }
    return CUnkThree(0.0f, 0.0f, 0.0f);
}

// As UnitCrossSecond, but with the zeros put in place.
inline CUnkTriple3 UnitCrossHere(const CUnkTriple3& p_a, const CUnkTriple3& p_b)
{
    CUnkTriple3 cross(p_a.m_y * p_b.m_z - p_a.m_z * p_b.m_y, p_a.m_z * p_b.m_x - p_a.m_x * p_b.m_z,
        p_a.m_x * p_b.m_y - p_a.m_y * p_b.m_x);
    float length = cross.Length();
    if (length > 0.000001f) {
        return Divide(cross, length);
    }
    return CUnkTriple3(0.0f, 0.0f, 0.0f);
}

// That 0x0041e890 belongs to this class is LIKELY: 0x0041eda0 of this class (camera_follow_placing.cpp), and 0x00401c70 and
// 0x00402980 of the class CAppCameraPropertyFollowVehicle derived from it, call it with their own this.
class CDaviCameraPropertyDynamicFollowOutside {
public:
    CUnkTurn Unk0x0041e890(const CUnkTriple3& p_direction);
    CUnkTurn Unk0x0041eb80(const CUnkTriple3& p_direction);
};

// A turn with the direction as its second column, and the other two at right angles to it and to the upward direction.
// Does not match yet: the original keeps y of the first cross product on the floating-point stack for the length (fst at
// 0x0041e92b), here it is stored and read again. Worse: y or y and z in variables of their own, and the constructor.
// FUNCTION: KNIGHTRIDER 0x0041e890
CUnkTurn CDaviCameraPropertyDynamicFollowOutside::Unk0x0041e890(const CUnkTriple3& p_direction)
{
    CUnkTriple3 up(0.0f, 0.0f, 1.0f);
    if (fabs(p_direction.m_x) < 0.000001f && fabs(p_direction.m_y) < 0.000001f) {
        up = CUnkTriple3(-p_direction.m_z, 0.0f, 0.0f);
    }
    CUnkTurn turn;
    turn.SetColumn(0, UnitCrossFirst(p_direction, up));
    turn.SetColumn(1, p_direction);
    reinterpret_cast<CUnkColumnMatrix&>(turn).Unk0x0041eb40(2, reinterpret_cast<const CUnkColumn&>(
        static_cast<const CUnkTriple3&>(UnitCrossThird(UnitCrossSecond(p_direction, up), p_direction))));
    return turn;
}

// A turn with the direction as its first column. The third is at right angles to it and to the upward direction, the second
// to both.
// FUNCTION: KNIGHTRIDER 0x0041eb80
CUnkTurn CDaviCameraPropertyDynamicFollowOutside::Unk0x0041eb80(const CUnkTriple3& p_direction)
{
    CUnkTriple3 direction = p_direction;
    direction.Normalise();
    CUnkTriple3 side = UnitCrossHere(direction, CUnkTriple3(0.0f, 0.0f, 1.0f));
    CUnkTriple3 up = UnitCrossSecond(side, direction);
    CUnkTurn turn;
    turn.SetColumn(0, direction);
    turn.SetColumn(1, up);
    turn.SetColumn(2, side);
    return turn;
}

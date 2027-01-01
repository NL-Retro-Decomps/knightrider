// Giving the texture effect of a scene the picture and the direction of a surrounding. CEnvMapModifier and NiTextureEffect
// are the game's names (from its RTTI and the names of its loaders), the others are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#include <math.h>

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

class CLeaf0x004023f0 {
public:
    float Unk0x004023f0(); // leaf_getters_100c.cpp: the length
};

// Three numbers, with the constructor that the original calls (tiny_methods.cpp).
struct CUnkThree {
    CUnkThree(float p_a, float p_b, float p_c); // 0x0041fcd0

    float m_a; // 0x00
    float m_b; // 0x04
    float m_c; // 0x08
};

struct CUnkPoint3 {
    CUnkPoint3() {}
    CUnkPoint3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkPoint3 operator*(float p_scale) const { return CUnkPoint3(m_x * p_scale, m_y * p_scale, m_z * p_scale); }
    bool operator==(const CUnkPoint3& p_other) const
    {
        return m_x == p_other.m_x && m_y == p_other.m_y && m_z == p_other.m_z;
    }

    CUnkPoint3 Unk0x004034c0(float p_divisor) const; // small_arrays.cpp: divides by a number
    CUnkPoint3 Unk0x0048f7c0(const CUnkPoint3& p_other) const;

    // By value and in steps: found by searching.
    float Dot(const CUnkPoint3 p_other) const
    {
        float sum = m_z * p_other.m_z;
        sum += m_x * p_other.m_x;
        sum += m_y * p_other.m_y;
        return sum;
    }
    float Length() { return reinterpret_cast<CLeaf0x004023f0*>(this)->Unk0x004023f0(); }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

// CONFIRMED: the engine's unit vectors, which 0x0058f160, 0x0058f180 and 0x0058f1a0 fill. 0x0048f290 takes the one that
// lies the furthest from a direction.
// GLOBAL: KNIGHTRIDER 0x0065c930
CUnkPoint3 g_unk0x0065c930; // along x
// GLOBAL: KNIGHTRIDER 0x0065ce50
CUnkPoint3 g_unk0x0065ce50; // along z

struct CUnkTrailPoint;
extern CUnkTrailPoint g_unk0x0065cb00; // along y, of sibling_shapes.cpp

// A direction that is at right angles to both, or zero when they lie along one line.
// Does not match yet: for the length the original adds y * y + z * z + x * x, with y loaded once and copied on the
// stack of the processor (0x0048f7f3). This adds z, x and y, and reads y from memory twice.
// FUNCTION: KNIGHTRIDER 0x0048f7c0
CUnkPoint3 CUnkPoint3::Unk0x0048f7c0(const CUnkPoint3& p_other) const
{
    CUnkPoint3 cross(m_y * p_other.m_z - m_z * p_other.m_y, m_z * p_other.m_x - m_x * p_other.m_z,
        m_x * p_other.m_y - m_y * p_other.m_x);
    float length = (float) sqrt(cross.Dot(cross));
    if (length > 0.000001f) {
        return cross * (g_unk0x0060e420 / length);
    }
    return CUnkPoint3(0.0f, 0.0f, 0.0f);
}

struct CUnkTurn {
    CUnkTurn() {}
    // __forceinline only for the match.
    __forceinline void SetColumn(int p_column, const CUnkPoint3& p_values)
    {
        m_entry[0][p_column] = p_values.m_x;
        m_entry[1][p_column] = p_values.m_y;
        m_entry[2][p_column] = p_values.m_z;
    }
    void GetColumn(int p_column, CUnkPoint3& p_values) const
    {
        p_values.m_x = m_entry[0][p_column];
        p_values.m_y = m_entry[1][p_column];
        p_values.m_z = m_entry[2][p_column];
    }
    CUnkTurn Unk0x005b2c70(const CUnkTurn& p_other) const; // rotation_results.cpp: one turn after the other
    void Unk0x005b2b60(float p_angle);                     // rotation_results.cpp: a turn about an axis

    float m_entry[3][3]; // 0x00
};

struct CUnkAboveTurn {
    void Unk0x005b2ba0(float p_angle); // upright_placing.cpp: a turn about another axis
};

// As 0x0048f7c0, but with calls.
inline CUnkPoint3 UnitCross(const CUnkPoint3& p_first, const CUnkPoint3& p_second)
{
    CUnkThree cross(p_first.m_y * p_second.m_z - p_first.m_z * p_second.m_y,
        p_first.m_z * p_second.m_x - p_first.m_x * p_second.m_z,
        p_first.m_x * p_second.m_y - p_first.m_y * p_second.m_x);
    float length = reinterpret_cast<CUnkPoint3&>(cross).Length();
    if (length > 0.000001f) {
        return reinterpret_cast<CUnkPoint3&>(cross).Unk0x004034c0(length);
    }
    return reinterpret_cast<const CUnkPoint3&>(CUnkThree(0.0f, 0.0f, 0.0f));
}

// A direction at right angles to another one, taken with the unit vector that is the furthest from it.
inline CUnkPoint3 Across(const CUnkPoint3& p_way)
{
    if (fabs(p_way.m_x) < fabs(p_way.m_y)) {
        if (fabs(p_way.m_z) < fabs(p_way.m_x)) {
            return p_way.Unk0x0048f7c0(g_unk0x0065ce50);
        }
        return p_way.Unk0x0048f7c0(g_unk0x0065c930);
    }
    if (fabs(p_way.m_z) < fabs(p_way.m_y)) {
        return p_way.Unk0x0048f7c0(g_unk0x0065ce50);
    }
    return p_way.Unk0x0048f7c0(reinterpret_cast<const CUnkPoint3&>(g_unk0x0065cb00));
}

// As in vehicle_lighting_sun.cpp, where reading y and z first was found by searching.
inline void Normalize(CUnkPoint3& p_way)
{
    float length = p_way.Length();
    if (length > 0.000001f) {
        float scale = g_unk0x0060e420 / length;
        p_way.m_x *= scale;
        float y = p_way.m_y;
        p_way.m_y = y * scale;
        float z = p_way.m_z;
        p_way.m_z = z * scale;
    }
    else {
        p_way.m_x = 0.0f;
        p_way.m_y = 0.0f;
        p_way.m_z = 0.0f;
    }
}

// The parts of a path, each in memory of its own. The engine's.
class CUnkSplitPath {
public:
    CUnkSplitPath(const char* p_path); // 0x005692d0
    ~CUnkSplitPath();                  // 0x00569360

    char* m_folder;    // 0x00
    char* m_drive;     // 0x04
    char* m_extension; // 0x08
    char* m_name;      // 0x0c
    char* m_all;       // 0x10
};

// Here so that 0x0048f290 calls two different functions: without a definition both link to one address.
#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x005692d0
// CUnkSplitPath::CUnkSplitPath
CUnkSplitPath::CUnkSplitPath(const char* p_path)
{
}

// LIBRARY: KNIGHTRIDER 0x00569360
// CUnkSplitPath::~CUnkSplitPath
CUnkSplitPath::~CUnkSplitPath()
{
}
#pragma auto_inline(on)

struct CUnkWalked;

class CUnkWalker {
public:
    bool Unk0x0043abd0(const CUnkWalked* p_sought); // tiny_calls.cpp: is it of the kind
};

struct CUnkEffectPicture {
    char m_unk0x00[0x30];
    const char* m_fileName; // 0x30
};

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: releases
};

class CUnkDetachedPointer {
public:
    ~CUnkDetachedPointer()
    {
        if (m_object) {
            m_object->Unk0x00403d90();
        }
    }

    CUnkOwnCounted* m_object; // 0x00
};

class NiTextureEffect;

class CUnkEffectParent {
public:
    virtual void v00(), v04(), v08(), v0c(), v10(), v14(), v18(), v1c(), v20(), v24(), v28(), v2c(), v30(), v34();
    virtual void v38(), v3c(), v40(), v44(), v48(), v4c(), v50(), v54(), v58(), v5c(), v60(), v64(), v68(), v6c();
    virtual void v70(), v74(), v78(), v7c(), v80(), v84(), v88(), v8c(), v90(), v94(), v98(), v9c();
    virtual CUnkDetachedPointer Detach(NiTextureEffect* p_child); // vtable+0xa0
};

class CUnkPlain;

class CUnk0x00517f80 {
public:
    void Unk0x00517f80(CUnkPlain* p_value); // leaf_methods_assignments.cpp: takes another object

    CUnkEffectPicture* m_object; // 0x00
};

class NiTextureEffect {
public:
    virtual void v00(), v04(), v08(), v0c(), v10(), v14(), v18(), v1c(), v20(), v24(), v28(), v2c(), v30(), v34();
    virtual void v38(), v3c(), v40(), v44(), v48(), v4c(), v50(), v54(), v58(), v5c();
    virtual void Update(float p_time, bool p_all); // vtable+0x60

    void Detach()
    {
        if (m_parent) {
            m_parent->Detach(this);
        }
    }

    char m_unk0x04[0x18 - 0x04];
    CUnkEffectParent* m_parent; // 0x18
    char m_unk0x1c[0x2c - 0x1c];
    CUnkTurn m_turn; // 0x2c
    char m_unk0x50[0x15c - 0x50];
    CUnk0x00517f80 m_picture; // 0x15c
    char m_unk0x160[0x198 - 0x160];
    int m_level;    // 0x198
    int m_unk0x19c; // 0x19c
};

struct CUnkTurnedNode {
    char m_unk0x00[0x2c];
    CUnkTurn m_turn; // 0x2c
};

class CUnkWordCondition {
public:
    bool Unk0x004e0130(const DaviString& p_text) const; // word_condition.cpp: does the text fit

    DaviString m_word; // 0x00
    int m_kind;        // 0x04
    bool m_exact;      // 0x08
};

struct CUnkEnvironmentPicture {
    char m_unk0x00[0x24];
    bool m_unk0x24; // 0x24
};

// member_destructors_two.cpp has the constructor, with another description: 0x18 is an int there, but 0x0048f290 loads
// a float (0x0048f68a), and 0x08 is a CUnkOpenedText, but 0x0048f290 calls 0x004e0130 of CUnkWordCondition on it.
class CEnvMapModifier : public CDaviRC {
public:
    int Unk0x0048f290(NiTextureEffect* p_effect, CUnkTurnedNode* p_node);

    CUnkWordCondition m_names;         // 0x08
    CUnkEnvironmentPicture* m_picture; // 0x14
    float m_strength;                  // 0x18
    bool m_follows;                    // 0x1c
    bool m_unk0x1d;                    // 0x1d
};

extern int g_unk0x0065d060; // scene_texture_counting.cpp: the type of NiSourceTexture

inline CUnkEffectPicture* Cast(const void* p_type, CUnkEffectPicture* p_object)
{
    return p_object ? (reinterpret_cast<CUnkWalker*>(p_object)->Unk0x0043abd0(static_cast<const CUnkWalked*>(p_type))
                              ? p_object
                              : 0)
                    : 0;
}

inline float Limited(float p_value, float p_low, float p_high)
{
    return p_low <= p_value ? (p_high < p_value ? p_high : p_value) : p_low;
}

// When the name of the picture of the effect fits the condition, the effect gets the picture of this modifier. It gets
// the strength only when m_unk0x1d is false; otherwise 0x19c of the effect becomes 1.
// The new turn is made from the first column of the turn of the node, which ends up in it as the second column, with
// the opposite sign and a length of 1. The effect gets it when m_follows is true, or, turned by -90 degrees twice, when
// 0x24 of the picture is false; otherwise its turn stays as it is.
// CONFIRMED: p_effect is a NiTextureEffect. The list of the caller is filled by 0x00503cd0 with objects of the type
// 0x0065cea0, which has that name (0x0059de60).
// Does not match yet: only the order in which the nine numbers of the turn are stored, mixed with the load of the name.
// Other orders in SetColumn, and a constructor or one function for all nine, came no closer.
// FUNCTION: KNIGHTRIDER 0x0048f290
int CEnvMapModifier::Unk0x0048f290(NiTextureEffect* p_effect, CUnkTurnedNode* p_node)
{
    int changed = 0;
    CUnkEffectPicture* picture = Cast(&g_unk0x0065d060, p_effect->m_picture.m_object);
    if (!picture) {
        return 0;
    }
    CUnkPoint3 up = g_unk0x0065ce50;
    CUnkPoint3 way;
    p_node->m_turn.GetColumn(0, way);
    if (up == way) {
        up = Across(way);
    }
    Normalize(way);
    CUnkPoint3 side = UnitCross(way, up);
    up = UnitCross(side, way);
    CUnkPoint3 front = way;
    way = up;
    up = reinterpret_cast<const CUnkPoint3&>(CUnkThree(-front.m_x, -front.m_y, -front.m_z));
    CUnkTurn turn;
    turn.SetColumn(0, way);
    turn.SetColumn(1, up);
    turn.SetColumn(2, side);
    DaviString fileName(picture->m_fileName);
    CUnkSplitPath path(fileName.Text());
    DaviString name(path.m_name);
    if (m_names.Unk0x004e0130(name)) {
        p_effect->m_picture.Unk0x00517f80(reinterpret_cast<CUnkPlain*>(m_picture));
        if (m_unk0x1d) {
            p_effect->m_unk0x19c = 1;
        }
        else {
            p_effect->m_level = (int) (Limited(m_strength, 0.0f, 2.0f) * 128.0f);
        }
        if (m_follows) {
            p_effect->Detach();
            p_effect->m_turn = turn;
        }
        else if (!m_picture->m_unk0x24) {
            p_effect->Detach();
            CUnkTurn first;
            reinterpret_cast<CUnkAboveTurn&>(first).Unk0x005b2ba0(-1.5707964f);
            turn.Unk0x005b2b60(-1.5707964f);
            p_effect->m_turn = first.Unk0x005b2c70(turn);
        }
        p_effect->Update(-1.0f, true);
        changed = 1;
    }
    return changed;
}

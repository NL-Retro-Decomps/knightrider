// The reflection of the sun on the chunks of a race: a texture effect that lies in the direction of the sun and turns with
// the camera. NiTextureEffect is the engine's name (from the name of its loader, loader_registrations.cpp), the others are
// ours, except those in the ini file.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

// The linker kept one copy of the destructor of counted pointers (ini_file_system.cpp).
class CFixedProperty;
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr(); // 0x0043b940

    void* m_object; // 0x00
};

static inline void EndPointer(void* p_pointer)
{
    static_cast<CDaviRCPtr<CFixedProperty>*>(p_pointer)->~CDaviRCPtr<CFixedProperty>();
}

class CDaviIniFile;
template <>
inline CDaviRCPtr<CDaviIniFile>::~CDaviRCPtr()
{
    EndPointer(this);
}

#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

#include <math.h>

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0
extern const float g_unk0x0060e3cc; // float_constants.cpp: 0.0
extern float g_unk0x0065cca0;       // corona_quad_sizing.cpp: LIKELY pi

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

    bool operator==(const CUnkPoint3& p_other) const
    {
        return m_x == p_other.m_x && m_y == p_other.m_y && m_z == p_other.m_z;
    }

    CUnkPoint3 Unk0x004034c0(float p_divisor) const;            // small_arrays.cpp: divides by a number
    CUnkPoint3 Unk0x0048f7c0(const CUnkPoint3& p_other) const; // scene_environment_effect.cpp: at right angles to both
    // By value and in steps, as in scene_environment_effect.cpp.
    float Dot(const CUnkPoint3 p_other) const
    {
        float sum = m_y * p_other.m_y;
        sum += m_z * p_other.m_z;
        sum += m_x * p_other.m_x;
        return sum;
    }
    // That the sum starts at zero was found by trying: it makes the compiler load y once and copy it.
    float Squares() const
    {
        float sum = 0.0f;
        sum += m_y * m_y;
        sum += m_z * m_z;
        sum += m_x * m_x;
        return sum;
    }
    float Length() { return reinterpret_cast<CLeaf0x004023f0*>(this)->Unk0x004023f0(); }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

extern CUnkPoint3 g_unk0x0065c930; // scene_environment_effect.cpp: along x
extern CUnkPoint3 g_unk0x0065ce50; // scene_environment_effect.cpp: along z
struct CUnkTrailPoint;
extern CUnkTrailPoint g_unk0x0065cb00; // sibling_shapes.cpp: along y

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

    float m_entry[3][3]; // 0x00
};

struct CUnkAboveTurn {
    void Unk0x005b2ba0(float p_angle); // upright_placing.cpp: a turn about an axis
};

// These four are as in scene_environment_effect.cpp.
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

inline float Kept(float p_value, float p_low, float p_high)
{
    if (p_value < p_low) {
        p_value = p_low;
    }
    else if (p_value > p_high) {
        p_value = p_high;
    }
    return p_value;
}

class CUnkPlain;
class CUnk0x00517f80 {
public:
    void Unk0x00517f80(CUnkPlain* p_value); // leaf_methods_assignments.cpp: takes another object

    void* m_object; // 0x00
};

class CUnkMarked;
class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_value); // leaf_methods_assignments.cpp: takes another object

    void* m_object; // 0x00
};

class CDaviNiTextureCache {
public:
    CDaviNiTextureCache(); // member_constructors2.cpp
    virtual ~CDaviNiTextureCache();

    int m_unk0x04[4];
};

class CUnkBitmaps {
public:
    void* Unk0x0048cbf0(const DaviString& p_path); // lighting_settings.cpp
};

class CUnk0x004dd880 {
public:
    float Unk0x004dd880(int p_unk); // small_families.cpp: one of the numbers in the value
};

class CUnkClampedLevel {
public:
    void Unk0x004aac00(float p_level); // leaf_methods_three.cpp
};

class CLeaf0x004aac50 {
public:
    void Unk0x004aac50(int p_unk); // leaf_getters_100.cpp
};

class NiTextureEffect {
public:
    NiTextureEffect();
    void Unk0x0059e170();
    void Set0x16c(int p_value)
    {
        m_unk0x16c = p_value;
        Unk0x0059e170();
    }

    virtual void v00(), v04(), v08(), v0c(), v10(), v14(), v18(), v1c(), v20(), v24(), v28(), v2c(), v30(), v34();
    virtual void v38(), v3c(), v40(), v44(), v48(), v4c(), v50(), v54(), v58(), v5c();
    virtual void Update(float p_time, bool p_all); // vtable+0x60

    char m_unk0x04[0x2c - 0x04];
    CUnkTurn m_turn; // 0x2c
    char m_unk0x50[0x15c - 0x50];
    CUnk0x00517f80 m_picture; // 0x15c
    int m_unk0x160;
    int m_unk0x164;
    int m_unk0x168;
    int m_unk0x16c;
    char m_unk0x170[0x1a0 - 0x170];
};

// Here so that 0x004aa750 calls two different functions: without a definition both link to one address.
#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x0059de80
// NiTextureEffect::NiTextureEffect
NiTextureEffect::NiTextureEffect()
{
}

// LIBRARY: KNIGHTRIDER 0x0059e170
// NiTextureEffect::Unk0x0059e170
void NiTextureEffect::Unk0x0059e170()
{
}
#pragma auto_inline(on)

struct CUnkCamera {
    char m_unk0x00[0x60];
    CUnkTurn m_turn; // 0x60
};

class CUnkChunkSystem {
public:
    void Unk0x004aa750();
    void Unk0x004ab0b0(CUnkCamera* p_camera);

    NiTextureEffect* Effect() const { return static_cast<NiTextureEffect*>(m_effect.m_object); }

    char m_unk0x00[0x54];
    CUnk0x00517f80 m_effect; // 0x54
    CUnkTurn m_turn;         // 0x58
    CUnk0x004c5b50 m_textures; // 0x7c

    // Makes them when they are first asked for.
    CUnkBitmaps* Textures()
    {
        if (!m_textures.m_object) {
            m_textures.Unk0x004c5b50(reinterpret_cast<CUnkMarked*>(new CDaviNiTextureCache));
        }
        return static_cast<CUnkBitmaps*>(m_textures.m_object);
    }

    char m_unk0x80[0xbc - 0x80];
    DaviString m_path; // 0xbc
};

// Makes the effect from the picture and the direction in the section "Sun" of the file.
// FUNCTION: KNIGHTRIDER 0x004aa750
void CUnkChunkSystem::Unk0x004aa750()
{
    CDaviRCPtr<CDaviIniFile> file = CDaviIniFileSystem::OpenDefault(m_path);
    CDaviSettingCategory* section = reinterpret_cast<CDaviSettingList*>(file.Get())->Unk0x004dc210("Sun");
    DaviString standard("data/bitmaps/TarSpec.nif");
    DaviString path = reinterpret_cast<IniSection*>(section)->GetString("SpecularMapPath", standard);
    void* picture = Textures()->Unk0x0048cbf0(path);
    CUnk0x004dd880* direction = reinterpret_cast<CUnk0x004dd880*>(section->Unk0x004dca10("direction", "1,0,0"));
    CUnkPoint3 way(direction->Unk0x004dd880(0), direction->Unk0x004dd880(1), direction->Unk0x004dd880(2));
    CUnkPoint3 up = g_unk0x0065ce50;
    if (up == way) {
        up = Across(way);
    }
    Normalize(way);
    CUnkPoint3 side = UnitCross(way, up);
    up = UnitCross(side, way);
    CUnkPoint3 front = way;
    way = up;
    up = reinterpret_cast<const CUnkPoint3&>(CUnkThree(-front.m_x, -front.m_y, -front.m_z));
    m_turn.SetColumn(0, way);
    m_turn.SetColumn(1, up);
    m_turn.SetColumn(2, side);
    m_effect.Unk0x00517f80(reinterpret_cast<CUnkPlain*>(new NiTextureEffect));
    Effect()->Set0x16c(2);
    Effect()->m_unk0x168 = 2;
    Effect()->m_unk0x164 = 0;
    reinterpret_cast<CUnkClampedLevel*>(Effect())->Unk0x004aac00(1.0f);
    Effect()->m_unk0x160 = 1;
    Effect()->m_picture.Unk0x00517f80(static_cast<CUnkPlain*>(picture));
    Effect()->m_turn = m_turn;
    reinterpret_cast<CLeaf0x004aac50*>(Effect())->Unk0x004aac50(1);
    Effect()->Update(-1.0f, true);
}

// Turns the effect after the camera, by the first column of its turn without the height. LIKELY, as 0x0065cca0 is LIKELY
// pi: from no turn when that lies opposite to column 0 of m_turn, to half a turn when they are the same. Column 0 is at
// right angles to the direction of the sun; 0x004aa750 puts that direction, with the opposite sign, in column 1.
// FUNCTION: KNIGHTRIDER 0x004ab0b0
void CUnkChunkSystem::Unk0x004ab0b0(CUnkCamera* p_camera)
{
    CUnkPoint3 way;
    way.m_x = p_camera->m_turn.m_entry[0][0];
    way.m_y = p_camera->m_turn.m_entry[1][0];
    way.m_z = 0.0f;
    if (way.m_x < 0.0001f && way.m_x > -0.0001f && way.m_y < 0.0001f && way.m_y > -0.0001f) {
        way.m_x = g_unk0x0060e420;
    }
    float length = (float) sqrt(way.Squares());
    if (length > 0.000001f) {
        float scale = g_unk0x0060e420 / length;
        way.m_x *= scale;
        way.m_y *= scale;
        way.m_z *= scale;
    }
    else {
        way.m_x = 0.0f;
        way.m_y = 0.0f;
        way.m_z = 0.0f;
    }
    CUnkPoint3 upright;
    m_turn.GetColumn(0, upright);
    float along = upright.Dot(way) + g_unk0x0060e420;
    if (along < 0.0f) {
        along = 0.0f;
    }
    else if (along > 2.0f) {
        along = 2.0f;
    }
    CUnkTurn turn;
    reinterpret_cast<CUnkAboveTurn&>(turn).Unk0x005b2ba0(-(g_unk0x0065cca0 * along * 0.5f));
    Effect()->m_turn = m_turn.Unk0x005b2c70(turn);
    Effect()->Update(-1.0f, true);
}

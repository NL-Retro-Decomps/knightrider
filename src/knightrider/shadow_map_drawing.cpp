// The shadow map of an object: the picture of the object as the light sees it, and the texture effect that throws that
// picture on what lies behind the object. CDaviNiRealDynamicShadowMap is the game's name (from its RTTI, vtable
// 0x0061bbec), the others are ours.

#include <math.h>

// leaf_methods_three.cpp: 0.1 and 10000.0. The near distance of a camera is at least the first, and at least its far
// distance divided by the second.
extern float g_unk0x00648e3c;
extern float g_unk0x00648e40;

// STRONGLY SUPPORTED, from its use in 0x00604000: it gets a radius divided by a distance, and the tangent of the result
// is taken. Its code cannot be read in the file, so it is not compared.
// LIBRARY: KNIGHTRIDER 0x00558790
// __CIasin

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

    CUnkPoint3 operator-(const CUnkPoint3& p_other) const
    {
        return CUnkPoint3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }

    CUnkPoint3 Unk0x004034c0(float p_divisor) const;           // small_arrays.cpp: divides by a number
    CUnkPoint3 Unk0x0048f7c0(const CUnkPoint3& p_other) const; // scene_environment_effect.cpp: at right angles to both
    float Length() { return reinterpret_cast<CLeaf0x004023f0*>(this)->Unk0x004023f0(); }

    float m_x; // 0x00
    float m_y; // 0x04
    float Dot(const CUnkPoint3& p_other) const
    {
        return m_x * p_other.m_x + m_y * p_other.m_y + m_z * p_other.m_z;
    }

    float m_z; // 0x08
};

// A point that the original makes with a call of the constructor.
#define MADE_POINT(p_x, p_y, p_z) reinterpret_cast<const CUnkPoint3&>(CUnkThree(p_x, p_y, p_z))

__forceinline CUnkPoint3 Difference(const CUnkPoint3& p_first, const CUnkPoint3& p_second)
{
    return MADE_POINT(p_first.m_x - p_second.m_x, p_first.m_y - p_second.m_y, p_first.m_z - p_second.m_z);
}

// The order of the terms was found by searching.
__forceinline CUnkPoint3 Sum(const CUnkPoint3& p_first, const CUnkPoint3& p_second)
{
    return MADE_POINT(p_first.m_x + p_second.m_x, p_second.m_y + p_first.m_y, p_second.m_z + p_first.m_z);
}

// The same with its terms in the plain order, which 0x006046b0 needs.
__forceinline CUnkPoint3 Total(const CUnkPoint3& p_first, const CUnkPoint3& p_second)
{
    return MADE_POINT(p_first.m_x + p_second.m_x, p_first.m_y + p_second.m_y, p_first.m_z + p_second.m_z);
}

__forceinline CUnkPoint3 Scaled(const CUnkPoint3& p_point, float p_scale)
{
    return MADE_POINT(p_point.m_x * p_scale, p_point.m_y * p_scale, p_point.m_z * p_scale);
}

inline CUnkPoint3 Opposite(const CUnkPoint3& p_point)
{
    return MADE_POINT(-p_point.m_x, -p_point.m_y, -p_point.m_z);
}

extern CUnkPoint3 g_unk0x0065c930; // scene_environment_effect.cpp: along x
extern CUnkPoint3 g_unk0x0065ce50; // scene_environment_effect.cpp: along z
struct CUnkTrailPoint;
extern CUnkTrailPoint g_unk0x0065cb00; // sibling_shapes.cpp: along y

// UnitCross and Across are as in scene_environment_effect.cpp.
inline CUnkPoint3 UnitCross(const CUnkPoint3& p_first, const CUnkPoint3& p_second)
{
    // Loaded first: found by searching, LIKELY not the original's. It gives the order of the factors in the first number.
    float y = p_first.m_y;
    float z = p_first.m_z;
    CUnkThree cross(y * p_second.m_z - z * p_second.m_y,
        p_first.m_z * p_second.m_x - p_first.m_x * p_second.m_z,
        p_first.m_x * p_second.m_y - p_first.m_y * p_second.m_x);
    float length = reinterpret_cast<CUnkPoint3&>(cross).Length();
    if (length > 0.000001f) {
        return reinterpret_cast<CUnkPoint3&>(cross).Unk0x004034c0(length);
    }
    return MADE_POINT(0.0f, 0.0f, 0.0f);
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

// Gives a direction the length 1, and returns the length that it had, or 0 when that is next to nothing. Reading y and z
// first is as in scene_environment_effect.cpp.
inline float Normalize(CUnkPoint3& p_way)
{
    float length = p_way.Length();
    if (length > 0.000001f) {
        float scale = 1.0f / length;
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
        return 0.0f;
    }
    return length;
}

// The picture is this much wider than the object. A constant with a name, and not the number itself: found by searching.
// GLOBAL: KNIGHTRIDER 0x0061ba80
static const float c_margin = 1.05f;

struct CUnkTriple3;

// A plane: its direction, and its distance along that.
struct CUnkPlane {
    CUnkPlane(const CUnkTriple3& p_normal, const CUnkTriple3& p_point); // 0x0058ef20, shadow_quad_texture.cpp

    CUnkPoint3 m_normal; // 0x00
    float m_along;       // 0x0c
};

#define MADE_PLANE(p_normal, p_point)                                                                                  \
    CUnkPlane(reinterpret_cast<const CUnkTriple3&>(p_normal), reinterpret_cast<const CUnkTriple3&>(p_point))

struct CUnkTurn {
    CUnkTurn() {}
    // __forceinline only for the match.
    __forceinline void SetColumn(int p_column, const CUnkPoint3& p_values)
    {
        m_entry[0][p_column] = p_values.m_x;
        m_entry[1][p_column] = p_values.m_y;
        m_entry[2][p_column] = p_values.m_z;
    }

    float m_entry[3][3]; // 0x00
};

class CUnkSceneNode {
public:
    void Unk0x0056af70(float p_time, bool p_unk); // phantom_follow.cpp: updates the node and what is below it
};

class CUnkPropertyA {
public:
    void Unk0x004bf8f0(bool p_set, unsigned char p_bit); // lazy_properties.cpp: sets or clears a flag
};

class CUnkShadowGeometry;

// A node that others can hang below.
class CUnkShadowGroup {
public:
    virtual void v00(), v04(), v08(), v0c(), v10(), v14(), v18(), v1c(), v20(), v24(), v28(), v2c(), v30(), v34(), v38();
    virtual void v3c(), v40(), v44(), v48(), v4c(), v50(), v54(), v58(), v5c(), v60(), v64(), v68(), v6c(), v70(), v74();
    virtual void v78(), v7c(), v80(), v84(), v88(), v8c(), v90(), v94(), v98();
    virtual void Attach(CUnkShadowGroup* p_child, bool p_first); // vtable+0x9c

    void Update() { reinterpret_cast<CUnkSceneNode*>(this)->Unk0x0056af70(0.0f, true); }

    char m_unk0x04[0x18 - 0x04];
    CUnkShadowGroup* m_parent; // 0x18
};

// LIKELY the engine's data of a shape: the points and what changed in them.
struct CUnkShapeData {
    char m_unk0x00[0x1c];
    CUnkPoint3* m_points; // 0x1c
    char m_unk0x20[0x2e - 0x20];
    unsigned short m_changes; // 0x2e
};

// The square that the picture of the shadow is on.
struct CUnkShadowSquare {
    void Update() { reinterpret_cast<CUnkSceneNode*>(this)->Unk0x0056af70(0.0f, true); }

    char m_unk0x00[0xe8];
    CUnkShapeData* m_data; // 0xe8
};

// The object that throws the shadow.
struct CUnkShadowThrower {
    void SetHidden(bool p_hidden)
    {
        if (p_hidden) {
            m_flags |= 1;
        }
        else {
            m_flags &= ~1;
        }
    }

    float Radius() const { return m_radius; }

    char m_unk0x00[0x14];
    unsigned short m_flags; // 0x14
    char m_unk0x16[0x18 - 0x16];
    CUnkShadowGroup* m_parent; // 0x18
    CUnkPoint3 m_centre; // 0x1c: of the ball around it
    float m_radius;      // 0x28
    char m_unk0x2c[0x84 - 0x2c];
    CUnkPoint3 m_place; // 0x84
};

// LIKELY a NiTextureEffect.
struct CUnkShadowEffect {
    void Update() { reinterpret_cast<CUnkSceneNode*>(this)->Unk0x0056af70(0.0f, true); }

    char m_unk0x00[0x2c];
    CUnkTurn m_turn;    // 0x2c
    CUnkPoint3 m_place; // 0x50
    char m_unk0x5c[0xfc - 0x5c];
    CUnkTurn m_textureTurn;    // 0xfc: from a place to a place in the picture
    CUnkPoint3 m_textureMiddle; // 0x120
};

class CUnkPlain;

class CUnk0x00517f80 {
public:
    void Unk0x00517f80(CUnkPlain* p_value); // leaf_methods_assignments.cpp: takes another object

    void* m_object;
};

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: releases
};

// LIKELY the engine's accumulator, which keeps what is drawn until the end: a camera draws with the one that its renderer
// holds. It is counted in the engine's own way: it goes when the last pointer goes.
class CUnkSorter {
public:
    virtual ~CUnkSorter();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkWalked;

class CUnkWalker {
public:
    bool Unk0x0043abd0(const CUnkWalked* p_sought); // tiny_calls.cpp: is it of the kind
};

class CUnkShadowPicture;

// The type NiRenderedTexture, a picture that can be drawn on. CONFIRMED: 0x00590a50 stores the address of that name
// (0x00649688) in it. 0x00604d80 gives its address to 0x0043abd0, which looks whether an object is of that type, and only
// then the renderer gets the picture.
// GLOBAL: KNIGHTRIDER 0x0065c8d0
int g_unk0x0065c8d0;

inline CUnkShadowPicture* Cast(const void* p_type, CUnkShadowPicture* p_object)
{
    return p_object ? (reinterpret_cast<CUnkWalker*>(p_object)->Unk0x0043abd0(static_cast<const CUnkWalked*>(p_type))
                              ? p_object
                              : 0)
                    : 0;
}

class CUnkRenderer {
public:
    virtual void v00(), v04(), v08(), v0c(), v10(), v14(), v18(), v1c(), v20(), v24(), v28(), v2c(), v30(), v34(), v38();
    virtual void DrawOn(CUnkShadowPicture* p_picture); // vtable+0x3c
    virtual void v40(), v44(), v48(), v4c(), v50(), v54(), v58(), v5c(), v60(), v64(), v68();
    virtual void SetBack(const CUnkPoint3& p_colour); // vtable+0x6c

    void SetSorter(CUnkSorter* p_sorter)
    {
        if (p_sorter) {
            p_sorter->AddRef();
        }
        if (m_sorter) {
            reinterpret_cast<CUnkOwnCounted*>(m_sorter)->Unk0x00403d90();
        }
        m_sorter = p_sorter;
    }

    int m_unk0x04;
    CUnkSorter* m_sorter; // 0x08
};

class CUnkSorterPointer {
public:
    CUnkSorterPointer(CUnkSorter* p_sorter) : m_object(p_sorter)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkSorterPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkSorter* m_object;
};

// What a camera sees: the sides of its view and how near and far.
struct CUnkViewFrustum {
    float m_left;
    float m_right;
    float m_top;
    float m_bottom;
    float m_near;
    float m_far;
};

class CUnkEngineVoice {
public:
    void Unk0x0056f700(int p_unk); // leaf_methods_three.cpp
};

class CUnk0x0056f730 {
public:
    void Unk0x0056f730(); // leaf_methods_three.cpp
};

class CUnkViewCamera {
public:
    void Unk0x00571270(); // leaf_methods_three.cpp
    // The engine's. Both tell whether they did it.
    bool Unk0x00570b80(const CUnkPoint3* p_ball);
    bool Unk0x00570c70(const CUnkPoint3& p_place, const CUnkPoint3& p_up);

    void Update() { reinterpret_cast<CUnkSceneNode*>(this)->Unk0x0056af70(0.0f, true); }
    void SetPlace(const CUnkPoint3& p_place) { m_place = p_place; }
    void Begin(int p_what) { reinterpret_cast<CUnkEngineVoice*>(this)->Unk0x0056f700(p_what); }
    void Draw() { reinterpret_cast<CUnk0x0056f730*>(this)->Unk0x0056f730(); }

    char m_unk0x00[0x50];
    CUnkPoint3 m_place; // 0x50
    char m_unk0x5c[0x84 - 0x5c];
    CUnkPoint3 m_worldPlace; // 0x84
    char m_unk0x90[0x154 - 0x90];
    CUnkViewFrustum m_frustum; // 0x154
    char m_unk0x16c[0x17c - 0x16c];
    CUnk0x00517f80 m_scene; // 0x17c
    char m_unk0x180[0x1b0 - 0x180];
    CUnkRenderer* m_renderer; // 0x1b0
};

// Sets how much a camera sees to both sides, and up and down.
inline void SetView(CUnkViewCamera* p_camera, float p_across, float p_upward)
{
    CUnkViewFrustum frustum = p_camera->m_frustum;
    frustum.m_left = -p_across;
    frustum.m_bottom = -p_upward;
    frustum.m_right = p_across;
    frustum.m_top = p_upward;
    float nearest = frustum.m_near;
    float least = frustum.m_far / g_unk0x00648e40;
    if (frustum.m_near < least) {
        nearest = least;
    }
    if (nearest < g_unk0x00648e3c) {
        nearest = g_unk0x00648e3c;
    }
    frustum.m_near = nearest;
    p_camera->m_frustum.m_left = frustum.m_left;
    p_camera->m_frustum.m_right = frustum.m_right;
    p_camera->m_frustum.m_top = frustum.m_top;
    p_camera->m_frustum.m_bottom = frustum.m_bottom;
    p_camera->m_frustum.m_near = frustum.m_near;
    p_camera->m_frustum.m_far = frustum.m_far;
    p_camera->Unk0x00571270();
}

// Here so that 0x00604d80 calls two different functions: without a definition both link to one address.
#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x00570b80
// CUnkViewCamera::Unk0x00570b80
bool CUnkViewCamera::Unk0x00570b80(const CUnkPoint3* p_ball)
{
    return false;
}

// LIBRARY: KNIGHTRIDER 0x00570c70
// CUnkViewCamera::Unk0x00570c70
bool CUnkViewCamera::Unk0x00570c70(const CUnkPoint3& p_place, const CUnkPoint3& p_up)
{
    return false;
}
#pragma auto_inline(on)

struct CUnkPoint;

class CUnkTwoPoints {
public:
    void Unk0x004b6e90(const CUnkPoint& p_point); // tiny_methods.cpp
    void Unk0x004b6eb0(const CUnkPoint& p_point); // tiny_methods.cpp
};

class CUnk0x004b6ed0 {
public:
    void Unk0x004b6ed0(int p_unk); // trivial_methods.cpp
};

class CUnkShadowCaster {
public:
    virtual void v00(), v04(), v08(), v0c(), v10(), v14(), v18(), v1c(), v20(), v24(), v28(), v2c(), v30(), v34(), v38();
    virtual CUnkTwoPoints* Take(CUnkShadowEffect* p_effect); // vtable+0x3c
};

struct CUnkShadowCasterHolder {
    int m_unk0x00;
    CUnkShadowCaster* m_caster; // 0x04
};

struct CUnkPixels; // pixel_clear.cpp

class CUnkPaintedSurface {
public:
    // pixel_clear.cpp: LIKELY draws the picture without a camera, straight into the pixels. It fills them with 0xff, gives
    // the object to 0x006051a0, which goes through its triangles and those of its children, and counts the change.
    void Unk0x00605140();
};

class CDaviNiRealDynamicShadowMap {
public:
    virtual ~CDaviNiRealDynamicShadowMap();
    virtual void Unk0x00602a60(int p_unused);  // vtable+0x04
    virtual void Unk0x00602a00(bool p_hidden); // vtable+0x08
    virtual void Unk0x00602a40();              // vtable+0x0c
    virtual void Unk0x006043d0();              // vtable+0x10
    virtual void Unk0x006046b0();              // vtable+0x14

    void Unk0x00604000();
    void Unk0x00604d80();

    bool m_unk0x04; // 0x04: dynamic_shadow_flags.cpp
    char m_unk0x05[0x18 - 0x05];
    // 0x18: LIKELY that the light spreads from its place: 0x00604000 takes an angle then, and 0x006051a0 moves each corner
    // along the line from the light.
    bool m_spreads;
    char m_unk0x19[0x20 - 0x19];
    CUnkPoint3 m_light;         // 0x20: where the light is
    CUnkShadowThrower* m_target; // 0x2c
    CUnkShadowCasterHolder* m_holder; // 0x30
    char m_unk0x34[0x38 - 0x34];
    CUnkPlane m_ground; // 0x38: LIKELY what the shadow falls on
    char m_unk0x48[0x4c - 0x48];
    CUnkShadowEffect* m_effect; // 0x4c
    CUnkShadowSquare* m_square; // 0x50
    CUnkShadowGroup* m_group;   // 0x54: LIKELY holds the square
    CUnkShadowPicture* m_picture; // 0x58
    char m_unk0x5c[0x9c - 0x5c];
    bool m_drawn;             // 0x9c: the picture is drawn with a camera
    CUnkViewCamera* m_camera; // 0xa0
    CUnkPixels* m_pixels;     // 0xa4
    CUnkTwoPoints* m_points; // 0xa8
    CUnkSorter* m_sorter;    // 0xac
    int m_width;             // 0xb0
    int m_height;            // 0xb4
    float m_size;            // 0xb8: LIKELY of the picture, from its middle to its edge
    float m_distance;        // 0xbc: from the light to the far side of the ball around the object
    CUnkPlane m_away;        // 0xc0: points away from the light, and touches the ball where that is the nearest to it
    CUnkPlane m_across;      // 0xd0: this one and the next are at right angles to that, and hold the light
    CUnkPlane m_along;       // 0xe0
};

// Works out how the light looks at the object.
// FUNCTION: KNIGHTRIDER 0x00604000
void CDaviNiRealDynamicShadowMap::Unk0x00604000()
{
    CUnkPoint3 way = Difference(m_light, m_target->m_centre);
    float length = Normalize(way);
    m_distance = m_target->Radius() + length;
    CUnkPoint3 across = Across(way);
    Normalize(across);
    CUnkPoint3 along = UnitCross(way, across);
    m_away = MADE_PLANE(Opposite(way), Sum(m_target->m_centre, Scaled(way, m_target->Radius())));
    m_across = MADE_PLANE(across, m_light);
    m_along = MADE_PLANE(along, m_light);
    if (m_spreads) {
        m_size = (float) tan(asin(m_target->Radius() / (m_distance - m_target->Radius()))) * m_distance;
    }
    else {
        m_size = m_target->Radius();
    }
}

// Turns the effect to the object, and has the picture drawn with a camera or without.
// FUNCTION: KNIGHTRIDER 0x006043d0
void CDaviNiRealDynamicShadowMap::Unk0x006043d0()
{
    Unk0x00604000();
    m_effect->m_place = m_light;
    m_effect->Update();
    {
        CUnkTurn turn;
        turn.SetColumn(0, m_across.m_normal);
        turn.SetColumn(1, m_along.m_normal);
        turn.SetColumn(2, Opposite(m_away.m_normal));
        m_effect->m_turn = turn;
    }
    m_effect->Update();
    if (m_spreads) {
        float scale = 0.5f / m_size;
        CUnkTurn texture;
        texture.m_entry[0][0] = scale;
        texture.m_entry[0][1] = 0.0f;
        texture.m_entry[0][2] = 0.0f;
        texture.m_entry[1][0] = 0.0f;
        texture.m_entry[1][1] = scale;
        texture.m_entry[1][2] = 0.0f;
        texture.m_entry[2][0] = 0.0f;
        texture.m_entry[2][1] = 0.0f;
        texture.m_entry[2][2] = 1.0f / (m_distance * m_size);
        m_effect->m_textureTurn = texture;
        m_effect->m_textureMiddle = CUnkPoint3(0.5f, 0.5f, 0.0f);
    }
    else {
        float scale = 0.5f / (c_margin * m_size);
        CUnkTurn texture;
        texture.m_entry[0][0] = scale;
        texture.m_entry[0][1] = 0.0f;
        texture.m_entry[0][2] = 0.0f;
        texture.m_entry[1][0] = 0.0f;
        texture.m_entry[1][1] = scale;
        texture.m_entry[1][2] = 0.0f;
        texture.m_entry[2][0] = 0.0f;
        texture.m_entry[2][1] = 0.0f;
        texture.m_entry[2][2] = 0.0f;
        m_effect->m_textureTurn = texture;
        m_effect->m_textureMiddle = CUnkPoint3(0.5f, 0.5f, 0.0f);
    }
    m_effect->Update();
    if (m_drawn) {
        Unk0x00604d80();
    }
    else {
        reinterpret_cast<CUnkPaintedSurface*>(this)->Unk0x00605140();
    }
    if (!m_points) {
        CUnkShadowEffect* effect = m_effect;
        m_points = m_holder->m_caster->Take(effect);
    }
    m_points->Unk0x004b6e90(reinterpret_cast<const CUnkPoint&>(m_light));
    {
        CUnkPoint3 way = m_target->m_place - m_light;
        m_points->Unk0x004b6eb0(reinterpret_cast<const CUnkPoint&>(way));
    }
    // The bits of 100.0f: trivial_methods.cpp describes the value as an int.
    reinterpret_cast<CUnk0x004b6ed0*>(m_points)->Unk0x004b6ed0(0x42c80000);
}

// Draws the picture, and lays the four corners of the square for it on the ground, where the light throws them.
// Does not match yet: an effective match only.
// FUNCTION: KNIGHTRIDER 0x006046b0
void CDaviNiRealDynamicShadowMap::Unk0x006046b0()
{
    Unk0x00604000();
    if (m_drawn) {
        Unk0x00604d80();
    }
    else {
        reinterpret_cast<CUnkPaintedSurface*>(this)->Unk0x00605140();
    }
    const CUnkPoint3& middle = Difference(m_target->m_centre, Scaled(m_away.m_normal, m_target->Radius()));
    if (!m_spreads) {
        CUnkPoint3 corners[4];
        corners[0] = Total(Difference(middle, Scaled(m_across.m_normal, m_size)), Scaled(m_along.m_normal, m_size));
        corners[1] = Difference(Difference(middle, Scaled(m_across.m_normal, m_size)), Scaled(m_along.m_normal, m_size));
        corners[2] = Total(Total(Scaled(m_across.m_normal, m_size), middle), Scaled(m_along.m_normal, m_size));
        corners[3] = Difference(Total(Scaled(m_across.m_normal, m_size), middle), Scaled(m_along.m_normal, m_size));
        CUnkPoint3* points = m_square->m_data->m_points;
        float scale = 1.0f / m_ground.m_normal.Dot(m_away.m_normal);
        for (int i = 0; i < 4; i++) {
            float way = m_ground.m_along;
            way -= corners[i].Dot(m_ground.m_normal);
            way *= scale;
            points[i] = Total(Total(corners[i], Scaled(m_away.m_normal, way)), Scaled(m_ground.m_normal, 0.1f));
        }
    }
    CUnkShadowGroup* top = m_target->m_parent;
    while (top->m_parent) {
        top = top->m_parent;
    }
    if (m_group->m_parent != top) {
        top->Attach(m_group, false);
        top->Update();
    }
    m_square->m_data->m_changes = 0xffff;
    m_square->Update();
}

// Draws the object in the picture with a camera. The camera stands 65535 from the middle of the object, on the side that
// is turned away from the light, and looks at that middle. LIKELY white is behind the object: the renderer gets three times
// 1 before the drawing, and zeros after it. The object is shown for this and then gets its flag back.
// The original always makes the view wider by c_margin here, while 0x006043d0 counts with that only when the light does
// not spread.
// FUNCTION: KNIGHTRIDER 0x00604d80
void CDaviNiRealDynamicShadowMap::Unk0x00604d80()
{
    CUnkShadowThrower* target = m_target;
    CUnkPoint3 centre = target->m_centre;
    m_camera->m_scene.Unk0x00517f80(reinterpret_cast<CUnkPlain*>(target));
    m_camera->SetPlace(Sum(centre, Scaled(m_away.m_normal, 65535.0f)));
    m_camera->Update();
    {
        CUnkPoint3 up = Opposite(m_along.m_normal);
        m_camera->Unk0x00570c70(centre, up);
    }
    m_camera->Update();

    float radius = target->Radius();
    CUnkPoint3 way = Difference(centre, m_camera->m_worldPlace);
    // In steps: found by searching.
    float square = way.m_z * way.m_z;
    square += way.m_y * way.m_y;
    square += way.m_x * way.m_x;
    float half = radius / (float) sqrt(square) * c_margin;
    SetView(m_camera, half, half);
    m_camera->Update();
    m_camera->Unk0x00570b80(&target->m_centre);
    m_camera->Update();

    CUnkRenderer* renderer = m_camera->m_renderer;
    renderer->DrawOn(Cast(&g_unk0x0065c8d0, m_picture));
    bool hidden = target->m_flags & 1;
    reinterpret_cast<CUnkPropertyA*>(target)->Unk0x004bf8f0(false, 0);
    renderer->SetBack(CUnkPoint3(1.0f, 1.0f, 1.0f));
    m_camera->Begin(5);
    {
        CUnkSorterPointer sorter = renderer->m_sorter;
        renderer->SetSorter(m_sorter);
        m_camera->Draw();
        renderer->SetSorter(sorter.m_object);
        target->SetHidden(hidden);
        renderer->SetBack(CUnkPoint3(0.0f, 0.0f, 0.0f));
        renderer->DrawOn(0);
        m_effect->Update();
    }
}

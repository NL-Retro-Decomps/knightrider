// Tests whether something stands between the camera and a light: a small square is drawn over the light and the byte of the
// screen below it is compared. Also the block of triangles that closes a volume. The names are ours.

struct CUnkHullPoint {
    CUnkHullPoint() {}
    CUnkHullPoint(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkTextureType {
    const char* m_name;            // 0x00
    const CUnkTextureType* m_base; // 0x04
};

class CUnkPixelTexture {
public:
    virtual void V00();
    virtual const CUnkTextureType* GetType() const; // vtable+0x04
    virtual void V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28(), V2c();
    virtual void V30(), V34(), V38(), V3c(), V40(), V44(), V48(), V4c(), V50();
    virtual unsigned int Width();  // vtable+0x54
    virtual unsigned int Height(); // vtable+0x58

    bool IsType(const void* p_type) const
    {
        for (const CUnkTextureType* type = GetType(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }
};

extern int g_unk0x0065d358; // video_surface.cpp

static inline CUnkPixelTexture* AsRenderer(CUnkPixelTexture* p_renderer)
{
    return p_renderer ? (p_renderer->IsType(&g_unk0x0065d358) ? p_renderer : 0) : 0;
}

int Unk0x00606ca0(CUnkPixelTexture* p_texture, int p_x, int p_y); // surface_pixel.cpp

class CUnkSceneNode {
public:
    void Unk0x0056af70(float p_time, bool p_unk); // phantom_follow.cpp
};

class CUnk0x0056f730 {
public:
    void Unk0x0056f730(); // leaf_methods_three.cpp: the engine's, LIKELY draws what a camera sees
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

struct CUnkViewPort {
    float m_left;
    float m_right;
    float m_top;
    float m_bottom;
};

extern float g_unk0x00648e3c; // leaf_methods_three.cpp: never nearer than these
extern float g_unk0x00648e40;

class CUnkViewCamera {
public:
    void Unk0x00571270(); // leaf_methods_three.cpp
    bool Unk0x005707f0(const CUnkHullPoint& p_point, float& p_x, float& p_y);

    static float Nearest() { return g_unk0x00648e3c; }
    static float MostRatio() { return g_unk0x00648e40; }
    static void SetNearest(float p_nearest) { g_unk0x00648e3c = p_nearest; }
    static void SetMostRatio(float p_ratio) { g_unk0x00648e40 = p_ratio; }

    void SetFrustum(const CUnkViewFrustum& p_frustum)
    {
        float nearest = p_frustum.m_near;
        float least = p_frustum.m_far / g_unk0x00648e40;
        if (nearest < least) {
            nearest = least;
        }
        if (nearest < g_unk0x00648e3c) {
            nearest = g_unk0x00648e3c;
        }
        m_frustum.m_left = p_frustum.m_left;
        m_frustum.m_right = p_frustum.m_right;
        m_frustum.m_top = p_frustum.m_top;
        m_frustum.m_bottom = p_frustum.m_bottom;
        m_frustum.m_near = nearest;
        m_frustum.m_far = p_frustum.m_far;
        Unk0x00571270();
    }

    char m_unk0x00[0xe4];
    float m_view[4][4];        // 0xe4
    char m_unk0x124[0x154 - 0x124];
    CUnkViewFrustum m_frustum; // 0x154
    CUnkViewPort m_port;       // 0x16c
    char m_unk0x17c[0x1b0 - 0x17c];
    CUnkPixelTexture* m_renderer; // 0x1b0
};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x005707f0
// CUnkViewCamera::Unk0x005707f0

bool CUnkViewCamera::Unk0x005707f0(const CUnkHullPoint& p_point, float& p_x, float& p_y)
{
    return false;
}
#pragma auto_inline(on)

struct CUnkSquareData {
    char m_unk0x00[0x10];
    CUnkHullPoint* m_points;  // 0x10
    char m_unk0x14[0x1c - 0x14];
    unsigned short m_changed; // 0x1c
};

struct CUnkSharedPair {
    bool Unk0x00606d30(const void* p_light, float p_reach, void* p_node, const void* p_place);

    CUnkSquareData* m_square; // 0x00
    CUnkViewCamera* m_camera; // 0x04
};

// The square has a side of ten points of the screen; the light is seen when drawing it changes the byte in its middle.
// Does not match yet: the original loads the first number of the light before the one of the camera, and the third corner
// takes its depth one instruction later.
// FUNCTION: KNIGHTRIDER 0x00606d30
bool CUnkSharedPair::Unk0x00606d30(const void* p_light, float p_reach, void* p_node, const void* p_place)
{
    const CUnkHullPoint* light = static_cast<const CUnkHullPoint*>(p_light);
    CUnkViewCamera* view = static_cast<CUnkViewCamera*>(p_node);
    CUnkHullPoint spot;
    if (view->Unk0x005707f0(*light, spot.m_x, spot.m_y)) {
        spot.m_z = (view->m_view[3][0] * light->m_x + view->m_view[3][1] * light->m_y +
                    view->m_view[3][2] * light->m_z + view->m_view[3][3] + p_reach - view->m_frustum.m_near) /
                   (view->m_frustum.m_far - view->m_frustum.m_near);
        float across = 5.0f / view->m_renderer->Width();
        float down = 5.0f / view->m_renderer->Width();
        CUnkHullPoint* points = m_square->m_points;
        points[0] = CUnkHullPoint(spot.m_x - across, spot.m_y - across, spot.m_z);
        points[1] = CUnkHullPoint(spot.m_x + across, spot.m_y - across, spot.m_z);
        points[2] = CUnkHullPoint(spot.m_x + across, spot.m_y + down, spot.m_z);
        points[3] = CUnkHullPoint(spot.m_x - across, spot.m_y + down, spot.m_z);
        m_square->m_changed = 0xffff;
        m_camera->m_port = view->m_port;
        CUnkViewCamera::SetNearest(CUnkViewCamera::Nearest());
        CUnkViewCamera::SetMostRatio(CUnkViewCamera::MostRatio());
        m_camera->SetFrustum(view->m_frustum);
        reinterpret_cast<CUnkSceneNode*>(m_camera)->Unk0x0056af70(0.0f, true);

        unsigned int width = m_camera->m_renderer->Width();
        unsigned int height = m_camera->m_renderer->Height();
        unsigned int column = (unsigned int) (width * spot.m_x);
        if (column < width) {
            unsigned int row = (unsigned int) ((1.0f - spot.m_y) * height);
            if (row < height) {
                CUnkPixelTexture* renderer = AsRenderer(view->m_renderer);
                if (renderer) {
                    int before = Unk0x00606ca0(renderer, column, row);
                    reinterpret_cast<CUnk0x0056f730*>(m_camera)->Unk0x0056f730();
                    int after = Unk0x00606ca0(renderer, column, row);
                    reinterpret_cast<CUnk0x0056f730*>(m_camera)->Unk0x0056f730();
                    return before != after;
                }
            }
        }
    }
    return false;
}
struct CUnkBlockColour {
    CUnkBlockColour() : m_red(0.0f), m_green(0.0f), m_blue(0.0f), m_alpha(0.0f) {}

    float m_red;
    float m_green;
    float m_blue;
    float m_alpha;
};

struct CUnkBlockSpot {
    CUnkBlockSpot() {}

    float m_u;
    float m_v;
};

class CUnkHullShape {
public:
    CUnkHullShape(unsigned short p_count, CUnkHullPoint* p_points, CUnkHullPoint* p_normals, void* p_colours,
                  void* p_texture, unsigned short p_triangles, unsigned short* p_corners); // 0x005ac830
    virtual void V00();

    char m_unk0x04[0x100 - 0x04];
};

static inline void SetTriangle(unsigned short* p_corners, int p_index, unsigned short p_first, unsigned short p_second,
                               unsigned short p_third)
{
    p_corners[p_index * 3] = p_first;
    p_corners[p_index * 3 + 1] = p_second;
    p_corners[p_index * 3 + 2] = p_third;
}

// A block of twelve triangles around a middle; the size is counted from there.
// FUNCTION: KNIGHTRIDER 0x00607410
CUnkHullShape* Unk0x00607410(const CUnkHullPoint& p_size, const CUnkHullPoint& p_middle)
{
    unsigned short* corners = new unsigned short[36];
    SetTriangle(corners, 0, 1, 0, 3);
    SetTriangle(corners, 1, 2, 1, 3);
    SetTriangle(corners, 2, 4, 1, 2);
    SetTriangle(corners, 3, 7, 4, 2);
    SetTriangle(corners, 4, 5, 4, 7);
    SetTriangle(corners, 5, 6, 5, 7);
    SetTriangle(corners, 6, 0, 5, 6);
    SetTriangle(corners, 7, 3, 0, 6);
    SetTriangle(corners, 8, 5, 0, 1);
    SetTriangle(corners, 9, 5, 1, 4);
    SetTriangle(corners, 10, 7, 2, 6);
    SetTriangle(corners, 11, 6, 2, 3);
    CUnkHullPoint* points = new CUnkHullPoint[8];
    float x = p_size.m_x;
    float z = p_size.m_z;
    float y = p_size.m_y;
    points[0] = CUnkHullPoint(p_middle.m_x - x, p_middle.m_y - y, p_middle.m_z + z);
    points[1] = CUnkHullPoint(p_middle.m_x + x, p_middle.m_y - y, p_middle.m_z + z);
    points[2] = CUnkHullPoint(p_middle.m_x + x, p_middle.m_y - y, p_middle.m_z - z);
    points[3] = CUnkHullPoint(p_middle.m_x - x, p_middle.m_y - y, p_middle.m_z - z);
    points[4] = CUnkHullPoint(p_middle.m_x + x, p_middle.m_y + y, p_middle.m_z + z);
    points[5] = CUnkHullPoint(p_middle.m_x - x, p_middle.m_y + y, p_middle.m_z + z);
    points[6] = CUnkHullPoint(p_middle.m_x - x, p_middle.m_y + y, p_middle.m_z - z);
    points[7] = CUnkHullPoint(p_middle.m_x + x, p_middle.m_y + y, p_middle.m_z - z);
    return new CUnkHullShape(8, points, 0, new CUnkBlockColour[8], new CUnkBlockSpot[8], 12, corners);
}

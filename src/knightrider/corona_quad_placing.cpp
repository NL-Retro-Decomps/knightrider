// Where the four corners of the quad of a corona are on the screen.
// All names are ours.

#include <math.h>

struct CUnkCoronaPoint {
    CUnkCoronaPoint() {}
    CUnkCoronaPoint(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkCoronaView {
    char m_unk0x00[0xe4];
    float m_toScreen[4][4]; // 0xe4
    char m_unk0x124[0x164 - 0x124];
    float m_near;   // 0x164
    float m_far;    // 0x168
    float m_left;   // 0x16c
    float m_right;  // 0x170
    float m_top;    // 0x174
    float m_bottom; // 0x178
};

struct CUnkCoronaOwner {
    char m_unk0x00[0x84];
    CUnkCoronaPoint m_place; // 0x84
    char m_unk0x90[0x170 - 0x90];
    int m_hasDepth; // 0x170
};

struct CUnkCoronaMesh {
    char m_unk0x00[0x10];
    CUnkCoronaPoint* m_corners; // 0x10
    char m_unk0x14[0x1c - 0x14];
    unsigned short m_changed; // 0x1c
};

class CUnkCoronaQuadPlaced {
public:
    void Unk0x005ffe60();

    int m_unk0x00;
    CUnkCoronaOwner* m_owner; // 0x04
    CUnkCoronaView* m_view;   // 0x08
    float m_size;             // 0x0c
    int m_unk0x10;
    float m_angle; // 0x14
    char m_unk0x18[0x270 - 0x18];
    CUnkCoronaMesh* m_mesh; // 0x270
};

extern const float g_unk0x0060e420; // 1.0

// FUNCTION: KNIGHTRIDER 0x005ffe60
void CUnkCoronaQuadPlaced::Unk0x005ffe60()
{
    float worldX = m_owner->m_place.m_x;
    float worldY = m_owner->m_place.m_y;
    float worldZ = m_owner->m_place.m_z;
    CUnkCoronaView* view = m_view;

    // From the world to the screen, which goes from 0 to 1.
    CUnkCoronaPoint screen;
    float depth = worldX * view->m_toScreen[3][0] + worldY * view->m_toScreen[3][1] + worldZ * view->m_toScreen[3][2]
        + view->m_toScreen[3][3];
    float inverse = g_unk0x0060e420 / depth;
    screen.m_x = worldX * view->m_toScreen[0][0] + worldY * view->m_toScreen[0][1] + worldZ * view->m_toScreen[0][2]
        + view->m_toScreen[0][3];
    screen.m_y = worldX * view->m_toScreen[1][0] + worldY * view->m_toScreen[1][1] + worldZ * view->m_toScreen[1][2]
        + view->m_toScreen[1][3];
    screen.m_x *= inverse;
    screen.m_y *= inverse;
    screen.m_x *= 0.5f;
    screen.m_y *= 0.5f;
    screen.m_x += 0.5f;
    screen.m_y += 0.5f;
    if (m_owner->m_hasDepth == 1) {
        screen.m_z = (depth - view->m_near) / (view->m_far - view->m_near);
    }
    else {
        screen.m_z = 0.0f;
    }
    float width = m_size / (view->m_right - view->m_left);
    float height = m_size / (view->m_top - view->m_bottom);
    CUnkCoronaPoint* corner = m_mesh->m_corners;
    float cosine = cosf(m_angle);
    float sine = sinf(m_angle);
    corner[0] = CUnkCoronaPoint(screen.m_x + cosine * width, screen.m_y + sine * height, screen.m_z);
    corner[1] = CUnkCoronaPoint(screen.m_x - sine * width, screen.m_y + cosine * height, screen.m_z);
    corner[2] = CUnkCoronaPoint(screen.m_x - cosine * width, screen.m_y - sine * height, screen.m_z);
    corner[3] = CUnkCoronaPoint(screen.m_x + sine * width, screen.m_y - cosine * height, screen.m_z);
    m_mesh->m_changed |= 1;
}

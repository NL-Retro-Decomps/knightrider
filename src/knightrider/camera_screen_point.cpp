// Where a point of the world is on the screen. CAppCameraPropertyStaticTargetView is the game's name (from its RTTI), the
// other names are ours.

#include <math.h>

struct CUnkTriple3 {
    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkScreenCamera {
    char m_unk0x00[0xe4];
    float m_entry[4][4]; // 0xe4: from the world to the screen
    char m_unk0x124[0x16c - 0x124];
    float m_left;   // 0x16c
    float m_right;  // 0x170
    float m_top;    // 0x174
    float m_bottom; // 0x178
};

// Only what this file needs; hud_target_view_step.cpp has the class.
class CAppCameraPropertyStaticTargetView {
public:
    bool Unk0x004077e0(const CUnkScreenCamera* p_camera, const CUnkTriple3& p_point, float& p_x, float& p_y);
};

// Gives the place on the screen, from 0 to 1 in both directions, and whether the point can be seen.
// It is a method that does not use its object: the only caller, 0x00407970, puts its own in ecx (0x00408039) and reads al.
// Does not match yet: the original keeps y and z of the point in other places of the stack.
// FUNCTION: KNIGHTRIDER 0x004077e0
bool CAppCameraPropertyStaticTargetView::Unk0x004077e0(
    const CUnkScreenCamera* p_camera, const CUnkTriple3& p_point, float& p_x, float& p_y)
{
    float x = p_point.m_x;
    float y = p_point.m_y;
    float z = p_point.m_z;
    float depth = x * p_camera->m_entry[3][0] + y * p_camera->m_entry[3][1]
        + z * p_camera->m_entry[3][2] + p_camera->m_entry[3][3];
    float size = fabs(depth);
    float scale = size > 0.00001f ? 1.0f / size : 10000000.0f;
    p_x = x * p_camera->m_entry[0][0] + y * p_camera->m_entry[0][1]
        + z * p_camera->m_entry[0][2] + p_camera->m_entry[0][3];
    p_y = x * p_camera->m_entry[1][0] + y * p_camera->m_entry[1][1]
        + z * p_camera->m_entry[1][2] + p_camera->m_entry[1][3];
    p_x *= scale;
    p_y *= scale;
    p_x = p_x * (p_camera->m_right - p_camera->m_left) * 0.5f;
    p_y = p_y * (p_camera->m_top - p_camera->m_bottom) * 0.5f;
    p_x = p_x + (p_camera->m_right + p_camera->m_left) * 0.5f;
    p_y = p_y + (p_camera->m_bottom + p_camera->m_top) * 0.5f;
    return p_x >= 0.0f && p_x <= 1.0f && p_y >= 0.0f && p_y <= 1.0f && depth > 0.0f;
}

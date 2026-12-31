// Turning a place of the mouse into the values of the controls it drives. All names are ours.

#include <math.h>

void __stdcall Unk0x004c8de0(float& p_value, float p_low, float p_high); // tiny_methods.cpp

class CUnkInput {
public:
    float Unk0x004c6670(int p_control, float p_value); // input_device_updates.cpp
};

struct CUnkArea {
    int m_left;   // 0x00
    int m_right;  // 0x04
    int m_top;    // 0x08
    int m_bottom; // 0x0c
};

class CUnkMouseInput {
public:
    void Unk0x004c8fe0(float p_x, float p_y);

    char m_unk0x00[0xa8];
    float m_x;       // 0xa8
    float m_y;       // 0xac
    CUnkArea m_area; // 0xb0
};

// FUNCTION: KNIGHTRIDER 0x004c8fe0
void CUnkMouseInput::Unk0x004c8fe0(float p_x, float p_y)
{
    int halfHeight = (m_area.m_bottom - m_area.m_top) / 2;
    int halfWidth = (m_area.m_right - m_area.m_left) / 2;
    CUnkInput* input = reinterpret_cast<CUnkInput*>(this);
    m_x = p_x / halfWidth;
    Unk0x004c8de0(m_x, -1.0f, 1.0f);
    input->Unk0x004c6670(2, m_x);
    m_y = -(p_y / halfHeight);
    Unk0x004c8de0(m_y, -1.0f, 1.0f);
    input->Unk0x004c6670(3, m_y);
    if (m_x < 0.0f) {
        float t2 = static_cast<float>(fabs(m_x));
        input->Unk0x004c6670(0xa, t2);
        input->Unk0x004c6670(0xb, 0.0f);
    }
    else {
        input->Unk0x004c6670(0xa, 0.0f);
        input->Unk0x004c6670(0xb, m_x);
    }
    if (m_y < 0.0f) {
        float t = static_cast<float>(fabs(m_y));
        input->Unk0x004c6670(0xc, t);
        input->Unk0x004c6670(0xd, 0.0f);
    }
    else {
        input->Unk0x004c6670(0xc, 0.0f);
        input->Unk0x004c6670(0xd, m_y);
    }
}

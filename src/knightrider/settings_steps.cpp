// Short functions of the input devices, the clock and the camera. The names are ours.

#include <math.h>

class CUnkStickKind {
public:
    void Unk0x004c6320(int p_type);

    char m_unk0x00[0x7c];
    int m_kind; // 0x7c
};

// The second byte is not moved down before it is compared, so none of the inner cases can be reached.
// FUNCTION: KNIGHTRIDER 0x004c6320
void CUnkStickKind::Unk0x004c6320(int p_type)
{
    switch (p_type & 0xff) {
    case 4:
        switch (p_type & 0xff00) {
        case 1:
        case 2:
        case 3:
        case 5:
        case 7:
            m_kind = 3;
            break;
        case 4:
            m_kind = 2;
            break;
        case 6:
            m_kind = 4;
            break;
        }
        break;
    case 3:
        m_kind = 0;
        break;
    case 2:
        m_kind = 1;
        break;
    }
}

struct CUnkInputClock {
    char m_unk0x00[0x10];
    float m_time; // 0x10
};

class CUnkRepeatingKey {
public:
    float Unk0x004c7690(float p_value);

    char m_unk0x00[0x0c];
    CUnkInputClock* m_clock; // 0x0c
    char m_unk0x10[0x24 - 0x10];
    float m_delay;    // 0x24
    float m_interval; // 0x28
    bool m_repeats;   // 0x2c
    float m_last;     // 0x30
    float m_left;     // 0x34
    bool m_down;      // 0x38
};

// Gives 0 for a key that is held down, except each time it repeats.
// FUNCTION: KNIGHTRIDER 0x004c7690
float CUnkRepeatingKey::Unk0x004c7690(float p_value)
{
    bool down = p_value > 0.001f;
    if (m_repeats && down) {
        float now = m_clock->m_time;
        float passed = now - m_last;
        m_last = now;
        if (!m_down) {
            m_left = m_delay;
        }
        else {
            m_left -= passed;
            if (m_left < 0.0f) {
                m_left += m_interval;
                m_last = now;
            }
            else {
                p_value = 0.0f;
            }
        }
    }
    m_down = down;
    return p_value;
}

struct CUnkScreenPoint {
    float m_x; // 0x00
    float m_y; // 0x04
};

struct CUnkScreenRect {
    float m_left;   // 0x00
    float m_right;  // 0x04
    float m_top;    // 0x08
    float m_bottom; // 0x0c
};

// The game's name (from its RTTI); screen_bitmap.h has the whole class.
class CDaviNiScreenPolyBitmap {
public:
    void Unk0x0048b450(const CUnkScreenRect& p_rect);
    void Unk0x0048b640(const CUnkScreenPoint& p_place);

    char m_unk0x00[0x2c];
    CUnkScreenRect m_rect; // 0x2c
    char m_unk0x3c[0x48 - 0x3c];
    CUnkScreenPoint m_place; // 0x48
};

// FUNCTION: KNIGHTRIDER 0x0048b640
void CDaviNiScreenPolyBitmap::Unk0x0048b640(const CUnkScreenPoint& p_place)
{
    CUnkScreenRect rect;
    rect.m_left = p_place.m_x - (m_place.m_x - m_rect.m_left);
    rect.m_bottom = p_place.m_y - (m_place.m_y - m_rect.m_bottom);
    m_place = p_place;
    rect.m_right = rect.m_left + (m_rect.m_right - m_rect.m_left);
    rect.m_top = rect.m_bottom + (m_rect.m_top - m_rect.m_bottom);
    Unk0x0048b450(rect);
}

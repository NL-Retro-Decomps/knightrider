// Filling a triangle in the pixels of a painted surface. All names are ours.

struct CUnkSpot {
    float m_x; // 0x00
    float m_y; // 0x04
};

struct CUnkPixels {
    char m_unk0x00[0x2c];
    unsigned char* m_pixels; // 0x2c
    char m_unk0x30[8];
    int* m_offsets; // 0x38
};

class CUnkPaintedSurface {
public:
    void Unk0x006054f0(const CUnkSpot* p_corners);

    char m_unk0x00[0x1c];
    float m_strength; // 0x1c
    char m_unk0x20[0xa4 - 0x20];
    CUnkPixels* m_data; // 0xa4
    char m_unk0xa8[8];
    int m_width; // 0xb0
};

template <class T>
inline void Swap(T& p_a, T& p_b)
{
    T old = p_a;
    p_a = p_b;
    p_b = old;
}

// Fills the triangle with grey: the stronger, the darker. The corners are first put in order from top to bottom, and then
// the rows are filled in two parts, above and below the middle corner.
// FUNCTION: KNIGHTRIDER 0x006054f0
void CUnkPaintedSurface::Unk0x006054f0(const CUnkSpot* p_corners)
{
    float strength = m_strength * 0.6f;
    unsigned char grey = 255 - (unsigned char) (int) (strength * 255.0f);
    unsigned int colour = (((((grey << 8) | grey) << 8) | grey) << 8) | grey;
    unsigned int* pixels = (unsigned int*) (m_data->m_pixels + m_data->m_offsets[0]);

    CUnkSpot top = p_corners[0];
    CUnkSpot middle = p_corners[1];
    CUnkSpot bottom = p_corners[2];
    if (bottom.m_y < top.m_y) {
        Swap(bottom, top);
    }
    if (bottom.m_y < middle.m_y) {
        Swap(bottom, middle);
    }
    if (middle.m_y < top.m_y) {
        Swap(middle, top);
    }
    if (bottom.m_y - top.m_y == 0.0f) {
        return;
    }

    bool swapped = false;
    int first = (int) top.m_y;
    int last = (int) bottom.m_y;
    float leftStep;
    float rightStep = (bottom.m_x - top.m_x) / (last - first);
    float left = top.m_x;
    float right = top.m_x;
    int half = (int) middle.m_y;
    int end = half;
    int height = half - first;
    if (height > 0) {
        leftStep = (middle.m_x - top.m_x) / height;
        if (leftStep > rightStep) {
            Swap(leftStep, rightStep);
            swapped = true;
        }
        left = (top.m_y - first) * leftStep + top.m_x;
        right = (top.m_y - first) * rightStep + top.m_x;
    }
    int y = first;
    for (int part = 0;; part++) {
        for (; y < end; y++) {
            int row = y * m_width;
            unsigned int* at = pixels + ((int) left + row);
            unsigned int* to = pixels + ((int) right + row);
            while (at < to) {
                *at++ = colour;
            }
            left += leftStep;
            right += rightStep;
        }
        if (part == 1) {
            break;
        }
        height = last - half;
        if (height <= 0) {
            break;
        }
        end = last;
        if (swapped) {
            rightStep = (bottom.m_x - middle.m_x) / height;
            right = (middle.m_y - y) * rightStep + middle.m_x;
        }
        else {
            leftStep = (bottom.m_x - middle.m_x) / height;
            left = (middle.m_y - y) * leftStep + middle.m_x;
        }
        if (leftStep < rightStep) {
            Swap(leftStep, rightStep);
            Swap(right, left);
        }
    }
}

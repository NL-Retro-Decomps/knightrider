// Adding a value to the graph of frame_graph.h. The names are ours.

#include "frame_graph.h"

#include <string.h>

const int c_rowWidth = 60;

// Sums the values. When there are enough, the picture moves up a row and the mean becomes the last row: as many pixels
// of one colour as the mean says, the rest of another, and two white ones at the value to reach. While the graph
// is on, every call clears the flag at 0x3c of the texture and counts a change of the picture, also without a new row.
// Does not match yet: the original works the size out from the rows, then the width, then the bytes of a pixel; here the
// compiler begins with the bytes of a pixel. All else is the same. The size as one expression, as in image_blit.cpp
// (0x0048b160), or from an inline function of the picture is further off; so are most other forms that were tried.
// FUNCTION: KNIGHTRIDER 0x00482ff0
void CUnkEndHolder::Unk0x00482ff0(int p_value)
{
    if (!m_on) {
        return;
    }
    m_first.m_object->m_unk0x3c = false;
    m_count++;
    m_sum += p_value;
    if (m_count > m_limit) {
        float mean = m_sum / m_count;
        m_count = 0;
        m_sum = 0;
        CUnkPixelData* picture = Picture();
        int rows = m_height - 1;
        int width = picture->m_widths[0];
        memcpy(picture->At(0, 0, 0), picture->At(0, 1, 0), rows * width * picture->m_pixelSize);
        unsigned int* pixel = reinterpret_cast<unsigned int*>(Picture()->At(0, m_height - 1, 0));
        if (mean > 60.0f) {
            mean = 60.0f;
        }
        for (int i = 0; i < c_rowWidth; i++) {
            if (i < mean) {
                *pixel = 0x800000ff;
            }
            else {
                *pixel = 0x80ffffff;
            }
            if (i == m_goal || i == m_goal - 1) {
                *pixel = 0xffffffff;
            }
            pixel++;
        }
    }
    Picture()->m_changes++;
}

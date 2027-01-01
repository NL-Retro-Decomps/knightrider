// Places the tiles of a bitmap on the screen. CDaviNiScreenPolyBitmap is the game's name (from its RTTI), the others
// are ours.

#include "screen_bitmap.h"

struct CUnkVector {
    CUnkVector() {}
    CUnkVector(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkAboveTurn {
    void Unk0x005b2ba0(float p_angle); // upright_placing.cpp, the engine's: a turn about the third axis

    float m_entries[9];
};

struct CUnkTurn {
    CUnkVector Unk0x005b2e00(const CUnkVector& p_point) const; // the engine's: turns a point
    void Unk0x005b2a50(float p_x, float p_y, float p_z);       // the engine's: LIKELY a scale along each axis

    float m_entry[3][3];
};

// The engine's own: the empty body is only here so that the calls to it pair.
#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x005b2a50
// CUnkTurn::Unk0x005b2a50

void CUnkTurn::Unk0x005b2a50(float p_x, float p_y, float p_z)
{
}
#pragma auto_inline(on)

// The third part of the first point is left out.
inline CUnkVector operator+(const CUnkVector& p_first, const CUnkVector& p_second)
{
    return CUnkVector(p_first.m_x + p_second.m_x, p_first.m_y + p_second.m_y, p_second.m_z);
}

// The third part of the second point is left out.
inline CUnkVector operator-(const CUnkVector& p_first, const CUnkVector& p_second)
{
    return CUnkVector(p_first.m_x - p_second.m_x, p_first.m_y - p_second.m_y, p_first.m_z);
}

// Turns a point about the place of the bitmap. The screen is wider than it is high, so this is done where both
// directions have the same measure.
// FUNCTION: KNIGHTRIDER 0x0048b340
CUnkVector CDaviNiScreenPolyBitmap::Unk0x0048b340(float p_x, float p_y, float p_z) const
{
    CUnkTurn turn;
    reinterpret_cast<CUnkAboveTurn&>(turn).Unk0x005b2ba0(Angle());
    CUnkTurn scale;
    scale.Unk0x005b2a50(1.0f, m_aspect, 1.0f);
    CUnkVector centre(m_place.m_x, m_place.m_y / m_aspect, 0.0f);
    CUnkVector point(p_x, p_y / m_aspect, p_z);
    return scale.Unk0x005b2e00(centre + turn.Unk0x005b2e00(point - centre));
}

// Lays the tiles out over a rectangle. When its top is below zero the height follows from the picture.
// Does not match yet: for the last corner of a tile the original loads x one step later.
// FUNCTION: KNIGHTRIDER 0x0048b450
void CDaviNiScreenPolyBitmap::Unk0x0048b450(const CUnkScreenRect& p_rect)
{
    m_rect = p_rect;
    float width = m_rect.m_right - m_rect.m_left;
    float height;
    if (m_rect.m_top < 0.0f) {
        height = static_cast<float>(m_height) / m_width * width;
        m_rect.m_top = height + m_rect.m_bottom;
    }
    else {
        height = m_rect.m_top - m_rect.m_bottom;
    }
    float y = m_rect.m_bottom;
    CUnkScreenPoint size;
    for (unsigned int row = 0; row < m_rows; row++) {
        float x = m_rect.m_left;
        for (unsigned int column = 0; column < m_columns; column++) {
            CUnkTile* tile = m_tiles[row * m_columns + column];
            CUnkVector* places = tile->m_shape->m_places;
            unsigned int tileColumns = tile->m_picture->m_widths[0];
            unsigned int tileRows = tile->m_picture->m_heights[0];
            size.m_x = static_cast<float>(tileColumns) / m_width * width;
            size.m_y = static_cast<float>(tileRows) / m_height * height;
            float right = size.m_x + x;
            float top = size.m_y + y;
            places[0] = Unk0x0048b340(x, y, 0.0f);
            places[1] = Unk0x0048b340(right, y, 0.0f);
            places[2] = Unk0x0048b340(right, top, 0.0f);
            places[3] = Unk0x0048b340(x, top, 0.0f);
            x += size.m_x;
            tile->m_shape->m_flags |= 1;
        }
        y += size.m_y;
    }
}

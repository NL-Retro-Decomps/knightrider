// Cuts a picture into tiles for the screen, from the bottom row up. All names are ours.

struct CUnkSurface;
void Unk0x0048b160(CUnkSurface* p_source, CUnkSurface* p_target, unsigned int p_x, unsigned int p_y); // image_blit.cpp

struct CUnkSizes {
    unsigned int* m_items; // 0x00
    unsigned int m_count; // 0x04
};

class CUnkBitmapTile {
public:
    CUnkBitmapTile(unsigned int p_x, unsigned int p_y, unsigned int p_width, unsigned int p_height);

    int m_unk0x00;
    CUnkSurface* m_surface; // 0x04
    int m_unk0x08;
    int m_unk0x0c;
    unsigned int m_x; // 0x10
    unsigned int m_y; // 0x14
};

class CUnkTiledBitmap {
public:
    void Unk0x0048b060(const CUnkSizes* p_widths, const CUnkSizes* p_heights);

    char m_unk0x00[0x10];
    CUnkBitmapTile** m_tiles; // 0x10
    unsigned int m_columns; // 0x14
    unsigned int m_rows; // 0x18
    char m_unk0x1c[0x28 - 0x1c];
    CUnkSurface* m_source; // 0x28
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0048a6a0
CUnkBitmapTile::CUnkBitmapTile(unsigned int p_x, unsigned int p_y, unsigned int p_width, unsigned int p_height) {}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0048b060
void CUnkTiledBitmap::Unk0x0048b060(const CUnkSizes* p_widths, const CUnkSizes* p_heights)
{
    unsigned int y = 0;
    m_columns = p_widths->m_count;
    m_rows = p_heights->m_count;
    m_tiles = new CUnkBitmapTile*[m_columns * m_rows];
    for (unsigned int row = 0; row < m_rows; row++) {
        unsigned int x = 0;
        for (unsigned int column = 0; column < m_columns; column++) {
            unsigned int at = (m_rows - row - 1) * m_columns + column;
            m_tiles[at] = new CUnkBitmapTile(x, y, p_widths->m_items[column], p_heights->m_items[row]);
            CUnkBitmapTile* tile = m_tiles[at];
            Unk0x0048b160(m_source, tile->m_surface, tile->m_x, tile->m_y);
            x += p_widths->m_items[column];
        }
        y += p_heights->m_items[row];
    }
}

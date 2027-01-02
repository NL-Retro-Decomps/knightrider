// Reading how the texture of an effect jumps between the tiles of a picture. The setting names are the program's texts, all
// other names are ours. CONFIRMED: the class is the game's CEffectTextureJitter. 0x004f6ed0 makes the object with 0x004f9870,
// which sets the table of that class (0x00614858), and calls 0x004f9a00 on it.

#include "davi_array.h"
#include "ini_file.h"

struct CUnkTilePlace {
    float m_u; // 0x00
    float m_v; // 0x04
};

// The places in the picture of the four corners of a square. CUnkRowState of row_of_states_reset.cpp, which has the whole
// picture as the only tile.
struct CUnkTextureTile {
    CUnkTilePlace m_corners[4]; // 0x00
};

// As DaviArray, with the growth in place.
class CUnkTextureTiles {
public:
    __forceinline int NextCapacity(int p_count) const
    {
        int capacity = m_count + (m_count > p_count ? m_count : p_count);
        if (capacity > 0x3ffffff) {
            capacity = 0x3ffffff;
        }
        return capacity;
    }
    __forceinline void Reserve(int p_capacity)
    {
        CUnkTextureTile* items = (CUnkTextureTile*) operator new(p_capacity * sizeof(CUnkTextureTile));
        CUnkTextureTile* to = items;
        CUnkTextureTile* end = m_items + m_count;
        for (CUnkTextureTile* from = m_items; from != end; from++) {
            new (to) CUnkTextureTile(*from);
            to++;
        }
        operator delete(m_items);
        m_items = items;
        m_capacity = p_capacity;
    }
    __forceinline void Add(const CUnkTextureTile& p_item)
    {
        if (m_count + 1 > m_capacity) {
            Reserve(NextCapacity(1));
        }
        new (m_items + m_count) CUnkTextureTile(p_item);
        m_count++;
    }
    int Count() const { return m_count; }

    CUnkTextureTile* m_items; // 0x00
    int m_count;              // 0x04
    int m_capacity;           // 0x08
};

class CUnk0x004f99e0 {
public:
    void Unk0x004f98e0(); // row_of_states_reset.cpp: makes the whole picture the only tile
};

class CUnkJitterSettings {
public:
    void Unk0x004f9a00(IniSection* p_section);

    char m_unk0x00[0x08];
    int m_kind;                         // 0x08: "TextureJitter"
    float m_minTime;                    // 0x0c
    float m_maxTime;                    // 0x10
    CUnkTextureTiles m_tiles;           // 0x14
};

// Adds a tile for each place in a grid of UVTilesX by UVTilesY, which fills the part of the picture from UVMin to UVMax with a
// margin around every tile. Without any tile the whole picture becomes the only one.
// Quirk of the original: that tile (0x004f98e0) has its first two corners at v = 1, those of the grid have them at the lowest v.
// So it is upside down compared with a grid of one tile.
// The counts as variables inside the loops, and the order in which the corners are filled, were found by trying.
// FUNCTION: KNIGHTRIDER 0x004f9a00
void CUnkJitterSettings::Unk0x004f9a00(IniSection* p_section)
{
    int kind = p_section->GetInt("TextureJitter", m_kind);
    if (kind < 0 || kind >= 4) {
        kind = 0;
    }
    m_kind = kind;
    m_minTime = p_section->GetFloat("MinTextureJitterTime", m_minTime);
    m_maxTime = p_section->GetFloat("MaxTextureJitterTime", m_maxTime);
    float marginX = p_section->GetFloat("UVMarginX", 0.05f);
    float marginY = p_section->GetFloat("UVMarginY", 0.05f);
    int tilesX = static_cast<int>(p_section->GetFloat("UVTilesX", 1.0f));
    int tilesY = static_cast<int>(p_section->GetFloat("UVTilesY", 1.0f));
    float minX = p_section->GetFloat("UVMinX", 0.0f);
    float maxX = p_section->GetFloat("UVMaxX", 1.0f);
    float minY = p_section->GetFloat("UVMinY", 0.0f);
    float maxY = p_section->GetFloat("UVMaxY", 1.0f);
    for (int i = 0; i < tilesX; i++) {
        float countX = static_cast<float>(tilesX);
        float width = (maxX - minX - (tilesX + 1) * marginX) / countX;
        float left = i * (width + marginX) + minX + marginX;
        float right = left + width;
        for (int j = 0; j < tilesY; j++) {
            float countY = static_cast<float>(tilesY);
            float height = (maxY - minY - (tilesY + 1) * marginY) / countY;
            float top = j * (height + marginY) + minY + marginY;
            float bottom = top + height;
            CUnkTextureTile tile;
            tile.m_corners[0].m_u = left;
            tile.m_corners[0].m_v = top;
            tile.m_corners[2].m_u = left;
            tile.m_corners[2].m_v = bottom;
            tile.m_corners[1].m_u = right;
            tile.m_corners[1].m_v = top;
            tile.m_corners[3].m_u = right;
            tile.m_corners[3].m_v = bottom;
            m_tiles.Add(tile);
        }
    }
    if (m_tiles.Count() == 0) {
        reinterpret_cast<CUnk0x004f99e0*>(this)->Unk0x004f98e0();
    }
}

// Sets the corners, texture places and colour of one quad of a set. All names are ours.

struct CUnkQuadPoint {
    float x;
    float y;
    float z;
};

struct CUnkQuadUV {
    float u;
    float v;
};

struct CUnkQuadColor {
    float r;
    float g;
    float b;
    float a;
};

struct CUnkQuadStripData {
    char m_unk0x00[0x1c];
    CUnkQuadPoint* m_points; // 0x1c
    char m_unk0x20[0x24 - 0x20];
    CUnkQuadColor* m_colors; // 0x24
    CUnkQuadUV* m_uvs;       // 0x28
    char m_unk0x2c[0x2e - 0x2c];
    unsigned short m_changed; // 0x2e
};

struct CUnkQuadStrip {
    char m_unk0x00[0xe8];
    CUnkQuadStripData* m_data; // 0xe8
};

struct CUnkQuadArrays {
    char m_unk0x00[0x10];
    CUnkQuadPoint* m_points; // 0x10
    CUnkQuadUV* m_uvs;       // 0x14
    CUnkQuadColor* m_colors; // 0x18
    unsigned short m_changed; // 0x1c
};

struct CUnkQuadEntry {
    CUnkQuadArrays* m_arrays; // 0x00
    CUnkQuadStrip* m_strip;   // 0x04
    bool m_shown;             // 0x08
};

class CUnkQuadSet {
public:
    void Unk0x00487870(
        const CUnkQuadPoint* p_points,
        const CUnkQuadUV* p_uvs,
        CUnkQuadColor p_color,
        int p_index,
        bool p_shown);

    char m_unk0x00[0x5c];
    CUnkQuadEntry* m_entries; // 0x5c
    char m_unk0x60[0x70 - 0x60];
    int m_kind; // 0x70
};

// FUNCTION: KNIGHTRIDER 0x00487870
void CUnkQuadSet::Unk0x00487870(
    const CUnkQuadPoint* p_points,
    const CUnkQuadUV* p_uvs,
    CUnkQuadColor p_color,
    int p_index,
    bool p_shown)
{
    switch (m_kind) {
    case 1: {
        CUnkQuadStrip* strip = m_entries[p_index].m_strip;
        CUnkQuadUV* uvs = strip->m_data->m_uvs;
        CUnkQuadPoint* points = strip->m_data->m_points;
        CUnkQuadColor* colors = strip->m_data->m_colors;
        points[0] = p_points[0];
        points[1] = p_points[1];
        points[3] = p_points[2];
        points[2] = p_points[3];
        uvs[0] = p_uvs[0];
        uvs[1] = p_uvs[1];
        uvs[3] = p_uvs[2];
        uvs[2] = p_uvs[3];
        colors[0] = p_color;
        colors[1] = p_color;
        colors[3] = p_color;
        colors[2] = p_color;
        strip->m_data->m_changed = 0xffff;
        m_entries[p_index].m_shown = p_shown;
        break;
    }
    case 0: {
        CUnkQuadArrays* arrays = m_entries[p_index].m_arrays;
        CUnkQuadPoint* points = arrays->m_points;
        CUnkQuadUV* uvs = arrays->m_uvs;
        CUnkQuadColor* colors = arrays->m_colors;
        points[0] = p_points[0];
        points[1] = p_points[1];
        points[2] = p_points[2];
        points[3] = p_points[3];
        uvs[0] = p_uvs[0];
        uvs[1] = p_uvs[1];
        uvs[2] = p_uvs[2];
        uvs[3] = p_uvs[3];
        colors[0] = p_color;
        colors[1] = p_color;
        colors[2] = p_color;
        colors[3] = p_color;
        arrays->m_changed = 0xffff;
        m_entries[p_index].m_shown = p_shown;
        break;
    }
    }
}

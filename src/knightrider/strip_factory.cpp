// Makes a strip of up to 128 points, filled from a source. All names but CTriStrip are ours.

#include <string.h>

class CTriStrip {
public:
    CTriStrip(void* p_a, void* p_b, void* p_c, void* p_d, unsigned short p_triangles); // strip_and_sun_makers.cpp

    char m_unk0x00[0x110];
};

class CUnkGrower {
public:
    void Unk0x004ff900(int p_unk); // medium_passers.cpp
};

struct CUnkTriple3 {
    float x;
    float y;
    float z;
};

struct CUnkStripColor {
    CUnkStripColor() : r(0), g(0), b(0), a(0) {}
    CUnkStripColor(float p_r, float p_g, float p_b, float p_a) : r(p_r), g(p_g), b(p_b), a(p_a) {}

    float r;
    float g;
    float b;
    float a;
};

struct CUnkStripUV {
    void Set(float p_u, float p_v)
    {
        u = p_u;
        v = p_v;
    }

    float u;
    float v;
};

// How strong the strip is at most.
// GLOBAL: KNIGHTRIDER 0x00614950
extern const float g_unk0x00614950 = 0.4333333f;

extern CUnkTriple3 g_unk0x0065ce60; // the zero vector, defined in small_vectors.cpp

struct CUnkStripData {
    char m_unk0x00[0x1c];
    CUnkTriple3* m_points; // 0x1c
    char m_unk0x20[0x24 - 0x20];
    CUnkStripColor* m_colors; // 0x24
    CUnkStripUV* m_uvs;       // 0x28
};

struct CUnkStripSource {
    char m_unk0x00[0xe8];
    CUnkStripData* m_data; // 0xe8
};

// Copies the points, colours and texture places of a strip, or lays out a new one.
// FUNCTION: KNIGHTRIDER 0x005005e0
void Unk0x005005e0(int p_points, int p_colors, int p_uvs, int p_source, int p_count)
{
    CUnkTriple3* points = reinterpret_cast<CUnkTriple3*>(p_points);
    CUnkStripColor* colors = reinterpret_cast<CUnkStripColor*>(p_colors);
    CUnkStripUV* uvs = reinterpret_cast<CUnkStripUV*>(p_uvs);
    CUnkStripSource* source = reinterpret_cast<CUnkStripSource*>(p_source);
    if (p_count > 128) {
        p_count = 128;
    }
    if (source) {
        memcpy(points, source->m_data->m_points, p_count * sizeof(CUnkTriple3));
        memcpy(colors, source->m_data->m_colors, p_count * sizeof(CUnkStripColor));
        memcpy(uvs, source->m_data->m_uvs, p_count * sizeof(CUnkStripUV));
        return;
    }
    CUnkStripColor fading(0, 0, 0, 0);
    CUnkStripColor full(0, 0, 0, g_unk0x00614950);
    int fade = p_count / 8;
    for (int i = 0; i < p_count; i++) {
        points[i] = g_unk0x0065ce60;
        int pair = i / 2;
        if (pair < fade) {
            colors[i] = fading;
            colors[i].a = static_cast<float>(pair) / fade * g_unk0x00614950;
        }
        else {
            colors[i] = full;
        }
        if (i % 2) {
            uvs[i].Set(1.0f, 0.0f);
        }
        else {
            uvs[i].Set(1.0f, 1.0f);
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x005007e0
CTriStrip* Unk0x005007e0(void* p_source)
{
    CUnkTriple3* points = new CUnkTriple3[128];
    CUnkStripColor* colors = new CUnkStripColor[128];
    CUnkStripUV* uvs = new CUnkStripUV[128];
    Unk0x005005e0(
        reinterpret_cast<int>(points),
        reinterpret_cast<int>(colors),
        reinterpret_cast<int>(uvs),
        reinterpret_cast<int>(p_source),
        128);
    CTriStrip* strip = new CTriStrip(points, 0, colors, uvs, 126);
    reinterpret_cast<CUnkGrower*>(strip)->Unk0x004ff900(0);
    return strip;
}

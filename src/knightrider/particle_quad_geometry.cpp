// The geometry data that a particle system draws with: strips of two triangles, one for each particle, and loose
// triangles for the trails of the particles. 0x004f43f0 makes both; the triangles only when there are settings of trails.
// NiTriShapeData and NiTriStripsData are names of the engine (CONFIRMED: 0x0043e100 and 0x0043e1f0 register 0x005adbd0
// and 0x005b03a0 under these names, and those store the same vtables as the constructors, 0x0061af70 and 0x0061b10c);
// the others are ours.

#include <string.h>

struct CUnkVector3 {
    CUnkVector3() {}

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkVector4 {
    CUnkVector4() : m_x(0.0f), m_y(0.0f), m_z(0.0f), m_w(0.0f) {}
    CUnkVector4(float p_x, float p_y, float p_z, float p_w) : m_x(p_x), m_y(p_y), m_z(p_z), m_w(p_w) {}

    float m_x;
    float m_y;
    float m_z;
    float m_w;
};

struct CUnkPicturePlace {
    CUnkPicturePlace() {}
    CUnkPicturePlace(float p_u, float p_v) : m_u(p_u), m_v(p_v) {}

    float m_u;
    float m_v;
};

// The engine's own, so only declared to be called.
class NiTriShapeData {
public:
    NiTriShapeData(unsigned short p_points, CUnkVector3* p_places, CUnkVector3* p_normals, CUnkVector4* p_colours,
        CUnkPicturePlace* p_pictures, unsigned short p_triangles, unsigned short* p_corners); // 0x005ad980
    virtual ~NiTriShapeData();

    char m_unk0x04[0x4c - 0x04];
};

class NiTriStripsData {
public:
    NiTriStripsData(unsigned short p_points, CUnkVector3* p_places, CUnkVector3* p_normals, CUnkVector4* p_colours,
        CUnkPicturePlace* p_pictures, unsigned short p_triangles, unsigned short p_strips, unsigned short* p_lengths,
        unsigned short* p_corners); // 0x005b00c0
    virtual ~NiTriStripsData();

    char m_unk0x04[0x44 - 0x04];
};

// Sets what is there of a number of points: all places at zero, all colours white, and for each four points the four
// corners of a picture. Points left over after the last four get no place in the picture: 0x004f43f0 asks for ten loose
// points, so the last two of those stay unset. That is the original's. That the colours go by number and the pictures
// by pointer was found by trying: only that gives the registers of 0x004f4190.
inline void ClearPoints(CUnkVector3* p_places, CUnkVector4* p_colours, CUnkPicturePlace* p_pictures, int p_points)
{
    if (p_places) {
        memset(p_places, 0, p_points * sizeof(CUnkVector3));
    }
    if (p_colours) {
        for (int k = 0; k < p_points; k++) {
            p_colours[k] = CUnkVector4(1.0f, 1.0f, 1.0f, 1.0f);
        }
    }
    if (p_pictures) {
        CUnkPicturePlace* picture = p_pictures;
        for (int k = 0; k < p_points / 4; k++) {
            *picture++ = CUnkPicturePlace(0.0f, 0.0f);
            *picture++ = CUnkPicturePlace(1.0f, 0.0f);
            *picture++ = CUnkPicturePlace(0.0f, 1.0f);
            *picture++ = CUnkPicturePlace(1.0f, 1.0f);
        }
    }
}

// Makes the data for a number of points and of loose triangles, for the trails (0x004f43f0 keeps it at 0xf4, and
// 0x004f48f0 gives it the ball of the trails). All corners start at the first point. The third argument is not used.
// FUNCTION: KNIGHTRIDER 0x004f3f60
NiTriShapeData* Unk0x004f3f60(int p_points, int p_triangles, int p_unused)
{
    CUnkVector3* places = new CUnkVector3[p_points];
    CUnkVector4* colours = new CUnkVector4[p_points];
    CUnkPicturePlace* pictures = new CUnkPicturePlace[p_points];
    unsigned short* corners = new unsigned short[p_triangles * 3];
    for (int i = 0; i < p_triangles * 3; i++) {
        corners[i] = 0;
    }
    ClearPoints(places, colours, pictures, p_points);
    return new NiTriShapeData(p_points, places, 0, colours, pictures, p_triangles, corners);
}

// Makes the data for a number of strips, each of four points and so of two triangles, for the particles (0x004f43f0
// keeps it at 0xe8).
// FUNCTION: KNIGHTRIDER 0x004f4190
NiTriStripsData* Unk0x004f4190(int p_strips)
{
    int points = p_strips * 4;
    CUnkVector3* places = new CUnkVector3[points];
    CUnkVector4* colours = new CUnkVector4[points];
    CUnkPicturePlace* pictures = new CUnkPicturePlace[points];
    int triangles = p_strips * 2;
    unsigned short* lengths = new unsigned short[p_strips];
    for (int i = 0; i < p_strips; i++) {
        lengths[i] = 4;
    }
    unsigned short* corners = new unsigned short[points];
    for (int j = 0; j < points; j++) {
        corners[j] = j;
    }
    ClearPoints(places, colours, pictures, points);
    return new NiTriStripsData(points, places, 0, colours, pictures, triangles, p_strips, lengths, corners);
}

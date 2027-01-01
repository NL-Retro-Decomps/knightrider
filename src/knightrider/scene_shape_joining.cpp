// Making one shape of the shapes in a row. All names are ours.

#include <string.h>

#include "davi_rc_ptr.h"
#include "davi_string.h"

struct CUnkHullPoint {
    CUnkHullPoint() {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkJoinedPlace {
    CUnkJoinedPlace() {}

    float m_u;
    float m_v;
};

struct CUnkJoinedColour {
    CUnkJoinedColour() : m_r(0.0f), m_g(0.0f), m_b(0.0f), m_a(0.0f) {}

    float m_r;
    float m_g;
    float m_b;
    float m_a;
};

// The points and the triangles of a shape.
class CUnkJoinedData {
public:
    CUnkJoinedPlace* Unk0x0057c510(unsigned short p_set); // the engine's: the places in one set of a texture

    // Used for the sizes of the copies only: found by searching.
    unsigned short Count() const { return m_count; }

    char m_unk0x00[0x08];
    unsigned short m_count; // 0x08
    unsigned short m_sets;  // 0x0a: how many places in a texture a point has
    char m_unk0x0c[0x1c - 0x0c];
    CUnkHullPoint* m_points;     // 0x1c
    CUnkHullPoint* m_normals;    // 0x20
    CUnkJoinedColour* m_colours; // 0x24
    CUnkJoinedPlace* m_places;   // 0x28
    char m_unk0x2c[0x34 - 0x2c];
    unsigned short m_triangles; // 0x34
    unsigned int m_cornerCount; // 0x38
    unsigned short* m_corners;  // 0x3c
};

class CUnkPlainCounted {
public:
    virtual ~CUnkPlainCounted();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkCarriedSet {
public:
    void Unk0x0043b270(CDaviRCPtr<CUnkPlainCounted> p_value); // leaf_methods_three.cpp: puts one in

    CDaviRCPtr<CUnkPlainCounted> Item() const { return m_item; }

    CUnkPlainCounted* m_item; // 0x00
    CUnkCarriedSet* m_next;   // 0x04
};

// As in shadow_hulls.cpp.
class CUnkHullShape {
public:
    CUnkHullShape(unsigned short p_count, CUnkHullPoint* p_points, CUnkHullPoint* p_normals, void* p_colours,
        void* p_texture, unsigned short p_triangles, unsigned short* p_corners); // 0x005ac830
    virtual void V00();

    char m_unk0x04[0xbc - 0x04];
    CUnkCarriedSet m_properties; // 0xbc
    char m_unk0xc4[0xe8 - 0xc4];
    CUnkJoinedData* m_data; // 0xe8
    char m_unk0xec[0x100 - 0xec];
};

class CUnkShapeNode {
public:
    void Unk0x005ace10(int p_unk); // shape_steps.cpp: the engine's
    void Unk0x005acd30();          // shape_steps.cpp: the engine's
};

// The children of a group.
struct CUnkJoinedRow {
    int m_unk0x00;
    CUnkHullShape** m_items; // 0x04
    int m_unk0x08;
    unsigned int m_size; // 0x0c
};

// Makes one shape of all the shapes in a row. What the first shape has decides what the new one gets: the bits of the
// flags say what may be taken along (2 the normals, 4 the places in a texture, 8 the properties, 16 the colours).
// The names of what was left out are collected in a text, with which nothing is done.
// The sums allCorners, allPoints and total are not used; the original has them too. The order of the sums at the top, and
// one variable for the number of corners and the place to put the next, were found by searching.
// FUNCTION: KNIGHTRIDER 0x0048eb50
void* Unk0x0048eb50(CUnkJoinedRow* p_row, int p_value)
{
    bool withNormals = (p_value & 2) != 0;
    bool withPlaces = (p_value & 4) != 0;
    bool withProperties = (p_value & 8) != 0;
    bool withColours = (p_value & 16) != 0;
    int total = 0;
    DaviString left;
    unsigned short cornerCount = 0;
    unsigned short count = 0;
    unsigned short triangles = 0;
    CUnkHullShape* first = p_row->m_items[0];
    int allPoints = 0;
    int allCorners = 0;
    unsigned int i;
    for (i = 0; i < p_row->m_size; i++) {
        CUnkHullShape* shape = p_row->m_items[i];
        count += shape->m_data->m_count;
        allPoints += shape->m_data->m_count;
        triangles += shape->m_data->m_triangles;
        unsigned int n = shape->m_data->m_cornerCount;
        cornerCount += n;
        allCorners += n;
    }
    unsigned short* corners = new unsigned short[cornerCount];
    CUnkHullPoint* points = 0;
    if (first->m_data->m_points) {
        points = new CUnkHullPoint[count];
    }
    CUnkHullPoint* normals = 0;
    if (first->m_data->m_normals) {
        if (withNormals) {
            normals = new CUnkHullPoint[count];
        }
        else {
            left += "Normals ";
        }
    }
    CUnkJoinedPlace* places = 0;
    int sets = 0;
    if (first->m_data->m_places) {
        if (withPlaces) {
            sets = first->m_data->m_sets;
            places = new CUnkJoinedPlace[count * sets];
        }
        else {
            left += "UVs ";
        }
    }
    CUnkJoinedColour* colours = 0;
    if (first->m_data->m_colours) {
        if (withColours) {
            colours = new CUnkJoinedColour[count];
        }
        else {
            left += "Colors ";
        }
    }
    unsigned short at = 0;
    cornerCount = 0;
    for (i = 0; i < p_row->m_size; i++) {
        CUnkHullShape* shape = p_row->m_items[i];
        if (points) {
            memcpy(points + at, shape->m_data->m_points, shape->m_data->Count() * sizeof(CUnkHullPoint));
        }
        if (normals) {
            memcpy(normals + at, shape->m_data->m_normals, shape->m_data->Count() * sizeof(CUnkHullPoint));
        }
        if (places) {
            // As in the original, a shape with fewer sets than the first is not expected: 0x0057c510 gives 0 then, and
            // that is copied from.
            for (unsigned int set = 0; set < first->m_data->m_sets; set++) {
                memcpy(places + set * count + at, shape->m_data->Unk0x0057c510(set),
                    shape->m_data->Count() * sizeof(CUnkJoinedPlace));
            }
        }
        if (colours) {
            memcpy(colours + at, shape->m_data->m_colours, shape->m_data->Count() * sizeof(CUnkJoinedColour));
        }
        unsigned short* from = shape->m_data->m_corners;
        for (unsigned int c = 0; c < shape->m_data->m_cornerCount; c++) {
            corners[cornerCount++] = from[c] + at;
        }
        at += shape->m_data->m_count;
        total += shape->m_data->m_count;
    }
    CUnkHullShape* joined = new CUnkHullShape(count, points, normals, colours, places, triangles, corners);
    joined->m_data->m_sets = sets;
    reinterpret_cast<CUnkShapeNode*>(joined)->Unk0x005ace10(0);
    reinterpret_cast<CUnkShapeNode*>(joined)->Unk0x005acd30();
    if (withProperties) {
        for (CUnkCarriedSet* link = &first->m_properties; link; link = link->m_next) {
            CUnkPlainCounted* property = link->Item().Get();
            if (property) {
                joined->m_properties.Unk0x0043b270(property);
            }
        }
    }
    else {
        left += "Props ";
    }
    return joined;
}

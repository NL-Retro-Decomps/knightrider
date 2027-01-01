// Moves the points and the colours of a car's part between two shapes, by how strongly the spots light each point; one
// part each time. The program's names (from its RTTI) near this function are CVehicleLighting and
// CVehicleMorphObjectIterator; all names here are ours.

#include "vehicle_morph_part.h"

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkTriple3 operator+(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }
    CUnkTriple3 operator-(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    CUnkTriple3 operator*(float p_factor) const
    {
        return CUnkTriple3(m_x * p_factor, m_y * p_factor, m_z * p_factor);
    }

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkQuad {
    CUnkQuad() : m_a(0.0f), m_b(0.0f), m_c(0.0f), m_d(0.0f) {}
    CUnkQuad(float p_a, float p_b, float p_c, float p_d) : m_a(p_a), m_b(p_b), m_c(p_c), m_d(p_d) {}

    float m_a;
    float m_b;
    float m_c;
    float m_d;
};

class CUnk0x00502af0 {
public:
    CUnk0x00502af0(); // leaf_methods_three.cpp

    bool m_unk0x00; // 0x00
    char m_unk0x01[0x09 - 0x01];
    bool m_full; // 0x09
    char m_unk0x0a[0x1c - 0x0a];
};

extern CUnk0x00502af0* g_unk0x0065bcc8; // twin_copies.cpp
CUnk0x00502af0* Unk0x0050a600();        // twin_copies.cpp
bool Unk0x00512b90(float p_time);       // name_table_lookups.cpp

static inline CUnk0x00502af0* Options()
{
    if (!g_unk0x0065bcc8) {
        g_unk0x0065bcc8 = new CUnk0x00502af0;
    }
    return g_unk0x0065bcc8;
}

// The data of a geometry.
class CUnkLitData {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30();
    virtual void V34();

    int m_refs;             // 0x04
    unsigned short m_count; // 0x08
    char m_unk0x0a[0x1c - 0x0a];
    CUnkTriple3* m_points; // 0x1c
    int m_unk0x20;
    CUnkQuad* m_colours; // 0x24
    char m_unk0x28[0x2e - 0x28];
    unsigned short m_changed; // 0x2e
};

struct CUnkLitNode {
    char m_unk0x00[0x50];
    CUnkTriple3 m_place; // 0x50
    char m_unk0x5c[0xe8 - 0x5c];
    CUnkLitData* m_data; // 0xe8
};

// SIZE 0x2c
struct CUnkLitPart {
    bool m_hasColours;   // 0x00
    int m_scale;         // 0x04
    bool m_waiting;      // 0x08
    int m_unk0x0c;
    CUnkLitNode* m_from;  // 0x10
    CUnkLitNode* m_full;  // 0x14
    CUnkLitNode* m_shown; // 0x18
    char m_unk0x1c[0x2c - 0x1c];
};

struct CUnkSpotPoint;

class CUnkLightSpots {
public:
    float Unk0x00512840(const CUnkSpotPoint* p_point); // light_spot_strength.cpp
};

class CUnkBlended {
public:
    // leaf_methods_three.cpp has this one as a function without an object. The caller here does load ecx
    // (0x00512c20), so LIKELY it is a method that does not use its object.
    void Unk0x00512990(CUnkTriple3* p_result, const CUnkTriple3& p_from, const CUnkTriple3& p_to, float p_part);
    void Unk0x00512a10(CUnkQuad* p_result, const CUnkQuad& p_from, const CUnkQuad& p_to,
        float p_part); // four_value_blend.cpp
};

class CUnkScales {
public:
    void Unk0x00512b20(float* p_vector, int p_index) const; // leaf_methods_four.cpp
};

class CLeaf0x00513200 {
public:
    void Unk0x00513200(); // leaf_getters_100d.cpp
};

inline CUnkLitPart& CUnkRepeated::Part()
{
    return m_parts.m_items[m_index];
}

// The value is a time (a float), which the caller only passes on.
// Does not match yet: the original has the pointers to the points and to the colours in each other's registers.
// FUNCTION: KNIGHTRIDER 0x00512c20
void CUnkRepeated::Unk0x00512c20(int p_value)
{
    CUnkQuad colour;
    if (Part().m_waiting && Unk0x00512b90(reinterpret_cast<float&>(p_value))) {
        CUnkTriple3* from = Part().m_from->m_data->m_points;
        CUnkTriple3* full;
        if (Unk0x0050a600()->m_full) {
            full = Part().m_full->m_data->m_points;
        }
        CUnkTriple3* shown = Part().m_shown->m_data->m_points;
        int count = Part().m_from->m_data->m_count;
        CUnkQuad* fromColours;
        CUnkQuad* fullColours;
        CUnkQuad* shownColours;
        if (Part().m_hasColours) {
            fromColours = Part().m_from->m_data->m_colours;
            if (Options()->m_full) {
                fullColours = Part().m_full->m_data->m_colours;
            }
            shownColours = Part().m_shown->m_data->m_colours;
        }
        for (int i = 0; i < count; i++) {
            const CUnkTriple3& place = Part().m_shown->m_place;
            CUnkTriple3 point = from[i] + place;
            float light =
                reinterpret_cast<CUnkLightSpots*>(this)->Unk0x00512840(reinterpret_cast<CUnkSpotPoint*>(&point));
            CUnkTriple3 target;
            if (Options()->m_full) {
                target = full[i];
            }
            else {
                target = (from[i] - place) * 0.9f + place;
            }
            reinterpret_cast<CUnkBlended*>(this)->Unk0x00512990(&shown[i], from[i], target, light);
            if (Part().m_hasColours) {
                if (Options()->m_full) {
                    colour = fullColours[i];
                }
                else {
                    float grey = 1.0f - light * 0.8f;
                    if (grey > 1.0f) {
                        grey = 1.0f;
                    }
                    else if (grey < 0.0f) {
                        grey = 0.0f;
                    }
                    colour = CUnkQuad(grey, grey, grey, 0.0f);
                }
                reinterpret_cast<CUnkBlended*>(this)->Unk0x00512a10(&shownColours[i], fromColours[i], colour, light);
                int scale = Part().m_scale;
                if (scale >= 0 && scale < m_scaleCount) {
                    reinterpret_cast<CUnkScales*>(this)->Unk0x00512b20(&shownColours[i].m_a, scale);
                }
            }
        }
        CUnkLitData* data = Part().m_shown->m_data;
        if (Options()->m_unk0x00) {
            data->V34();
        }
        data->m_changed |= 7;
        Part().m_waiting = false;
    }
    reinterpret_cast<CLeaf0x00513200*>(this)->Unk0x00513200();
}

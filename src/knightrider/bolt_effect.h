#ifndef BOLT_EFFECT_H
#define BOLT_EFFECT_H

// The bolt effect: its path and its skins, which are strips of triangles along the path. CEffectBolt and NiTriStrips
// are the game's names (from its RTTI); members, functions and the other names are ours.

#include "corona_and_bolt_nodes.h"
#include "davi_array.h"

class CDaviIniFile;

struct CUnkVector3 {
    CUnkVector3() {}
    CUnkVector3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkVector3 operator+(const CUnkVector3& p_other) const
    {
        return CUnkVector3(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }
    CUnkVector3 operator*(float p_scale) const
    {
        return CUnkVector3(m_x * p_scale, m_y * p_scale, m_z * p_scale);
    }

    float m_x;
    float m_y;
    float m_z;
};

// A point of the bolt, relative to the straight line between its ends.
struct CUnkBoltPoint {
    float m_aside; // 0x00
    float m_along; // 0x04: in steps, so that point i is near i
    bool m_rising; // 0x08: whether the point moves to the positive side
};

struct CUnkBall {
    CUnkVector3 m_centre; // 0x00
    float m_radius;       // 0x0c
};

struct CUnkCarriedList;

struct CUnkSkinMesh {
    char m_unk0x00[0x08];
    unsigned short m_count; // 0x08
    CUnkBall m_ball;        // 0x0c
    CUnkVector3* m_places;  // 0x1c
    char m_unk0x20[0x2e - 0x20];
    unsigned short m_changed; // 0x2e
};

class NiNode;

// The counted pointer to a node, whose constructor is a call (leaf_getters_100c.cpp).
template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // 0x00490050

    NiNode* m_object;
};

typedef void (CUnkCarriedSet::*CUnkAddProperty)(CDaviRCPtr<NiNode>);

class NiTriStrips {
public:
    NiTriStrips(unsigned short p_points, void* p_a, void* p_b, void* p_c, void* p_d, unsigned short p_triangles,
        unsigned short p_strips, short* p_lengths, unsigned short* p_indices); // strip_and_sun_makers.cpp
    virtual ~NiTriStrips();

    void Hide(bool p_hidden)
    {
        if (p_hidden) {
            m_flags |= 1;
        }
        else {
            m_flags &= ~1;
        }
    }

    // The cast only changes the type of the argument. The counted pointer is then made by the constructor at
    // 0x00490050, which the original calls here; that of CDaviRCPtr<CUnkPlainCounted> would be put in place.
    void AddProperty(NiProperty* p_property)
    {
        (m_properties.*reinterpret_cast<CUnkAddProperty>(&CUnkCarriedSet::Unk0x0043b270))(
            reinterpret_cast<NiNode*>(p_property));
    }

    char m_unk0x04[0x14 - 0x04];
    unsigned short m_flags;   // 0x14
    CUnkSceneParent* m_owner; // 0x18
    char m_unk0x1c[0xbc - 0x1c];
    CUnkCarriedSet m_properties; // 0xbc
    char m_unk0xc0[0xe8 - 0xc0];
    CUnkSkinMesh* m_mesh; // 0xe8
    char m_unk0xec[0x100 - 0xec];
};

struct CUnkSkinSource {
    char m_unk0x00[0xe4];
    CUnkCarriedList** m_children; // 0xe4
    int m_unk0xe8;
    unsigned int m_childCount; // 0xec
};

class CUnkShapePtr : public CUnkOwnPointer {
public:
    void operator=(CUnkOwnCounted* p_object) { CUnkOwnPointer::operator=(p_object); }
    bool operator==(CUnkOwnCounted* p_object) const { return m_object == p_object; }
};

struct CUnkBoltSkin {
    NiTriStrips* Shape() const { return reinterpret_cast<NiTriStrips*>(m_shape.m_object); }

    CUnkSkinSource* m_source; // 0x00: the node whose properties the skin takes
    CUnkShapePtr m_shape;     // 0x04
    bool m_shown;             // 0x08: whether it has been shown yet; the next skin waits for it (0x004ed060)
    float m_elapsed;          // 0x0c
    int m_unk0x10;
    float m_frequency; // 0x14
};

class CEffectBolt {
public:
    void Unk0x004eca10(void* p_state, CDaviIniFile* p_file); // bolt_skins_reading.cpp
    void Unk0x004ecc40(float p_time, const CUnkVector3& p_from, const CUnkVector3& p_to, const CUnkVector3& p_line,
        const CUnkVector3& p_side);
    void Unk0x004ed060(
        float p_time, const CUnkVector3& p_from, const CUnkVector3& p_to, const CUnkVector3& p_view);
    // Works the corners out along the path.
    void Unk0x004edd20(CUnkVector3* p_places, const DaviArray<CUnkVector3>& p_path, const CUnkVector3& p_view);

    char m_unk0x00[0xd8];
    CUnkSceneParent* m_node; // 0xd8
    float m_elapsed;         // 0xdc
    char m_unk0xe0[0xe8 - 0xe0];
    CUnkBoltSkin* m_skins; // 0xe8
    int m_skinCount;       // 0xec
    int m_unk0xf0;
    DaviArray<CUnkBoltPoint> m_points;  // 0xf4: as shown
    DaviArray<CUnkBoltPoint> m_targets; // 0x100: where they go
    DaviArray<CUnkVector3> m_path;      // 0x10c
    // The settings of the section "BOLT": 0x004ebea0 has them read from 0x118 on, by 0x004ec1b0 and 0x004ec1d0.
    float m_amplitude; // 0x118: "Amplitude1", how far a point goes aside
    float m_shift;     // 0x11c: "Amplitude2", how far it goes along the line
    float m_width;     // 0x120: "Width"
    float m_frequency; // 0x124
    int m_pointCount;  // 0x128
    bool m_adjust;     // 0x12c: "AdjustJointLength"
    bool m_single;     // 0x12d: one strip, or one for each part of the path
    bool m_smooth;     // 0x12e
    int m_wantedSkins; // 0x130: "NrSkins"
};

#endif

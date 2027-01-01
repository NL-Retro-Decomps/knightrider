#ifndef VEHICLE_MORPH_PART_H
#define VEHICLE_MORPH_PART_H

// A vehicle that morphs, and one part of it: its shape as it is, the fully damaged one, and the one that is shown, which
// lit_part_morphing.cpp moves between the two. NiNode is the engine's name, the others are ours.

#include "davi_rc_ptr.h"

class DaviString;

// The type of an engine object.
class CUnkRtti {
public:
    const char* m_name;
    const CUnkRtti* m_base; // 0x04
};

// A node of the scene. STRONGLY SUPPORTED: 0x00512470 passes on to itself only the children of the type 0x0065cdb0, which
// 0x00580750 gives the name "NiNode", and looks for their children at 0xe4. The children that 0x00512070 picks are of the
// type 0x0065cd78, "NiGeometry" (0x0057b1a0); they are passed on as NiNode too, as what the two share is not described here.
// Counted by itself: its release does not mark the count.
class NiNode {
public:
    virtual ~NiNode();
    virtual const CUnkRtti* Kind() const; // vtable+0x04
    virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4c();
    virtual NiNode* V50(const char* p_name); // vtable+0x50: LIKELY finds the node with the name

    bool IsKindOf(const void* p_kind) const
    {
        for (const CUnkRtti* kind = Kind(); kind; kind = kind->m_base) {
            if (kind == p_kind) {
                return true;
            }
        }
        return false;
    }
    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0x18 - 0x08];
    NiNode* m_parent; // 0x18
    char m_unk0x1c[0xe4 - 0x1c];
    NiNode** m_children; // 0xe4
    int m_unk0xe8;
    unsigned int m_size; // 0xec
};

// Three numbers; the name is that of its constructor in tiny_methods.cpp.
struct CUnkThree {
    CUnkThree() {}
    CUnkThree(float p_x, float p_y, float p_z); // 0x0041fcd0

    __forceinline CUnkThree operator+(const CUnkThree& p_other) const
    {
        return CUnkThree(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

// The same with the constructor in place. The original calls it where a sum is made and has it in place elsewhere.
struct CUnkThreeInPlace : public CUnkThree {
    CUnkThreeInPlace(float p_x, float p_y, float p_z)
    {
        m_x = p_x;
        m_y = p_y;
        m_z = p_z;
    }
};

// The name is that of rotation_results.cpp; the functions are the engine's own. vehicle_lighting.h has the numbers alone,
// as CUnkTurnValues.
struct CUnkTurn {
    CUnkTurn() {}

    CUnkTurn Unk0x005b2c70(const CUnkTurn& p_other) const;   // this * other
    CUnkThree Unk0x005b2e00(const CUnkThree& p_point) const; // turns a point
    CUnkTurn Unk0x005b32d0(const CUnkTurn& p_other) const;   // this, with its rows and columns exchanged, * other

    float m_entry[3][3]; // 0x00
};

struct CUnkMorphShapeData {
    char m_unk0x00[0x08];
    unsigned short m_count; // 0x08
    char m_unk0x0a[2];
    char m_bound[0x10];        // 0x0c
    CUnkThree* m_points;       // 0x1c
    CUnkThree* m_normals;      // 0x20: LIKELY, since they are turned but not moved (0x00511e7c)
    char m_unk0x24[0x2e - 0x24];
    unsigned short m_changed; // 0x2e
};

// Counted by itself: its release does not mark the count.
class CUnkMorphShape {
public:
    virtual ~CUnkMorphShape();
    virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4c();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5c();
    virtual void Unk0x60(float p_time, bool p_all); // vtable+0x60

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }
    CUnkMorphShape* Parent() const { return m_parent; }
    const CUnkTurn& Turn() const { return m_turn; }
    void SetTurn(const CUnkTurn& p_turn) { m_turn = p_turn; }
    void SetPlace(const CUnkThree& p_place) { m_place = p_place; }
    // A point of the shape, as its parent sees it.
    __forceinline CUnkThree Placed(const CUnkThree& p_point) const { return m_place + m_turn.Unk0x005b2e00(p_point); }

    int m_refs; // 0x04
    char m_unk0x08[0x18 - 0x08];
    CUnkMorphShape* m_parent; // 0x18
    char m_unk0x1c[0x2c - 0x1c];
    CUnkTurn m_turn;   // 0x2c
    CUnkThree m_place; // 0x50
    char m_unk0x5c[0xe8 - 0x5c];
    CUnkMorphShapeData* m_data; // 0xe8
};

// One part, 0x2c bytes. The names of the members are those of lit_part_morphing.cpp. Other files have the same object as
// CUnk0x00511a50 (its constructor), CUnkPaired (0x00511f70, 0x00511fa0), CUnkColourChoice (0x00511c70), CUnkSevenHandles (its
// copy at 0x005180d0) and CUnkLitPart: 0x00512150 makes one and calls these functions on it.
class CUnkTextured {
public:
    void Unk0x00511a90(); // leaf_methods_three.cpp
    void Unk0x00511d50(CDaviRCPtr<CUnkMorphShape> p_shape);

    char m_unk0x00[0x10];
    CDaviRCPtr<CUnkMorphShape> m_from;  // 0x10
    CDaviRCPtr<CUnkMorphShape> m_full;  // 0x14
    CDaviRCPtr<CUnkMorphShape> m_shown; // 0x18
};

struct CUnkLitPart;          // lit_part_morphing.cpp: a part
struct CUnkRecord0x005137a0; // vehicle_morph_collecting.cpp: a region

// The two rows, without their functions. The files that add to one use it as a DaviArray of their own.
struct CUnkMorphRegionRow {
    CUnkRecord0x005137a0* m_items; // 0x00
    int m_count;                   // 0x04
    int m_capacity;                // 0x08
};

struct CUnkMorphPartRow {
    CUnkLitPart* m_items; // 0x00
    int m_count;          // 0x04
    int m_capacity;       // 0x08
};

// What a vehicle morphs with: its three models, their parts, and the regions that morph. Other files have the same object as
// CUnkSortedEntries (0x00513130), CUnkLightSpots (0x00512840) and CUnkScales (0x00512b20): 0x00512150 calls 0x00512070,
// 0x00512470 and 0x00513130 on itself, and 0x00512c20 calls 0x00512840 and 0x00512b20 on itself.
class CUnkRepeated {
public:
    CDaviRCPtr<NiNode> Unk0x00512070(CDaviRCPtr<NiNode> p_root, const DaviString& p_name); // shape_by_name.cpp
    void Unk0x00512150(
        CDaviRCPtr<NiNode> p_from, CDaviRCPtr<NiNode> p_full, CDaviRCPtr<NiNode> p_shown); // vehicle_morph_shapes.cpp
    void Unk0x00512470(CDaviRCPtr<NiNode> p_node);                                          // vehicle_morph_collecting.cpp
    void Unk0x00512c20(int p_value);                                                        // lit_part_morphing.cpp

    CUnkLitPart& Part();

    int m_unk0x00;
    CUnkMorphRegionRow m_spots; // 0x04
    CDaviRCPtr<NiNode> m_from;  // 0x10
    CDaviRCPtr<NiNode> m_full;  // 0x14
    CDaviRCPtr<NiNode> m_shown; // 0x18
    int m_unk0x1c;
    CUnkMorphPartRow m_parts; // 0x20
    float* m_scales;          // 0x2c
    int m_scaleCount;         // 0x30
    int m_unk0x34;
    int m_index; // 0x38: the part that 0x00512c20 works on
};

#endif

// Constructors that had no stub yet. C2DShape and CDaviGameObjectGraphicalVehicleType::CArgs are the game's
// names (from its RTTI; the second is written as one word here); member names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_string.h"
#include "zeroed.h"

extern const float g_unk0x00610d64; // a very large number

struct CUnkTriple3 {
    float m_x;
    float m_y;
    float m_z;
};

struct CUnkMatrix33 {
    float m_values[9];
};

extern CUnkTriple3 g_unk0x0065ce60;   // the zero vector, defined in small_vectors.cpp
extern CUnkMatrix33 g_unk0x0065cee0;  // defined in small_vectors.cpp

// VTABLE: KNIGHTRIDER 0x00610da4
class C2DShape : public CDaviRC {
public:
    C2DShape();

    float m_minX; // 0x08
    float m_maxX; // 0x0c
    float m_minY; // 0x10
    float m_maxY; // 0x14
    DaviArray<int> m_unk0x18;
    DaviArray<int> m_unk0x24;
    int m_unk0x30;
    CUnkTriple3 m_place; // 0x34
    int m_unk0x40;
};

// SYNTHETIC: KNIGHTRIDER 0x00482280
// C2DShape::`scalar deleting destructor'

// An empty shape: the box is turned inside out until a point is added.
// FUNCTION: KNIGHTRIDER 0x00482200
C2DShape::C2DShape()
    : m_minX(g_unk0x00610d64), m_maxX(-g_unk0x00610d64), m_minY(g_unk0x00610d64), m_maxY(-g_unk0x00610d64),
      m_unk0x30(-1),
      m_place(g_unk0x0065ce60),
      m_unk0x40(0)
{
}

// VTABLE: KNIGHTRIDER 0x00614cc8
class CUnkVehicleArgs {
public:
    CUnkVehicleArgs();
    virtual void Unk0x00();

    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    CUnkPreset<int> m_unk0x18;
    int m_unk0x1c;
    CUnkMatrix33 m_rotation; // 0x20
    CUnkTriple3 m_place;     // 0x44
    DaviString m_name;       // 0x50
    bool m_unk0x54;
    bool m_unk0x55;
    bool m_unk0x56;
    bool m_unk0x57;
    bool m_unk0x58;
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004ffa30
CUnkVehicleArgs::CUnkVehicleArgs()
    : m_unk0x04(-1), m_unk0x08(0), m_unk0x0c(0), m_unk0x10(0), m_unk0x14(0), m_unk0x18(2), m_unk0x1c(0),
      m_rotation(g_unk0x0065cee0), m_place(g_unk0x0065ce60), m_unk0x54(true), m_unk0x55(true), m_unk0x56(false),
      m_unk0x57(true), m_unk0x58(false)
{
}
#pragma auto_inline(on)

// VTABLE: KNIGHTRIDER 0x00615bbc
class CAICheapTrafficVehicleArgs : public CUnkVehicleArgs {
public:
    CAICheapTrafficVehicleArgs();

    int m_unk0x5c;
};

// FUNCTION: KNIGHTRIDER 0x00520880
CAICheapTrafficVehicleArgs::CAICheapTrafficVehicleArgs() : m_unk0x5c(-2)
{
    m_unk0x54 = false;
}

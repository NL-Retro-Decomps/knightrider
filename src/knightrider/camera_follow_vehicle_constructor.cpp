// The constructor of the camera that follows a vehicle. The class names are the game's (from its RTTI); the member
// names are ours. The vtable is annotated where the destructor is.

#include "camera_property_static_base.h"

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x;
    float m_y;
    float m_z;
};

extern CUnkTriple3 g_unk0x0065ce60; // the zero vector, defined in small_vectors.cpp

class CDaviCameraPropertyDynamic : public CDaviCameraProperty {
public:
    CDaviCameraPropertyDynamic();
    virtual ~CDaviCameraPropertyDynamic();
};

class CDaviCameraPropertyDynamicFollow : public CDaviCameraPropertyDynamic {
public:
    CDaviCameraPropertyDynamicFollow();
    virtual ~CDaviCameraPropertyDynamicFollow();

    int m_unk0x0c;
};

class CDaviCameraPropertyDynamicFollowOutside : public CDaviCameraPropertyDynamicFollow {
public:
    CDaviCameraPropertyDynamicFollowOutside(); // camera_dynamic_constructors.cpp
    virtual ~CDaviCameraPropertyDynamicFollowOutside();

    CUnkTriple3 m_unk0x10;
    CUnkTriple3 m_unk0x1c;
};

class CAppCameraPropertyFollowVehicle : public CDaviCameraPropertyDynamicFollowOutside {
public:
    CAppCameraPropertyFollowVehicle();
    virtual ~CAppCameraPropertyFollowVehicle();

    int m_first;           // 0x28
    int m_second;          // 0x2c
    CUnkTriple3 m_unk0x30; // 0x30
    CUnkTriple3 m_unk0x3c; // 0x3c
    CUnkTriple3 m_unk0x48; // 0x48
    float m_unk0x54;       // 0x54
    float m_unk0x58;       // 0x58
    int m_unk0x5c;         // 0x5c
    int m_unk0x60;         // 0x60
    bool m_unk0x64;        // 0x64
    float m_unk0x68;       // 0x68
    float m_unk0x6c;       // 0x6c
    CUnkTriple3 m_unk0x70; // 0x70
    CUnkTriple3 m_unk0x7c; // 0x7c
    int m_unk0x88;         // 0x88
    int m_unk0x8c;         // 0x8c
};

// FUNCTION: KNIGHTRIDER 0x00401a00
CAppCameraPropertyFollowVehicle::CAppCameraPropertyFollowVehicle()
    : m_first(0), m_second(0), m_unk0x30(g_unk0x0065ce60), m_unk0x3c(g_unk0x0065ce60), m_unk0x48(g_unk0x0065ce60),
      m_unk0x54(50.0f), m_unk0x58(10.0f), m_unk0x5c(0), m_unk0x64(true), m_unk0x68(10.0f), m_unk0x6c(2.0f),
      m_unk0x70(g_unk0x0065ce60), m_unk0x7c(g_unk0x0065ce60), m_unk0x88(0), m_unk0x8c(0)
{
    m_unk0x10 = CUnkTriple3(0.0f, 10.0f, 10.0f);
    m_unk0x1c = CUnkTriple3(0.0f, -100.0f, 30.0f);
}

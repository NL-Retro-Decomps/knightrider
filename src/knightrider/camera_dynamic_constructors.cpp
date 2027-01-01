// Constructors of the cameras that move. The class names are the game's (from its RTTI); the member names are
// ours. The vtables are annotated where the destructors are.

#include "camera_property_static_base.h"

struct CUnkTriple3 {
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
    CDaviCameraPropertyDynamicFollowOutside();
    virtual ~CDaviCameraPropertyDynamicFollowOutside();

    CUnkTriple3 m_unk0x10;
    CUnkTriple3 m_unk0x1c;
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0041e4d0
CDaviCameraPropertyDynamicFollow::CDaviCameraPropertyDynamicFollow() : m_unk0x0c(0)
{
}

// FUNCTION: KNIGHTRIDER 0x0041e810
CDaviCameraPropertyDynamicFollowOutside::CDaviCameraPropertyDynamicFollowOutside()
    : m_unk0x10(g_unk0x0065ce60), m_unk0x1c(g_unk0x0065ce60)
{
}
#pragma auto_inline(on)

class CDaviCameraPropertyDynamicFollowSide : public CDaviCameraPropertyDynamicFollowOutside {
public:
    CDaviCameraPropertyDynamicFollowSide();
    virtual ~CDaviCameraPropertyDynamicFollowSide();

    bool m_unk0x28;
    float m_unk0x2c;
};

// FUNCTION: KNIGHTRIDER 0x0041f220
CDaviCameraPropertyDynamicFollowSide::CDaviCameraPropertyDynamicFollowSide() : m_unk0x28(false), m_unk0x2c(100.0f)
{
}

class CDaviCameraPropertyDynamicFollowRotate : public CDaviCameraPropertyDynamicFollowOutside {
public:
    CDaviCameraPropertyDynamicFollowRotate();
    virtual ~CDaviCameraPropertyDynamicFollowRotate();

    bool m_unk0x28;
    float m_unk0x2c;
    float m_unk0x30;
    float m_unk0x34;
};

// FUNCTION: KNIGHTRIDER 0x0041efe0
CDaviCameraPropertyDynamicFollowRotate::CDaviCameraPropertyDynamicFollowRotate()
    : m_unk0x28(true), m_unk0x2c(0.0f), m_unk0x30(100.0f), m_unk0x34(0.0f)
{
}

class CAppCameraPropertyAnimation : public CDaviCameraPropertyDynamicFollowOutside {
public:
    CAppCameraPropertyAnimation();
    virtual ~CAppCameraPropertyAnimation();

    int m_animation; // 0x28
};

// FUNCTION: KNIGHTRIDER 0x0043af60
CAppCameraPropertyAnimation::CAppCameraPropertyAnimation() : m_animation(0)
{
}

class CDaviCameraPropertyDynamicFollowInside : public CDaviCameraPropertyDynamicFollow {
public:
    CDaviCameraPropertyDynamicFollowInside();
    virtual ~CDaviCameraPropertyDynamicFollowInside();

    CUnkTriple3 m_unk0x10;
};

// FUNCTION: KNIGHTRIDER 0x0041e650
CDaviCameraPropertyDynamicFollowInside::CDaviCameraPropertyDynamicFollowInside() : m_unk0x10(g_unk0x0065ce60)
{
}

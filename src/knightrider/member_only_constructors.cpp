// A few constructors that only set their members. CVehicleCollisionHandler is the game's name (from its RTTI); the
// other names are ours.

#include "button_form.h"
#include "davi_rc.h"

extern const float g_unk0x00613b5c;

class CUnkCarouselAnimation;

// As CDaviMenuAnimationRef in davi_menu_animation.cpp.
class CUnkAnimationRefBase : public CDaviRC {
public:
    CUnkAnimationRefBase(bool p_unk0x0c, bool p_unk0x0d, bool p_unk0x0e);

    CUnkCarouselAnimation* m_animation; // 0x08
    bool m_unk0x0c;                     // 0x0c
    bool m_unk0x0d;                     // 0x0d
    bool m_unk0x0e;                     // 0x0e
};

// Measures time.
// VTABLE: KNIGHTRIDER 0x00613b58
class CUnkStopwatch {
public:
    CUnkStopwatch();
    virtual float Unk0x004de360();

    int m_unk0x04;
    float m_unk0x08;
    float m_unk0x0c;
    float m_unk0x10;
    float m_unk0x14;
    int m_unk0x18;
    float m_unk0x1c;
};

class CUnkCollisionPart0x0050c3d0 {
public:
    CUnkCollisionPart0x0050c3d0();

    char m_unk0x00[0x30];
};

class CUnkCollisionPart0x0050c410 {
public:
    CUnkCollisionPart0x0050c410();

    char m_unk0x00[0x224];
};

// VTABLE: KNIGHTRIDER 0x006150bc
class CVehicleCollisionHandler {
public:
    CVehicleCollisionHandler(void* p_vehicle);
    virtual ~CVehicleCollisionHandler();

    void* m_vehicle;                       // 0x04
    CUnkCollisionPart0x0050c3d0 m_unk0x08; // 0x08
    CUnkCollisionPart0x0050c410 m_unk0x38; // 0x38
    float m_unk0x25c;
    int m_unk0x260;
    bool m_unk0x264;
};

#pragma auto_inline(off)

// GLOBAL: KNIGHTRIDER 0x00614970
float g_unk0x00614970 = 1.0e20f;

struct CUnkCollisionState0x0050c3d0 {
    int m_unk0x00;
    int m_unk0x04;
    float m_unk0x08;
    float m_unk0x0c;
    int m_unk0x10;
    float m_unk0x14;
    bool m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20;
    float m_unk0x24;
    float m_unk0x28;
    float m_unk0x2c;
};

// FUNCTION: KNIGHTRIDER 0x0050c3d0
CUnkCollisionPart0x0050c3d0::CUnkCollisionPart0x0050c3d0()
{
    CUnkCollisionState0x0050c3d0* state = reinterpret_cast<CUnkCollisionState0x0050c3d0*>(this);
    state->m_unk0x00 = 0;
    state->m_unk0x04 = 0;
    state->m_unk0x08 = g_unk0x00614970;
    state->m_unk0x0c = 1.0e20f;
    state->m_unk0x10 = 0;
    state->m_unk0x14 = 1.0f;
    state->m_unk0x18 = false;
    state->m_unk0x1c = 0;
    state->m_unk0x20 = 0;
    state->m_unk0x24 = 1.0f;
    state->m_unk0x28 = 1.0f;
    state->m_unk0x2c = 1.0f;
}

// STUB: KNIGHTRIDER 0x0050c410
CUnkCollisionPart0x0050c410::CUnkCollisionPart0x0050c410()
{
}

// FUNCTION: KNIGHTRIDER 0x00491130
CUnkAnimationRefBase::CUnkAnimationRefBase(bool p_unk0x0c, bool p_unk0x0d, bool p_unk0x0e)
    : m_animation(0), m_unk0x0c(p_unk0x0c), m_unk0x0d(p_unk0x0d), m_unk0x0e(p_unk0x0e)
{
}

// FUNCTION: KNIGHTRIDER 0x004de320
CUnkStopwatch::CUnkStopwatch()
    : m_unk0x04(0), m_unk0x08(1.0f), m_unk0x0c(g_unk0x00613b5c), m_unk0x10(g_unk0x00613b5c), m_unk0x14(1.0f),
      m_unk0x18(0), m_unk0x1c(25.0f)
{
}

// FUNCTION: KNIGHTRIDER 0x0050b400
CVehicleCollisionHandler::CVehicleCollisionHandler(void* p_vehicle)
    : m_vehicle(p_vehicle), m_unk0x25c(1.0f), m_unk0x260(0), m_unk0x264(false)
{
}

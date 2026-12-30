// What two of the static cameras put over the picture. The class names are the game's (from its RTTI); members and
// functions are ours.

#include <math.h>
#include <stdlib.h>

#include "davi_rc_ptr.h"

float Unk0x004cbad0(float p_value, float p_low, float p_high); // mission_compiler.cpp

class CUnkPreFovPlayer {
public:
    void Unk0x00485710(float p_value, float p_time);
};

extern const float g_unk0x00610d6c;
extern int g_unk0x00659448;

struct CameraTargetState;

class CDaviCameraPropertyStatic {
public:
    CameraTargetState* Unk0x004076e0(void* p_context); // camera_target_of_kitt.cpp

    char m_unk0x00[0x10];
};

struct CUnkTexturePoint {
    float m_u;
    float m_v;
};

// A counted object released with `delete this` when its count reaches zero.
class CUnkPlainRef2 { // name guessed
public:
    virtual ~CUnkPlainRef2();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// Slot 11 tells the object's place in the table.
class CUnkPlacedRef2 : public CUnkPlainRef2 { // name guessed
public:
    virtual void V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28();
    virtual int V2c();
};

class CUnk0x0056f730 {
public:
    void Unk0x0056f730(); // leaf_methods_three.cpp
};

struct CUnkOverlayShape {
    char m_unk0x00[0x08];
    CDaviRCPtr<CUnkPlainRef2>* m_items; // 0x08
    char m_unk0x0c[0x14 - 0x0c];
    CUnkTexturePoint* m_points; // 0x14
    char m_unk0x18[0x1c - 0x18];
    unsigned char m_changed; // 0x1c
};

struct CUnkNightTarget {
    char m_unk0x00[0x3cc];
    bool m_dark; // 0x3cc
};

class CAppCameraPropertyStaticKnightVision : public CDaviCameraPropertyStatic {
public:
    void Unk0x00404ca0(void* p_context);
    void Unk0x00404d30(void* p_context, int p_state);

    char m_unk0x10[0x18 - 0x10];
    CUnkPlacedRef2* m_unk0x18;    // 0x18
    char m_unk0x1c[0x20 - 0x1c];
    CUnk0x0056f730* m_unk0x20;    // 0x20
    CUnkOverlayShape* m_noise;    // 0x24
    char m_unk0x28[0x34 - 0x28];
    float m_width;  // 0x34
    float m_height; // 0x38
};

// Puts the noise at a new place every time, while it is dark.
// FUNCTION: KNIGHTRIDER 0x00404ca0
void CAppCameraPropertyStaticKnightVision::Unk0x00404ca0(void* p_context)
{
    CUnkNightTarget* target = reinterpret_cast<CUnkNightTarget*>(Unk0x004076e0(p_context));
    if (target->m_dark) {
        float u = rand() * m_width * (1.0f / 32767);
        float v = rand() * m_height * (1.0f / 32767);
        CUnkTexturePoint* points = m_noise->m_points;
        points[0].m_u = u;
        points[0].m_v = v;
        points[1].m_u = u + m_width;
        points[1].m_v = v;
        points[2].m_u = u + m_width;
        points[2].m_v = v + m_height;
        points[3].m_u = u;
        points[3].m_v = v + m_height;
        m_noise->m_changed |= 4;
    }
}

// Places the current object in the noise table, then plays the sound twice.
// FUNCTION: KNIGHTRIDER 0x00404d30
void CAppCameraPropertyStaticKnightVision::Unk0x00404d30(void* p_context, int p_state)
{
    CUnkNightTarget* target = reinterpret_cast<CUnkNightTarget*>(Unk0x004076e0(p_context));
    if (target->m_dark && p_state == 1) {
        CUnkOverlayShape* noise = m_noise;
        CUnkPlacedRef2* item = m_unk0x18;
        CDaviRCPtr<CUnkPlainRef2>* items = noise->m_items;
        if (item) {
            items[item->V2c() + 2] = item;
        }
        m_unk0x20->Unk0x0056f730();
        m_unk0x20->Unk0x0056f730();
    }
}

class CUnkGauge {
public:
    float Unk0x0042f260() const; // leaf_methods_nine.cpp

    char m_unk0x00[0x240];
    float m_speed; // 0x240
    char m_unk0x244[0x3bc - 0x244];
    float m_high; // 0x3bc
};

struct CUnkTintColour {
    float r, g, b, a;
};

struct CUnkTintData {
    char m_unk0x00[0x18];
    CUnkTintColour* m_colours; // 0x18
};

class CAppCameraPropertyStaticSuperPursuitMode : public CDaviCameraPropertyStatic {
public:
    void Unk0x00405820(void* p_context);

    float m_narrow;      // 0x10
    float m_slow;        // 0x14
    float m_wide;        // 0x18
    float m_strength;    // 0x1c
    CUnkTintData* m_tint; // 0x20
};

// Tints the picture and widens the view as the car gets faster.
// FUNCTION: KNIGHTRIDER 0x00405820
void CAppCameraPropertyStaticSuperPursuitMode::Unk0x00405820(void* p_context)
{
    CUnkGauge* car = reinterpret_cast<CUnkGauge*>(Unk0x004076e0(p_context));
    float amount = car->Unk0x0042f260();
    CUnkTintColour* colours = m_tint->m_colours;
    for (int i = 0; i < 4; i++) {
        colours[i].a = amount * m_strength;
    }
    float ratio =
        (static_cast<float>(fabs(car->m_speed)) * 3.6f - m_slow) / (static_cast<float>(fabs(car->m_high)) - m_slow);
    float share = Unk0x004cbad0(ratio, 0.0f, 1.0f);
    reinterpret_cast<CUnkPreFovPlayer*>(g_unk0x00659448)
        ->Unk0x00485710((m_wide - m_narrow) * share + m_narrow, g_unk0x00610d6c);
}

// Steps of vehicles and cameras. CKITTTurboBoostSystem is the game's name (from its RTTI), the others are ours.

#include <math.h>
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

struct CUnkVector3 {
    CUnkVector3() {}
    CUnkVector3(float p_x, float p_y, float p_z) : x(p_x), y(p_y), z(p_z) {}

    float x;
    float y;
    float z;
};

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

class CUnkSeparatedText {
public:
    CUnkSeparatedText(const DaviString& p_text); // sibling_shapes.cpp

    DaviString m_text; // 0x00
    char m_separator;  // 0x04
};

int Unk0x004dec40(const char* p_text, char p_separator);                       // tiny_methods2.cpp
DaviString Unk0x004dec70(const char* p_text, char p_separator, int p_index); // text_field.cpp
int Unk0x00506f00(const DaviString& p_name);

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x00506f00
int Unk0x00506f00(const DaviString& p_name)
{
    return -1;
}
#pragma auto_inline(on)

class CUnkFlagged {
public:
    bool Unk0x00505440(int p_kind, bool p_flag); // string_holders.cpp
    int Unk0x00505540(const DaviString& p_names, bool p_flag);
};

// Adds the kinds that a text names, and gives their number.
// FUNCTION: KNIGHTRIDER 0x00505540
int CUnkFlagged::Unk0x00505540(const DaviString& p_names, bool p_flag)
{
    CUnkSeparatedText names(p_names);
    int count = Unk0x004dec40(names.m_text.Text(), names.m_separator);
    int added = 0;
    for (int i = 0; i < count; i++) {
        DaviString name = Unk0x004dec70(names.m_text.Text(), names.m_separator, i);
        int kind = Unk0x00506f00(name);
        if (kind != -1 && Unk0x00505440(kind, p_flag)) {
            added++;
        }
    }
    return added;
}

class CUnk0x00502af0 {
public:
    CUnk0x00502af0(); // leaf_methods_three.cpp

    bool m_recalcNormals; // 0x00
    bool m_lights;        // 0x01
    bool m_particles;     // 0x02
    bool m_morphing;      // 0x03
    bool m_shadows;       // 0x04
    bool m_fixed;         // 0x05
    bool m_unk0x06;
    bool m_unk0x07;
    bool m_unk0x08;
    bool m_damageModel; // 0x09
    char m_unk0x0a[0x1c - 0x0a];
};

extern CUnk0x00502af0* g_unk0x0065bcc8; // name_table_lookups.cpp

inline CUnk0x00502af0* Options()
{
    if (!g_unk0x0065bcc8) {
        g_unk0x0065bcc8 = new CUnk0x00502af0;
    }
    return g_unk0x0065bcc8;
}

class CUnkDamagedBody {
public:
    void Unk0x00513220();
    void Unk0x005132d0(); // vehicle_damage_shape.cpp
    void Unk0x005133c0(); // vehicle_damage_shape.cpp

    char m_unk0x00[0x110];
    int m_state; // 0x110
};

// FUNCTION: KNIGHTRIDER 0x00513220
void CUnkDamagedBody::Unk0x00513220()
{
    if (!Options()->m_fixed && Options()->m_morphing && m_state == 1) {
        if (Options()->m_damageModel) {
            Unk0x005133c0();
        }
        else {
            Unk0x005132d0();
        }
    }
    else {
        m_state = 0;
    }
}

class CUnkBrakedWheel {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual bool V14();
};

extern const float g_unk0x00613528; // float_constants.cpp: 2.0

class CUnkBrakedCar {
public:
    void Unk0x004ce370();

    char m_unk0x00[0xd8];
    CUnkBrakedWheel* m_wheels[4]; // 0xd8
    char m_unk0xe8[0x1b4 - 0xe8];
    int m_wheelCount; // 0x1b4
    char m_unk0x1b8[0x1cc - 0x1b8];
    float m_front; // 0x1cc
    char m_unk0x1d0[4];
    float m_rear; // 0x1d4
    char m_unk0x1d8[0x1e0 - 0x1d8];
    float m_slip[4];  // 0x1e0
    float m_noise[4]; // 0x1f0
};

// FUNCTION: KNIGHTRIDER 0x004ce370
void CUnkBrakedCar::Unk0x004ce370()
{
    for (int i = 0; i < m_wheelCount; i++) {
        if (m_wheels[i]->V14()) {
            float force;
            if ((m_wheelCount == 4 && (i == 0 || i == 1)) || (m_wheelCount == 2 && i == 0)) {
                force = m_front;
            }
            else {
                force = m_rear;
            }
            force /= g_unk0x00613528;
            if (force > g_unk0x0060e420) {
                force = g_unk0x0060e420;
            }
            float slip = static_cast<float>(fabs(m_slip[i])) * 0.5f;
            m_noise[i] = slip + force * 0.5f;
            if (m_noise[i] < 0.15f) {
                m_noise[i] = 0.0f;
            }
        }
        else {
            m_noise[i] = 0.0f;
        }
    }
}

// An object that counts the pointers to it and is deleted without a mark.
class CUnkViewCounted {
public:
    virtual ~CUnkViewCounted();
    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkViewCamera : public CUnkViewCounted {
public:
    CUnkViewCamera(); // leaf_methods_seven.cpp

    char m_unk0x08[0x1b0 - 0x08];
    CDaviRCPtr<CUnkViewCounted> m_target; // 0x1b0
    char m_unk0x1b4[0x250 - 0x1b4];
};

// As hud_parts.h has them: CUnkViewMission is CUnkStepInfo, CUnkViewGoal the application with its renderer as m_object, and
// m_target of the camera is that renderer.
struct CUnkViewGoal {
    char m_unk0x00[0x0c];
    CDaviRCPtr<CUnkViewCounted> m_object; // 0x0c
};

struct CUnkViewMission {
    char m_unk0x00[0x08];
    CUnkViewGoal* m_goal; // 0x08
};

struct CUnkStepInfo;

// The part of the screen with the subtitles; hud_subtitles_start.cpp has its members.
class CAppCameraPropertyStaticSubtitles {
public:
    void Unk0x00409b20(const CUnkStepInfo* p_info); // hud_subtitles_start.cpp
    void Unk0x0040a280(const CUnkStepInfo* p_info);
    void Unk0x0040a7a0(const CUnkStepInfo* p_info);
};

// The same object as CAppCameraPropertyStaticSubtitles: 0x004099e0 calls the three functions above with its own this. What
// it gets is a CUnkStepInfo of hud_parts.h.
class CUnkCameraStart {
public:
    void Unk0x004099e0(const CUnkViewMission* p_mission);

    char m_unk0x00[0x0c];
    bool m_started; // 0x0c
    char m_unk0x0d[0x2c - 0x0d];
    CDaviRCPtr<CUnkViewCamera> m_camera; // 0x2c
};

// Makes the camera, the strips, the two lines of text and the pictures of who speaks.
// FUNCTION: KNIGHTRIDER 0x004099e0
void CUnkCameraStart::Unk0x004099e0(const CUnkViewMission* p_mission)
{
    m_camera = new CUnkViewCamera;
    m_camera->m_target = p_mission->m_goal->m_object.Get();
    CAppCameraPropertyStaticSubtitles* subtitles = reinterpret_cast<CAppCameraPropertyStaticSubtitles*>(this);
    const CUnkStepInfo* info = reinterpret_cast<const CUnkStepInfo*>(p_mission);
    subtitles->Unk0x00409b20(info);
    subtitles->Unk0x0040a280(info);
    subtitles->Unk0x0040a7a0(info);
    m_started = true;
}

struct CUnkTrail {
    void Unk0x004ca9e0(); // small_fills.cpp
};

struct CUnkBoostedCar {
    char m_unk0x00[0x4f4];
    int m_unk0x4f4;
    char m_unk0x4f8[0x571 - 0x4f8];
    bool m_unk0x571;
};

struct CUnkBoostedVehicle {
    char m_unk0x00[0x30];
    CUnkBoostedCar* m_car; // 0x30
    char m_unk0x34[0x130 - 0x34];
    int m_unk0x130;
};

class CKITTTurboBoostSystem {
public:
    CUnkTrail* Unk0x0042b840(float p_step);
    void Unk0x0042b8f0(float p_step);

    int m_unk0x00;
    CUnkBoostedVehicle* m_vehicle; // 0x04
    CUnkTrail* m_forces;           // 0x08
    char m_unk0x0c[0x3c - 0x0c];
    int m_unk0x3c;
    float m_unk0x40;
    char m_unk0x44[0x70 - 0x44];
    float m_waited; // 0x70
    char m_unk0x74[0x84 - 0x74];
    bool m_active; // 0x84
    float m_unk0x88;
    float m_unk0x8c;
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0042b8f0
void CKITTTurboBoostSystem::Unk0x0042b8f0(float p_step)
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0042b840
CUnkTrail* CKITTTurboBoostSystem::Unk0x0042b840(float p_step)
{
    m_forces->Unk0x004ca9e0();
    CUnkBoostedCar* car = m_vehicle->m_car;
    if (m_waited < 20.0f) {
        m_waited += p_step;
    }
    if (car->m_unk0x571 && !m_active && m_vehicle->m_unk0x130 > m_unk0x3c && m_waited > m_unk0x40) {
        m_unk0x88 = 1.0f;
        m_active = true;
        m_waited = 0.0f;
        m_unk0x8c = 0.0f;
        car->m_unk0x4f4 = 0;
    }
    if (m_active) {
        Unk0x0042b8f0(p_step);
    }
    return m_forces;
}

struct CUnkSuspensionPart {
    char m_unk0x00[0x50];
    CUnkVector3 m_place; // 0x50
    float m_unk0x5c;
};

struct CUnkSuspensionState {
    CUnkVector3 m_front; // 0x00
    CUnkVector3 m_rear;  // 0x0c
    float m_unk0x18;
    float m_unk0x1c;
};

class CUnkSuspension {
public:
    void Unk0x00507680(CUnkSuspensionPart* p_part, const CUnkSuspensionState* p_state);

    int m_unk0x00;
    int m_wheel; // 0x04
    char m_unk0x08[0x40 - 0x08];
    CUnkVector3 m_unk0x40; // 0x40
    float m_unk0x4c;
};

// FUNCTION: KNIGHTRIDER 0x00507680
void CUnkSuspension::Unk0x00507680(CUnkSuspensionPart* p_part, const CUnkSuspensionState* p_state)
{
    switch (m_wheel) {
    case 2:
    case 3:
        m_unk0x40.x = p_state->m_rear.x;
        m_unk0x40.y = p_state->m_rear.y;
        m_unk0x40.z = p_state->m_rear.z;
        break;
    case 0:
    case 1:
        m_unk0x40.x = p_state->m_front.x;
        m_unk0x40.y = p_state->m_front.y;
        m_unk0x40.z = p_state->m_front.z;
        break;
    default:
        m_unk0x40.x = p_state->m_front.x;
        m_unk0x40.y = p_state->m_front.y;
        m_unk0x40.z = p_state->m_front.z;
        break;
    }
    CUnkVector3 place = p_part->m_place;
    m_unk0x40.y = m_unk0x40.x + m_unk0x40.y + place.z;
    m_unk0x40.z = place.z + m_unk0x40.x - m_unk0x40.z;
    p_part->m_unk0x5c = static_cast<float>(fabs(p_state->m_unk0x18));
    m_unk0x4c = g_unk0x0060e420 / p_state->m_unk0x1c;
}

class CUnkEngineVector {
public:
    float Normalize(); // the engine's, 0x00444d90: the length

    float x;
    float y;
    float z;
};

class CUnkSlot {
public:
    void Unk0x004cbdb0(const CUnkVector3* p_push);
    void Unk0x0045b760(); // the engine's

    char m_unk0x00[0x74];
    CUnkVector3 m_push;           // 0x74
    CUnkEngineVector m_direction; // 0x80
    char m_unk0x8c[4];
    bool m_pushed; // 0x90
};

// The engine's own.
#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x00444d90
// CUnkEngineVector::Normalize

float CUnkEngineVector::Normalize()
{
    return 0.0f;
}

// LIBRARY: KNIGHTRIDER 0x0045b760
// CUnkSlot::Unk0x0045b760

void CUnkSlot::Unk0x0045b760()
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x004cbdb0
void CUnkSlot::Unk0x004cbdb0(const CUnkVector3* p_push)
{
    if (!m_pushed || p_push->x != m_push.x || p_push->y != m_push.y || p_push->z != m_push.z) {
        m_push = *p_push;
        CUnkVector3 direction = *p_push;
        m_direction.x = direction.x;
        m_direction.y = direction.y;
        m_direction.z = direction.z;
        if (m_direction.Normalize() < 1e-10f) {
            m_pushed = false;
            return;
        }
        m_pushed = true;
    }
    Unk0x0045b760();
}

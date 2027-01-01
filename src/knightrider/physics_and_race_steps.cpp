// Short functions of the physics, the driving and the race menu that pass a value on or look one up. The names are
// ours.

#include <math.h>
#include <stdlib.h>
#include <string.h>

// The program's calls into other libraries go through this one slot.
extern void(__stdcall* g_unk0x006adec0)(void*);
#define IMPORT_CALL(type) (reinterpret_cast<type>(g_unk0x006adec0))

class CUnkRealObject {
public:
    void Unk0x0044a310(void* p_object);
};

class CUnkHeldObject {
public:
    void Unk0x004cd3b0(CUnkHeldObject* p_other);

    char m_unk0x00[0x08];
    CUnkHeldObject* m_other; // 0x08
    CUnkRealObject* m_real;  // 0x0c
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004cd3b0
void CUnkHeldObject::Unk0x004cd3b0(CUnkHeldObject* p_other)
{
    m_real->Unk0x0044a310(p_other->m_real);
    m_other = p_other;
}
#pragma auto_inline(on)

struct CUnkHeldBody {
    char m_unk0x00[0x14];
    CUnkHeldObject* m_held; // 0x14
};

class CUnkChoiceOfHeld {
public:
    void Unk0x0050a7e0(int p_index);

    char m_unk0x00[0xc4];
    CUnkHeldBody* m_body; // 0xc4
    char m_unk0xc8[0x288 - 0xc8];
    CUnkHeldObject** m_choices; // 0x288
};

// FUNCTION: KNIGHTRIDER 0x0050a7e0
void CUnkChoiceOfHeld::Unk0x0050a7e0(int p_index)
{
    m_body->m_held->Unk0x004cd3b0(m_choices[p_index]);
}

// FUNCTION: KNIGHTRIDER 0x004e15a0
double Unk0x004e15a0()
{
    return IMPORT_CALL(unsigned int(__stdcall*)())();
}

struct CUnkWindowHandle {
    int m_unk0x00;
    void* m_window; // 0x04
};

struct CUnkWindowApp {
    char m_unk0x00[0x14];
    CUnkWindowHandle* m_handle; // 0x14
};

extern int g_unk0x0065a51c; // trivial_methods.cpp

// The object it is called on is not used.
class CUnkWindowCloser {
public:
    void Unk0x0047fa10();
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0047fa10
void CUnkWindowCloser::Unk0x0047fa10()
{
    IMPORT_CALL(void(__stdcall*)(void*, int, int, int))
    (reinterpret_cast<CUnkWindowApp*>(g_unk0x0065a51c)->m_handle->m_window, 2, 0, 0);
}
#pragma auto_inline(on)

struct CUnkCloserOwner {
    char m_unk0x00[0x18];
    CUnkWindowCloser* m_closer; // 0x18
};

struct CUnkCloserSource {
    char m_unk0x00[0x08];
    CUnkCloserOwner* m_owner; // 0x08
};

class CUnkCloseStep {
public:
    void Unk0x00414ef0(CUnkCloserSource* p_source);

    char m_unk0x00[0x14];
    bool m_done; // 0x14
};

// FUNCTION: KNIGHTRIDER 0x00414ef0
void CUnkCloseStep::Unk0x00414ef0(CUnkCloserSource* p_source)
{
    m_done = true;
    p_source->m_owner->m_closer->Unk0x0047fa10();
}

// LIBRARY: KNIGHTRIDER 0x0055ac26
// __itoa

class CUnkObjectName {
public:
    void Unk0x00464610(const char* p_name);
};

class CUnkNumberedTemplate {
public:
    void Unk0x004cc4d0(int p_number);

    char m_unk0x00[0x04];
    CUnkObjectName m_name; // 0x04
    char m_unk0x05[0x5c - 0x05];
    int m_number; // 0x5c
};

// FUNCTION: KNIGHTRIDER 0x004cc4d0
void CUnkNumberedTemplate::Unk0x004cc4d0(int p_number)
{
    char text[50];
    _itoa(p_number, text, 10);
    m_number = p_number;
    if (strlen(text) < 8) {
        m_name.Unk0x00464610(text);
    }
    else {
        m_name.Unk0x00464610("#" "#" "#");
    }
}

struct CUnkCarCore {
    char m_unk0x00[0xa0];
    int m_unk0xa0; // 0xa0
};

struct CUnkCarPhysics {
    char m_unk0x00[0x54];
    CUnkCarCore* m_core; // 0x54
    char m_unk0x58[0x1c0 - 0x58];
    float m_push; // 0x1c0
};

struct CUnkCarBody {
    char m_unk0x00[0x14];
    CUnkCarPhysics* m_physics; // 0x14
};

class CUnkPushedCar {
public:
    void Unk0x004301c0();

    char m_unk0x00[0xc4];
    CUnkCarBody* m_body; // 0xc4
    char m_unk0xc8[0xec - 0xc8];
    float m_speed; // 0xec
    char m_unk0xf0[0x4d4 - 0xf0];
    float m_unk0x4d4; // 0x4d4
    char m_unk0x4d8[0x584 - 0x4d8];
    float m_unk0x584; // 0x584
};

// FUNCTION: KNIGHTRIDER 0x004301c0
void CUnkPushedCar::Unk0x004301c0()
{
    CUnkCarPhysics* physics = m_body->m_physics;
    if (!physics->m_core->m_unk0xa0 && m_speed > 0.001) {
        physics->m_push = m_unk0x584 * m_unk0x4d4 * m_speed;
    }
}

class CUnkSteered {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08(float p_angle);

    float Angle() const { return m_angle; }

    int m_unk0x04;
    float m_angle; // 0x08
};

struct CUnkSteeringTick; // kitt_steering.cpp

// CKITTSteeringStrategy of derived_classes.cpp: 0x0042aa80 is slot 1 of its vtable (0x0060f604).
class CUnkSteering {
public:
    void Unk0x0042ab80(const CUnkSteeringTick* p_tick, float* p_angle); // kitt_steering.cpp
    void Unk0x0042aa80(const CUnkSteeringTick* p_tick);

    char m_unk0x00[0x08];
    CUnkSteered* m_steered; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x0042aa80
void CUnkSteering::Unk0x0042aa80(const CUnkSteeringTick* p_tick)
{
    float angle = m_steered->Angle();
    Unk0x0042ab80(p_tick, &angle);
    m_steered->Unk0x08(-angle);
}

extern const float g_unk0x00615430; // the length of one step

int Unk0x005191e0(int p_value, int p_low, int p_high);

class CUnkCornerSpeeds {
public:
    float Unk0x0051acd0(float p_distance, int* p_index);
    int Unk0x0051ad70(float p_distance, bool p_limit);

    char m_unk0x00[0x118];
    float* m_speeds; // 0x118
    int m_count;     // 0x11c
};

// FUNCTION: KNIGHTRIDER 0x0051acd0
float CUnkCornerSpeeds::Unk0x0051acd0(float p_distance, int* p_index)
{
    int index = Unk0x0051ad70(p_distance, true);
    *p_index = index;
    return m_speeds[index];
}

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0051ad70
int CUnkCornerSpeeds::Unk0x0051ad70(float p_distance, bool p_limit)
{
    int index = (int) (sqrt(fabs(p_distance)) / g_unk0x00615430);
    if (p_limit) {
        index = Unk0x005191e0(index, 0, m_count - 1);
    }
    return index;
}

#pragma auto_inline(on)

class CRaceMenuWindowTree {
public:
    CRaceMenuWindowTree(int p_unk0, int p_unk1, int p_unk2, CRaceMenuWindowTree* p_parent);

    char m_unk0x00[0x20];
};

// Called so in menu_tree_building.cpp too.
class CUnkTreeOwner {
public:
    void Unk0x0051c470(int p_unk0, int p_unk1, int p_unk2);

    char m_unk0x00[0x0c];
    CRaceMenuWindowTree** m_items; // 0x0c
    int m_count;              // 0x10
};

// FUNCTION: KNIGHTRIDER 0x0051c470
void CUnkTreeOwner::Unk0x0051c470(int p_unk0, int p_unk1, int p_unk2)
{
    new CRaceMenuWindowTree(p_unk1, p_unk2, p_unk0, m_items[m_count - 1]);
}

class CUnkRivalDriver;

struct CUnkRivalVehicle {
    char m_unk0x00[0x254];
    CUnkRivalDriver* m_driver; // 0x254
};

struct CUnkRivalRef {
    char m_unk0x00[0x08];
    CUnkRivalVehicle* m_vehicle; // 0x08
};

struct CUnkRivalGoal {
    float Unk0x0051ab50(CUnkRivalDriver* p_driver);

    char m_unk0x00[0xdc];
    CUnkRivalRef* m_rival; // 0xdc
};

class CUnkHinderPart {
public:
    float Unk0x00525ef0();

    char m_unk0x00[0x0c];
    CUnkRivalGoal* m_goal; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x00525ef0
float CUnkHinderPart::Unk0x00525ef0()
{
    CUnkRivalDriver* driver = m_goal->m_rival->m_vehicle->m_driver;
    if (driver) {
        return m_goal->Unk0x0051ab50(driver);
    }
    return 0.0f;
}

struct CUnkCurvePiece {
    float m_start; // 0x00
    char m_unk0x04[0x04];
    float m_a; // 0x08
    float m_b; // 0x0c
    float m_c; // 0x10
    float m_d; // 0x14
};

class CUnkCurvePieces {
public:
    int Unk0x004df360(const float& p_at, bool* p_found) const;

    CUnkCurvePiece* m_items; // 0x00
    int m_count;             // 0x04
    int m_unk0x08;
    int m_rising;                                          // 0x0c
    int (*m_compare)(CUnkCurvePiece p_piece, const float& p_at); // 0x10
};

// Halves the row until the piece is found; if it is not there, gives the place it would have.
// Does not match yet: the original stores the count it has just tested as the "not found".
// FUNCTION: KNIGHTRIDER 0x004df360
int CUnkCurvePieces::Unk0x004df360(const float& p_at, bool* p_found) const
{
    int count = m_count;
    if (count == 0) {
        *p_found = false;
        return 0;
    }
    int further = m_rising ? 1 : -1;
    int low = 0;
    *p_found = false;
    int high = count - 1;
    int middle;
    int order;
    do {
        middle = (low + high) / 2;
        order = m_compare(m_items[middle], p_at);
        if (order == 0) {
            *p_found = true;
        }
        else {
            order = order < 0 ? -1 : 1;
            if (order == further) {
                low = middle + 1;
            }
            else {
                high = middle - 1;
            }
        }
    } while (!*p_found && low <= high);
    if (!*p_found && order == further) {
        return middle + 1;
    }
    return middle;
}

class CUnkPiecewiseFormula {
public:
    float Unk0x004df300(float p_at) const;

    char m_unk0x00[0x20];
    CUnkCurvePieces m_pieces; // 0x20
};

// FUNCTION: KNIGHTRIDER 0x004df300
float CUnkPiecewiseFormula::Unk0x004df300(float p_at) const
{
    bool found;
    int index = m_pieces.Unk0x004df360(p_at, &found);
    if (index == 0) {
        index = 1;
    }
    else if (index == m_pieces.m_count) {
        index = m_pieces.m_count - 1;
    }
    const CUnkCurvePiece& piece = m_pieces.m_items[index - 1];
    float from = piece.m_start;
    float t = (p_at - from) / (m_pieces.m_items[index].m_start - piece.m_start);
    float r = piece.m_a;
    r = r * t + piece.m_b;
    r = r * t + piece.m_c;
    return r * t + piece.m_d;
}

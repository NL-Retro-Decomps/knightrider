// Short methods of drivers, gearboxes and vehicles: a wheel's name, signed powers, a driver's checks of one frame.
// CManualGearboxStrategy, CHumanVehicleDriver, CPlayerVehicleControllerStrategy and CGeneralVehicle are the game's
// names (from its RTTI) and are not declared here; the names below are ours.

#include "davi_rc_ptr.h"
#include "davi_rc.h"
#include <math.h>
#include <string.h>

#include "davi_array.h"
#include "davi_string.h"

#pragma auto_inline(off)

extern const float g_unk0x0060e420; // 1.0

// FUNCTION: KNIGHTRIDER 0x00507230
DaviString Unk0x00507230(int p_wheel)
{
    switch (p_wheel) {
    case 0:
        return "LEFT_FRONT";
    case 1:
        return "RIGHT_FRONT";
    case 2:
        return "LEFT_REAR";
    case 3:
        return "RIGHT_REAR";
    case -1:
        return "NO_WHEEL";
    default:
        return "NO_WHEEL";
    }
}

// A power that keeps the sign of what it raises, for the root and for the power itself.
// FUNCTION: KNIGHTRIDER 0x00508920
float Unk0x00508920(float p_value, float p_root)
{
    if (p_value > 0.0f) {
        return powf(p_value, g_unk0x0060e420 / p_root);
    }
    return -powf(-p_value, g_unk0x0060e420 / p_root);
}

// FUNCTION: KNIGHTRIDER 0x00508960
float Unk0x00508960(float p_value, float p_power)
{
    if (p_value > 0.0f) {
        return powf(p_value, p_power);
    }
    return -powf(-p_value, p_power);
}

struct CUnkAnswer {
    char m_unk0x00[0x18];
    bool m_can; // 0x18
    char m_unk0x19[7];
    char m_known; // 0x20
};

class CUnkAsked {
public:
    void Unk0x005053c0(CUnkAnswer* p_answer, int p_unk);

    char m_unk0x00[0x1fc];
    int m_kind; // 0x1fc
};

// FUNCTION: KNIGHTRIDER 0x005053c0
void CUnkAsked::Unk0x005053c0(CUnkAnswer* p_answer, int p_unk)
{
    p_answer->m_known = 1;
    switch (m_kind) {
    case -1:
        p_answer->m_can = false;
        break;
    case 0:
        p_answer->m_can = false;
        break;
    case 1:
    case 2:
    case 3:
        p_answer->m_can = true;
        break;
    case 4:
        p_answer->m_can = false;
        break;
    case 5:
        p_answer->m_can = false;
        break;
    default:
        p_answer->m_can = false;
        break;
    }
}

struct CUnkTwoFlags {
    bool m_first;
    bool m_second;
};

void Unk0x00506c10(int p_unk0, int p_unk1, CUnkTwoFlags p_flags);

// STUB: KNIGHTRIDER 0x00506c10
void Unk0x00506c10(int p_unk0, int p_unk1, CUnkTwoFlags p_flags)
{
}

// FUNCTION: KNIGHTRIDER 0x00506be0
void Unk0x00506be0(int p_unk0, int p_unk1)
{
    CUnkTwoFlags flags;
    flags.m_first = false;
    flags.m_second = false;
    Unk0x00506c10(p_unk0, p_unk1, flags);
}

class CUnkGear {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void Unk0x20(int p_gear);

    char m_unk0x04[0x1c];
    int m_wanted; // 0x20
};

class CUnkGearboxStrategy {
public:
    void Unk0x00508c20(int p_unk);

    char m_unk0x00[8];
    CUnkGear* m_gear; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x00508c20
void CUnkGearboxStrategy::Unk0x00508c20(int p_unk)
{
    CUnkGear* gear = m_gear;
    int wanted = static_cast<int>(static_cast<float>(gear->m_wanted));
    if (wanted < 0) {
        wanted = 0;
    }
    gear->Unk0x20(wanted);
}

class CUnkStartedFrom {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual int Unk0x14();
};

// The two type names are the game's (from its RTTI).
class CDaviGameObjectType {
public:
    virtual ~CDaviGameObjectType();
};

class CVehicleDetectionPhantomObjectType : public CDaviGameObjectType {};

class CUnk0x004b5270 {
public:
    void* Unk0x004b5270(const DaviString& p_name); // name_lookups.cpp
};

class CUnk0x0050d100 {
public:
    void* Unk0x0050d100(); // trivial_methods.cpp: the objects of the type
};

struct CUnkPhantomInfo {
    char m_unk0x00[0xf0];
    DaviString m_name; // 0xf0
};

struct CUnkPhantom {
    char m_unk0x00[8];
    CUnkPhantomInfo* m_info; // 0x08
};

struct CUnkPhantomRow {
    CUnkPhantom** m_items; // 0x00
    int m_count;           // 0x04
};

struct CUnkPassedRow {
    __forceinline void Add(int p_item)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (m_count > 1 ? m_count : 1);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            int* items = static_cast<int*>(operator new(capacity * sizeof(int)));
            int* to = items;
            int* end = m_items + m_count;
            for (int* from = m_items; from != end; from++, to++) {
                new (to) int(*from);
            }
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) int(p_item);
        m_count++;
    }

    int* m_items;   // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

class CUnkStartedOnce {
public:
    void Unk0x00508da0(CUnkStartedFrom* p_from);
    void Unk0x005092d0(CUnkStartedFrom* p_from);

    char m_unk0x00[0x30];
    int m_checkpoints; // 0x30
    bool m_started;    // 0x34
    char m_unk0x35[0x38 - 0x35];
    CUnkPassedRow m_passed; // 0x38
    char m_unk0x44[0x48 - 0x44];
    int m_value; // 0x48
    char m_unk0x4c[0x68 - 0x4c];
    int m_count; // 0x68
};

// Counts the checkpoints and marks the start as passed.
// FUNCTION: KNIGHTRIDER 0x005092d0
void CUnkStartedOnce::Unk0x005092d0(CUnkStartedFrom* p_from)
{
    CVehicleDetectionPhantomObjectType* type =
        dynamic_cast<CVehicleDetectionPhantomObjectType*>(static_cast<CDaviGameObjectType*>(
            reinterpret_cast<CUnk0x004b5270*>(p_from)->Unk0x004b5270("VehicleDetectionPhantomObject")));
    CUnkPhantomRow* phantoms =
        static_cast<CUnkPhantomRow*>(reinterpret_cast<CUnk0x0050d100*>(type)->Unk0x0050d100());
    for (int i = 0; i < phantoms->m_count; i++) {
        if (!_strcmpi(phantoms->m_items[i]->m_info->m_name.Text(), "CheckPoint")) {
            m_checkpoints++;
        }
    }
    for (int j = 0; j <= m_checkpoints; j++) {
        if (j < 1) {
            m_passed.Add(1);
        }
        else {
            m_passed.Add(0);
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x00508da0
void CUnkStartedOnce::Unk0x00508da0(CUnkStartedFrom* p_from)
{
    if (!m_started) {
        Unk0x005092d0(p_from);
        m_value = p_from->Unk0x14();
        m_count = 0;
        m_started = true;
    }
}

class CUnkNumberedB : public CDaviRC {};

class CUnkRoundRobinOwnerC {
public:
    CDaviRCPtr<CUnkNumberedB> Unk0x004c6fb0(int p_number); // round_robin_rows.cpp: the group of this number
};

class CUnkFadeGroup {
public:
    void Unk0x004c9350(float p_alpha); // tiny_methods.cpp: sets the volume of the group
};

struct CUnkDriverWorld {
    char m_unk0x00[0x7c];
    char m_sounds[4]; // 0x7c
};

struct CUnkDriverStep {
    int m_unk0x00;
    float m_delta;            // 0x04
    CUnkDriverWorld* m_world; // 0x08
};

struct CUnkDriverEngine {
    char m_unk0x00[0x130];
    int m_gear; // 0x130
};

struct CUnkDriverDrive {
    char m_unk0x00[0x14];
    CUnkDriverEngine* m_engine; // 0x14
};

struct CUnkDriverWheel {
    char m_unk0x00[0x38];
    float m_slip; // 0x38
    char m_unk0x3c[4];
};

struct CUnkDriverBody {
    char m_unk0x00[0xc4];
    CUnkDriverDrive* m_drive; // 0xc4
    char m_unk0xc8[0xf8 - 0xc8];
    CUnkDriverWheel m_wheels[4]; // 0xf8
    char m_unk0x1f8[0x2c1 - 0x1f8];
    bool m_braking; // 0x2c1
};

struct CUnkDriverCar {
    char m_unk0x00[0x08];
    CUnkDriverBody* m_body; // 0x08
};

class CUnkHumanDriver {
public:
    bool Unk0x005082e0(int p_unk);
    bool Unk0x00507f60(int p_unk);
    bool Unk0x00508160(int p_unk);
    bool Unk0x00508200(int p_unk);
    bool Unk0x00508050(int p_unk);

    char m_unk0x00[0xdc];
    CUnkDriverCar* m_car; // 0xdc
    char m_unk0xe0[0x180 - 0xe0];
    int m_hornSound;  // 0x180
    int m_brakeSound; // 0x184
    int m_lightSound; // 0x188
    int m_gearSound;  // 0x18c
    char m_unk0x190[0x19a - 0x190];
    bool m_hornStarted; // 0x19a
    char m_unk0x19b;
    float m_hornVolume; // 0x19c
    float m_hornTime;   // 0x1a0
    float m_gearTime;   // 0x1a4, below zero while the gear is in
    float m_brakeTime;  // 0x1a8
};

// GLOBAL: KNIGHTRIDER 0x00614960
extern const float g_unk0x00614960 = 0.5f;

// The names of the four sounds are ours, from how each is driven.
// FUNCTION: KNIGHTRIDER 0x00507f60
bool CUnkHumanDriver::Unk0x00507f60(int p_unk)
{
    CUnkDriverStep* step = reinterpret_cast<CUnkDriverStep*>(p_unk);
    if (m_car) {
        if (m_hornStarted) {
            m_hornStarted = false;
            m_hornTime = 0.0f;
        }
        else {
            m_hornTime += step->m_delta;
            if (m_hornTime > 0.1f) {
                m_hornVolume = 0.0f;
            }
        }
    }
    CDaviRCPtr<CUnkNumberedB> sound =
        reinterpret_cast<CUnkRoundRobinOwnerC*>(step->m_world->m_sounds)->Unk0x004c6fb0(m_hornSound);
    if (sound.Get()) {
        reinterpret_cast<CUnkFadeGroup*>(sound.Get())->Unk0x004c9350(m_hornVolume);
    }
    if (m_hornVolume > 0.01f) {
        return true;
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x00508160
bool CUnkHumanDriver::Unk0x00508160(int p_unk)
{
    CUnkDriverStep* step = reinterpret_cast<CUnkDriverStep*>(p_unk);
    float volume = m_car->m_body->m_braking ? g_unk0x00614960 : 0.0f;
    CDaviRCPtr<CUnkNumberedB> sound =
        reinterpret_cast<CUnkRoundRobinOwnerC*>(step->m_world->m_sounds)->Unk0x004c6fb0(m_lightSound);
    if (sound.Get()) {
        reinterpret_cast<CUnkFadeGroup*>(sound.Get())->Unk0x004c9350(volume);
    }
    return volume > 0.0f;
}

// FUNCTION: KNIGHTRIDER 0x00508200
bool CUnkHumanDriver::Unk0x00508200(int p_unk)
{
    CUnkDriverStep* step = reinterpret_cast<CUnkDriverStep*>(p_unk);
    bool heard = false;
    CUnkDriverEngine* engine = m_car->m_body->m_drive->m_engine;
    CDaviRCPtr<CUnkNumberedB> sound =
        reinterpret_cast<CUnkRoundRobinOwnerC*>(step->m_world->m_sounds)->Unk0x004c6fb0(m_gearSound);
    if (sound.Get()) {
        CUnkFadeGroup* group = reinterpret_cast<CUnkFadeGroup*>(sound.Get());
        if (engine->m_gear > 0) {
            m_gearTime = -1.0f;
            group->Unk0x004c9350(0.0f);
        }
        else {
            if (m_gearTime < 0.0f) {
                m_gearTime = 0.0f;
            }
            else {
                m_gearTime += step->m_delta;
            }
            if (m_gearTime < 0.35f) {
                group->Unk0x004c9350(1.0f);
                heard = true;
            }
            else {
                group->Unk0x004c9350(0.0f);
            }
        }
    }
    return heard;
}

// FUNCTION: KNIGHTRIDER 0x00508050
bool CUnkHumanDriver::Unk0x00508050(int p_unk)
{
    CUnkDriverStep* step = reinterpret_cast<CUnkDriverStep*>(p_unk);
    float slip = 0.0f;
    float delta = step->m_delta;
    float time = delta + m_brakeTime;
    bool heard = false;
    CUnkDriverWheel* wheels = m_car->m_body->m_wheels;
    m_brakeTime = time;
    float volume;
    if (time > 0.14285715f) {
        if (time > 0.16285714507102966f) {
            m_brakeTime = static_cast<float>(fmod(time, 0.14285715f));
        }
        for (int i = 0; i < 4; i++) {
            slip += wheels[i].m_slip;
        }
        if (slip * 0.25f > 0.3f) {
            volume = 0.75f;
            heard = true;
        }
        else {
            volume = 0.0f;
        }
    }
    else {
        volume = 0.0f;
    }
    CDaviRCPtr<CUnkNumberedB> sound =
        reinterpret_cast<CUnkRoundRobinOwnerC*>(step->m_world->m_sounds)->Unk0x004c6fb0(m_brakeSound);
    if (sound.Get()) {
        reinterpret_cast<CUnkFadeGroup*>(sound.Get())->Unk0x004c9350(volume);
    }
    return heard;
}

// FUNCTION: KNIGHTRIDER 0x005082e0
bool CUnkHumanDriver::Unk0x005082e0(int p_unk)
{
    bool done = Unk0x00507f60(p_unk);
    if (!done) {
        done = Unk0x00508160(p_unk);
        if (!done) {
            done = Unk0x00508200(p_unk);
            if (!done) {
                done = Unk0x00508050(p_unk);
            }
        }
    }
    return done;
}

class CUnkIndexOf {
public:
    virtual void v00();
    virtual int Unk0x04(void* p_owner, int p_unk);
};

class CUnkCallee0x004ffad0 {
public:
    void Unk0x004ffad0(int p_index); // small_methods.cpp calls it so
};

class CUnkPicked {
public:
    void Unk0x00504810(CUnkIndexOf* p_index, int p_unk);

    char m_unk0x00[0xd0];
    int m_count; // 0xd0
};

// FUNCTION: KNIGHTRIDER 0x00504810
void CUnkPicked::Unk0x00504810(CUnkIndexOf* p_index, int p_unk)
{
    int index = p_index->Unk0x04(this, p_unk);
    if (index >= 0 && index < m_count) {
        reinterpret_cast<CUnkCallee0x004ffad0*>(this)->Unk0x004ffad0(index);
    }
}

struct CUnkDrivenParts {
    char m_unk0x00[0xe0];
    int m_has; // 0xe0
};

struct CUnkDrivenCar {
    char m_unk0x00[0x270];
    CUnkDrivenParts* m_parts; // 0x270
};

struct CUnkDrivenHolder {
    char m_unk0x00[8];
    CUnkDrivenCar* m_car; // 0x08
};

int Unk0x004c5070(float p_first, float p_second, float p_tolerance, float* p_difference); // leaf_methods_eleven.cpp

class CUnkPlayerStrategy {
public:
    void Unk0x00509a00(int p_unk);
    int Unk0x00509a40();
    void Unk0x00509a90(int p_value, int p_unk);
    void Unk0x0050bdf0(int p_unk);

    char m_unk0x00[0x28];
    CUnkDrivenHolder* m_holder; // 0x28
};

// FUNCTION: KNIGHTRIDER 0x00509a40
int CUnkPlayerStrategy::Unk0x00509a40()
{
    int sign = 0;
    float difference = 0.0f;
    char* vehicle = *reinterpret_cast<char**>(reinterpret_cast<char*>(m_holder) + 8);
    float speed = *reinterpret_cast<float*>(vehicle + 0x240);
    int result = Unk0x004c5070(speed, 0.0f, 2.5f, &difference);
    if (result > 0) {
        return 1;
    }
    if (result < 0) {
        return -1;
    }
    return sign;
}

// STUB: KNIGHTRIDER 0x00509a90
void CUnkPlayerStrategy::Unk0x00509a90(int p_value, int p_unk)
{
}

// STUB: KNIGHTRIDER 0x0050bdf0
void CUnkPlayerStrategy::Unk0x0050bdf0(int p_unk)
{
}

// FUNCTION: KNIGHTRIDER 0x00509a00
void CUnkPlayerStrategy::Unk0x00509a00(int p_unk)
{
    if (m_holder->m_car->m_parts->m_has) {
        Unk0x00509a90(Unk0x00509a40(), p_unk);
    }
    Unk0x0050bdf0(p_unk);
}

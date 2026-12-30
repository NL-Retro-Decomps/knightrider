// Short methods of drivers, gearboxes and vehicles: a wheel's name, signed powers, a driver's checks of one frame.
// CManualGearboxStrategy, CHumanVehicleDriver, CPlayerVehicleControllerStrategy and CGeneralVehicle are the game's
// names (from its RTTI) and are not declared here; the names below are ours.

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

class CUnkHumanDriver {
public:
    bool Unk0x005082e0(int p_unk);
    bool Unk0x00507f60(int p_unk);
    bool Unk0x00508160(int p_unk);
    bool Unk0x00508200(int p_unk);
    bool Unk0x00508050(int p_unk);
};

// STUB: KNIGHTRIDER 0x00507f60
bool CUnkHumanDriver::Unk0x00507f60(int p_unk)
{
    return false;
}

// STUB: KNIGHTRIDER 0x00508160
bool CUnkHumanDriver::Unk0x00508160(int p_unk)
{
    return false;
}

// STUB: KNIGHTRIDER 0x00508200
bool CUnkHumanDriver::Unk0x00508200(int p_unk)
{
    return false;
}

// STUB: KNIGHTRIDER 0x00508050
bool CUnkHumanDriver::Unk0x00508050(int p_unk)
{
    return false;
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

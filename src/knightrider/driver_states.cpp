// Two functions that reach the driver of a vehicle through dynamic_cast. The class names with CDavi,
// CHuman... and CVehicle... are the game's (from its RTTI); names with Unk in them and the members are ours.

#include "davi_string.h"

#include <string.h>

struct CUnkDriverProxy {
    char m_unk0x00[0x8];
    void* m_object; // 0x08
};

template <class T>
class CUnkDriverPtr {
public:
    T* Object() const { return static_cast<T*>(m_proxy->m_object); }
    T* Get() const { return !m_proxy ? 0 : Object(); }

    CUnkDriverProxy* m_proxy;
};

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();

    char m_unk0x04[0x70 - 0x04];
    DaviString m_unk0x70; // 0x70: the name
};

class CVehicleDriver {
public:
    virtual ~CVehicleDriver();

    char m_unk0x04[0xdc - 0x04];
    struct CUnkDriverVehicle* m_unk0xdc;   // 0xdc
    char m_unk0xe0[0x198 - 0xe0];
    bool m_unk0x198; // 0x198
    bool m_unk0x199; // 0x199
};

class CHumanVehicleDriver : public CDaviGameObject {
public:
    char m_unk0x74[0x198 - 0x74];
    bool m_unk0x198; // 0x198
    bool m_unk0x199; // 0x199
};

struct CUnkDriverList {
    char m_unk0x00[0x8];
    CUnkDriverPtr<CDaviGameObject>* m_unk0x08; // 0x08
    int m_unk0x0c;                             // 0x0c
};

struct CUnkDriverHeld {
    bool m_unk0x00;
    bool m_unk0x01;
    CHumanVehicleDriver* m_unk0x04; // 0x04
};

class CUnk0x004155b0 {
public:
    void Unk0x004155b0();

    char m_unk0x00[0x2c];
    CUnkDriverList* m_unk0x2c; // 0x2c
    char m_unk0x30[0x80 - 0x30];
    CUnkDriverHeld m_unk0x80[6]; // 0x80: what each human driver had, while it is taken from them
    int m_unk0xb0;               // 0xb0
};

// Takes the two settings from every human driver and keeps them.
// FUNCTION: KNIGHTRIDER 0x004155b0
void CUnk0x004155b0::Unk0x004155b0()
{
    m_unk0xb0 = 0;
    int count = m_unk0x2c->m_unk0x0c;
    for (int i = 0; i < count; i++) {
        CHumanVehicleDriver* driver = dynamic_cast<CHumanVehicleDriver*>(m_unk0x2c->m_unk0x08[i].Get());
        if (driver) {
            m_unk0x80[m_unk0xb0].m_unk0x00 = driver->m_unk0x198;
            m_unk0x80[m_unk0xb0].m_unk0x01 = driver->m_unk0x199;
            m_unk0x80[m_unk0xb0].m_unk0x04 = driver;
            driver->m_unk0x198 = false;
            driver->m_unk0x199 = false;
            m_unk0xb0++;
        }
    }
}

class CUnk0x0050b930 {
public:
    void Unk0x0050b930(float p_gas);
};

class CUnk0x0050b9b0 {
public:
    void Unk0x0050b9b0(int p_unk);
};

struct CUnkDriverBody {
    char m_unk0x00[0x70];
    DaviString m_unk0x70; // 0x70: the name
};

struct CUnkDriverVehicle {
    char m_unk0x00[0x8];
    CUnkDriverBody* m_unk0x08; // 0x08
};

class CUnk0x0050b4a0 {
public:
    float Unk0x0050b4a0();
};

class CUnk0x0050a740 {
public:
    void Unk0x0050a740(int p_unk);
    float Unk0x0050a760();

    char m_unk0x00[0x274];
    CUnk0x0050b4a0* m_unk0x274;
};

struct CUnkDriverTarget {
    char m_unk0x00[0x70];
    DaviString m_unk0x70; // 0x70: the name
    char m_unk0x74[0x314 - 0x74];
    bool m_unk0x314; // 0x314
};

struct CUnkDriverHandbrake {
    char m_unk0x00[0x104];
    bool m_unk0x104; // 0x104
};

struct CUnkDriverArray {
    CUnkDriverPtr<CVehicleDriver>* m_data;
    int m_count;
};

struct CUnkDriverWorld {
    char m_unk0x00[0x80];
    CUnkDriverArray m_unk0x80; // 0x80: the drivers
};

struct CUnkDriverEvent {
    float m_unk0x00;
    float m_unk0x04; // 0x04: the time since the last one
    char m_unk0x08[0x0c - 0x08];
    CUnkDriverWorld* m_unk0x0c; // 0x0c
};

float Unk0x004cbad0(float p_value, float p_low, float p_high);

class CUnk0x00426e50 {
public:
    void Unk0x00426e50(CUnkDriverEvent* p_event);

    char m_unk0x00[0x124];
    float m_unk0x124; // 0x124: the time in this round
    union {
        CUnkDriverTarget* m_target;
        CUnk0x0050a740* m_sound;
    } m_unk0x128;            // 0x128
    CVehicleDriver* m_unk0x12c; // 0x12c: the driver of the vehicle with the target's name
    char m_unk0x130[0x134 - 0x130];
    int m_unk0x134;   // 0x134: what it does
    float m_unk0x138; // 0x138
    float m_unk0x13c; // 0x13c
    float m_unk0x140; // 0x140
};

// Does not match yet: effective match only (other registers).
// FUNCTION: KNIGHTRIDER 0x00426e50
void CUnk0x00426e50::Unk0x00426e50(CUnkDriverEvent* p_event)
{
    if (!m_unk0x12c) {
        CUnkDriverArray& drivers = p_event->m_unk0x0c->m_unk0x80;
        for (int i = 0; i < drivers.m_count; i++) {
            CVehicleDriver* driver = drivers.m_data[i].Get();
            const char* driverText = driver->m_unk0xdc->m_unk0x08->m_unk0x70.Text();
            const char* targetText = m_unk0x128.m_target->m_unk0x70.Text();
            if (!_strcmpi(driverText, targetText)) {
                m_unk0x12c = driver;
            }
        }
    }
    switch (m_unk0x134) {
    case 1: {
        float current = m_unk0x128.m_sound->Unk0x0050a760();
        float rawVolume = (p_event->m_unk0x04) * m_unk0x138 + current;
        float volume = Unk0x004cbad0(rawVolume, 0.0f, 1.0f);
        m_unk0x128.m_sound->Unk0x0050a740(*reinterpret_cast<int*>(&volume));
        break;
    }
    case 2: {
        bool on = m_unk0x124 < m_unk0x13c;
        bool inverted = !on;
        bool targetFlag = m_unk0x128.m_target->m_unk0x314;
        if (targetFlag) {
            CHumanVehicleDriver* human = dynamic_cast<CHumanVehicleDriver*>(m_unk0x12c);
            human->m_unk0x198 = inverted;
            CVehicleDriver* vehicle = reinterpret_cast<CVehicleDriver*>(human);
            reinterpret_cast<CUnk0x0050b930*>(vehicle->m_unk0xdc)->Unk0x0050b930(0.0f);
            reinterpret_cast<CUnk0x0050b9b0*>(vehicle->m_unk0xdc)->Unk0x0050b9b0(1);
        }
        else {
            reinterpret_cast<CUnkDriverHandbrake*>(m_unk0x12c)->m_unk0x104 = on;
        }
        if (m_unk0x140 + m_unk0x13c < m_unk0x124) {
            m_unk0x124 = 0.0f;
        }
        m_unk0x124 += p_event->m_unk0x04;
        break;
    }
    }
}

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0050a760
float CUnk0x0050a740::Unk0x0050a760()
{
    return m_unk0x274->Unk0x0050b4a0();
}
#pragma auto_inline(on)

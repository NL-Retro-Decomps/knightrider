// Functions that had no stub yet: vector checks, a list, texts and a few state changes. The class names that
// start with C and no CUnk are the game's (from its RTTI); member names and method names are ours.

#include "davi_string.h"
#include "object_types.h"

#include <math.h>

extern const float g_unk0x0060e420; // 1.0

struct CUnkDirection {
    float Unk0x00402ed0();

    float m_x;
    float m_y;
    float m_z;
};

// Scales the vector to length one and returns the length it had; a vector of almost nothing becomes zero.
// FUNCTION: KNIGHTRIDER 0x00402ed0
float CUnkDirection::Unk0x00402ed0()
{
    float x = m_x;
    float y = m_y;
    float z = m_z;
    float length = static_cast<float>(sqrt(x * x + y * y + z * z));
    if (length > 1e-6f) {
        float scale = g_unk0x0060e420 / length;
        m_x *= scale;
        m_y *= scale;
        m_z *= scale;
    }
    else {
        length = 0.0f;
        m_x = 0.0f;
        m_y = 0.0f;
        m_z = 0.0f;
    }
    return length;
}

// Whether a point is inside the world.
// FUNCTION: KNIGHTRIDER 0x004b3460
int Unk0x004b3460(const float* p_point)
{
    if (p_point[0] < -31000.0f || p_point[0] > 31000.0f || p_point[1] < -31000.0f || p_point[1] > 31000.0f
        || p_point[2] < -31000.0f || p_point[2] > 31000.0f) {
        return 0;
    }
    return 1;
}

struct CUnkCurveData {
    char m_unk0x00[0x18];
    float m_value; // 0x18
};

class CUnkBlend {
public:
    float Unk0x004c7710(float p_amount);

    char m_unk0x00[0x0c];
    CUnkCurveData* m_data; // 0x0c
    float m_base;          // 0x10
    int m_unk0x14;
    float m_up;   // 0x18
    float m_down; // 0x1c
    bool m_on;    // 0x20
};

// FUNCTION: KNIGHTRIDER 0x004c7710
float CUnkBlend::Unk0x004c7710(float p_amount)
{
    if (!m_on) {
        return p_amount;
    }
    float value = m_data->m_value;
    if (p_amount > 0.001f) {
        value = value * m_up + m_base;
    }
    else {
        value = m_base - value * m_down;
    }
    if (value < 0.0f) {
        return 0.0f;
    }
    if (value > g_unk0x0060e420) {
        return g_unk0x0060e420;
    }
    return value;
}

struct CUnkToggleOwner {
    char m_unk0x00[0x8c];
    bool m_frozen; // 0x8c
};

struct CUnkToggleParent {
    char m_unk0x00[0x34];
    CUnkToggleOwner* m_owner; // 0x34
};

class CUnkToggle {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual bool Unk0x14(bool p_value);
    virtual void Unk0x18(bool p_value);
    virtual void Unk0x1c(bool p_value);

    void Unk0x004a71b0(bool p_value);

    char m_unk0x04[0x04];
    CUnkToggleParent* m_parent; // 0x08
    char m_unk0x0c[0x04];
    bool m_animated; // 0x10
    char m_unk0x11[0x1b];
    bool m_previous; // 0x2c
    bool m_target;   // 0x2d
    bool m_value;    // 0x2e
};

// FUNCTION: KNIGHTRIDER 0x004a71b0
void CUnkToggle::Unk0x004a71b0(bool p_value)
{
    if (p_value != m_value) {
        if (m_animated && !m_parent->m_owner->m_frozen) {
            Unk0x1c(p_value);
        }
        else if (Unk0x14(p_value)) {
            m_previous = m_target;
            m_target = p_value;
        }
        Unk0x18(p_value);
        m_value = p_value;
    }
}

class CUnkPointerList {
public:
    void Unk0x004a6b20(void* const& p_item);

    void** m_items; // 0x00
    int m_count;    // 0x04
};

// FUNCTION: KNIGHTRIDER 0x004a6b20
void CUnkPointerList::Unk0x004a6b20(void* const& p_item)
{
    for (int i = 0; i < m_count; i++) {
        if (m_items[i] == p_item) {
            void** to = &m_items[i];
            void** from = to + 1;
            void** end = m_items + m_count;
            while (from != end) {
                *to++ = *from++;
            }
            m_count--;
            return;
        }
    }
}

extern const float g_unk0x00613b5c;

// CFormSplash is the game's name; the slots are ours.
class CFormSplash {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58();
    virtual void Unk0x5c();
    virtual void Unk0x60();
    virtual void Unk0x64();
    virtual void Unk0x68();
    virtual void Unk0x6c();
    virtual void Unk0x70();
    virtual void Unk0x74();
    virtual void Unk0x78();
    virtual void Unk0x7c();
    virtual void Unk0x80();
    virtual void Unk0x84();
    virtual void Unk0x88();
    virtual void Unk0x8c(int p_unk);

    void Unk0x0054a290(int p_key);

    char m_unk0x04[0x284 - 0x04];
    int m_busy; // 0x284
    char m_unk0x288[0x2e0 - 0x288];
    float m_times[5]; // 0x2e0
    float m_time;     // 0x2f4
    float m_from;     // 0x2f8
    float m_to;       // 0x2fc
    bool m_fading;    // 0x300
    char m_unk0x301[4];
    bool m_done; // 0x305
    char m_unk0x306[2];
    int m_step; // 0x308

    float Time(int p_step) const { return m_times[p_step]; }
};

// FUNCTION: KNIGHTRIDER 0x0054a290
void CFormSplash::Unk0x0054a290(int p_key)
{
    if (!m_busy) {
        if (p_key == 1) {
            Unk0x8c(0);
        }
        else {
            m_time = Time(m_step);
            m_from = g_unk0x00613b5c;
            m_to = 1.0f;
            m_fading = true;
            m_done = false;
        }
    }
}

// VTABLE: KNIGHTRIDER 0x00615130
class CVehicleDetectionPhantomObjectType : public CDaviGameObjectPhantomType {
public:
    CVehicleDetectionPhantomObjectType();
    virtual ~CVehicleDetectionPhantomObjectType();

    int m_unk0x34;
    DaviString m_unk0x38;
    bool m_unk0x3c;
    int m_unk0x40;
    int m_unk0x44;
    int m_unk0x48;
    DaviString m_unk0x4c;
};

// FUNCTION: KNIGHTRIDER 0x0050d000
CVehicleDetectionPhantomObjectType::CVehicleDetectionPhantomObjectType()
    : CDaviGameObjectPhantomType("VehicleDetectionPhantomObject"), m_unk0x34(0), m_unk0x38(""), m_unk0x3c(false),
      m_unk0x40(0), m_unk0x44(0), m_unk0x48(0), m_unk0x4c("TimeTrial")
{
}

class CUnk0x0050b990 {
public:
    void Unk0x0050b990(int p_unk);
};

class CUnk0x0050b9d0 {
public:
    void Unk0x0050b9d0(int p_unk);
};

struct CUnkRacer {
    char m_unk0x00[0xdc];
    CUnk0x0050b990* m_controls; // 0xdc
    char m_unk0xe0[0x198 - 0xe0];
    bool m_first;  // 0x198
    bool m_second; // 0x199
};

struct CUnkRacerEntry {
    bool m_first;
    bool m_second;
    CUnkRacer* m_racer; // 0x04
};

class CUnkRacers {
public:
    void Unk0x00415660();

    char m_unk0x00[0x80];
    CUnkRacerEntry m_entries[6]; // 0x80
    int m_count;                 // 0xb0
};

// FUNCTION: KNIGHTRIDER 0x00415660
void CUnkRacers::Unk0x00415660()
{
    for (int i = 0; i < m_count; i++) {
        m_entries[i].m_racer->m_first = m_entries[i].m_first;
        m_entries[i].m_racer->m_second = m_entries[i].m_second;
        m_entries[i].m_racer->m_controls->Unk0x0050b990(0x3f800000); // 1.0f
        reinterpret_cast<CUnk0x0050b9d0*>(m_entries[i].m_racer->m_controls)->Unk0x0050b9d0(0);
    }
}

class CLeaf0x00420e00 {
public:
    void Unk0x00420e00(const DaviString& p_text); // matched in leaf_getters_50f.cpp
};

class CUnkChoice {
public:
    void Unk0x004210c0();
    DaviString Unk0x004211d0();

    char m_unk0x00[0x98];
    DaviString* m_names; // 0x98
    int m_count;         // 0x9c
    int m_unk0xa0;
    int m_current;       // 0xa4
    DaviString m_label;  // 0xa8
};

// FUNCTION: KNIGHTRIDER 0x004210c0
void CUnkChoice::Unk0x004210c0()
{
    if (m_current >= 0 && m_current < m_count) {
        reinterpret_cast<CLeaf0x00420e00*>(this)->Unk0x00420e00(
            DaviString::Format("%s : %s", m_label.Text(), m_names[m_current].Text()));
    }
    else {
        reinterpret_cast<CLeaf0x00420e00*>(this)->Unk0x00420e00(m_label);
    }
}

// FUNCTION: KNIGHTRIDER 0x004211d0
DaviString CUnkChoice::Unk0x004211d0()
{
    DaviString name;
    if (m_current >= 0 && m_current < m_count) {
        name = m_names[m_current];
    }
    else {
        name = "";
    }
    return name;
}

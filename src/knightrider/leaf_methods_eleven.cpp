// Functions that had no stub yet: questions about the type of an engine object, listeners that are told of a
// value, and small calculations. CDaviMenuPropertyVisible is the game's name (from its RTTI); the other names
// are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

extern const float g_unk0x00614968; // 3.0
extern const float g_unk0x0061007c; // 0.25
extern const float g_unk0x0060e420; // 1.0

// The type records of the engine: each one points at the record of its base class.
class CUnkRtti {
public:
    const char* m_name;
    const CUnkRtti* m_base; // 0x04
};

extern CUnkRtti g_unk0x0065ce40; // defined in scene_collect.cpp

// GLOBAL: KNIGHTRIDER 0x0065cd78
CUnkRtti g_unk0x0065cd78;

// GLOBAL: KNIGHTRIDER 0x0065ce30
CUnkRtti g_unk0x0065ce30;

class CUnkNiObject {
public:
    virtual void Unk0x00();
    virtual const CUnkRtti* GetRtti() const; // vtable+0x04

    bool IsKindOf(const CUnkRtti* p_rtti) const
    {
        for (const CUnkRtti* rtti = GetRtti(); rtti; rtti = rtti->m_base) {
            if (rtti == p_rtti) {
                return true;
            }
        }
        return false;
    }
};

inline CUnkNiObject* Cast(const CUnkRtti* p_rtti, CUnkNiObject* p_object)
{
    return p_object ? (p_object->IsKindOf(p_rtti) ? p_object : 0) : 0;
}

class CUnkSwitched : public CUnkNiObject {
public:
    char m_unk0x04[0xe0 - 0x04];
    bool m_enabled; // 0xe0
};

// The same choice, written so that the result is not tested again.
inline CUnkNiObject* CastEarly(const CUnkRtti* p_rtti, CUnkNiObject* p_object)
{
    if (!p_object) {
        return 0;
    }
    return p_object->IsKindOf(p_rtti) ? p_object : 0;
}

// FUNCTION: KNIGHTRIDER 0x004a5cc0
void Unk0x004a5cc0(CUnkNiObject* p_object, int p_enabled)
{
    if (p_object && p_object->IsKindOf(&g_unk0x0065ce40)) {
        static_cast<CUnkSwitched*>(CastEarly(&g_unk0x0065ce40, p_object))->m_enabled = p_enabled != 0;
    }
}

struct CUnkChildren {
    char m_unk0x00[0xe4];
    CUnkNiObject** m_items; // 0xe4
    int m_unk0xe8;
    unsigned int m_count; // 0xec
};

// The first child of a node that has one type.
// FUNCTION: KNIGHTRIDER 0x004c5220
CUnkNiObject* Unk0x004c5220(const CUnkChildren* p_node)
{
    for (unsigned int i = 0; i < p_node->m_count; i++) {
        CUnkNiObject* child = Cast(&g_unk0x0065cd78, p_node->m_items[i]);
        if (child) {
            return child;
        }
    }
    return 0;
}

class CUnkTagged : public CUnkNiObject {
public:
    char m_unk0x04[0x0c];
    CUnkTagged* m_parent; // 0x10
    const char* m_tag;    // 0x14
};

class CUnk0x00530cd0 {
public:
    int Unk0x00530cd0();
};

// The tag of the closest object of one type, from a node upwards.
// FUNCTION: KNIGHTRIDER 0x0048df90
const char* Unk0x0048df90(CUnk0x00530cd0* p_from)
{
    for (CUnkTagged* node = reinterpret_cast<CUnkTagged*>(p_from->Unk0x00530cd0()); node; node = node->m_parent) {
        CUnkTagged* tagged = static_cast<CUnkTagged*>(Cast(&g_unk0x0065ce30, node));
        if (tagged) {
            return tagged->m_tag ? tagged->m_tag : "";
        }
    }
    return "";
}

struct CUnkPlane {
    float m_x;
    float m_y;
    float m_z;
    float m_distance;
};

struct CUnkPlaneSet {
    char m_unk0x00[0x1b8];
    CUnkPlane** m_planes; // 0x1b8
    char m_unk0x1bc[0x10];
    int m_count; // 0x1cc
};

struct CUnkSphere {
    float m_x;
    float m_y;
    float m_z;
    float m_radius;
};

// Whether a sphere lies on the outer side of one of the planes.
// Does not match yet, and the two answers are SWAPPED here. CONFIRMED: the original returns true for the first plane
// that has the sphere outside (0x0048eb26 to 0x0048eb32) and false after the last one (0x0048eb36). Written like that
// the compiler puts the end of the loop in another order, which scores lower than this.
// FUNCTION: KNIGHTRIDER 0x0048eae0
bool Unk0x0048eae0(const CUnkPlaneSet* p_set, const CUnkSphere* p_sphere)
{
    for (int i = p_set->m_count - 1; i >= 0; i--) {
        const CUnkPlane* plane = p_set->m_planes[i];
        float outside = -p_sphere->m_radius;
        if (plane->m_y * p_sphere->m_y + plane->m_z * p_sphere->m_z + plane->m_x * p_sphere->m_x - plane->m_distance
            <= outside) {
            return false;
        }
    }
    return true;
}

struct CUnkSceneFlags {
    char m_unk0x00[0x14];
    unsigned short m_flags; // 0x14
};

struct CUnkVisibleSettings {
    char m_unk0x00[0x8c];
    bool m_live; // 0x8c
};

class CUnkVisibleControl {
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
    virtual void Unk0x4c(bool p_value);

    char m_unk0x04[0x30];
    CUnkVisibleSettings* m_settings; // 0x34
    char m_unk0x38[0x94 - 0x38];
    bool m_hasNode; // 0x94
    char m_unk0x95[3];
    CUnkSceneFlags* m_node; // 0x98
    char m_unk0x9c[0x218 - 0x9c];
    bool m_hidden; // 0x218
    bool m_forced; // 0x219
};

class CDaviMenuPropertyVisible {
public:
    bool Unk0x00491600(bool p_visible);

    char m_unk0x00[0x08];
    CUnkVisibleControl* m_owner; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x00491600
bool CDaviMenuPropertyVisible::Unk0x00491600(bool p_visible)
{
    CUnkVisibleControl* control = m_owner;
    if (control && (control->m_forced || control->m_settings->m_live)) {
        CUnkSceneFlags* node = control->m_hasNode ? control->m_node : 0;
        if (!p_visible) {
            node->m_flags |= 1;
        }
        else {
            node->m_flags &= ~1;
        }
        control->m_hidden = !p_visible;
        control->Unk0x4c(p_visible);
    }
    return true;
}

struct CUnkEventRow {
    void Clear()
    {
        CDaviRCPtr<CDaviRC>* end = m_items + m_count;
        for (CDaviRCPtr<CDaviRC>* event = m_items; event != end; event++) {
            event->~CDaviRCPtr<CDaviRC>();
        }
        m_count = 0;
    }

    CDaviRCPtr<CDaviRC>* m_items; // 0x00
    int m_count;                  // 0x04
};

class CUnkInput {
public:
    void Unk0x004c6790(float p_time);

    char m_unk0x00[0x10];
    float m_now;   // 0x10
    float m_last;  // 0x14
    float m_delta; // 0x18
    char m_unk0x1c[0x3c - 0x1c];
    CUnkEventRow m_events; // 0x3c
};

// A new frame: keeps the time passed and drops the events of the last one.
// FUNCTION: KNIGHTRIDER 0x004c6790
void CUnkInput::Unk0x004c6790(float p_time)
{
    m_delta = p_time - m_last;
    m_now = p_time;
    m_last = p_time;
    m_events.Clear();
}

class CUnkFirstBase {
    int m_unk0x00;
};

class CUnkSecondBase {
    int m_unk0x00;
};

class CUnkTarget : public CUnkFirstBase, public CUnkSecondBase {};

class CUnkValueListener : public CDaviRC {
public:
    void Call(int p_value)
    {
        if (m_target && m_method) {
            (m_target->*m_method)(p_value);
        }
    }

    void (CUnkTarget::*m_method)(int); // 0x08
    CUnkTarget* m_target;              // 0x10
};

class CUnkValueListeners {
public:
    void Unk0x0049dcc0(int p_value);

    CDaviRCPtr<CUnkValueListener>* m_items; // 0x00
    int m_count;                            // 0x04
};

// FUNCTION: KNIGHTRIDER 0x0049dcc0
void CUnkValueListeners::Unk0x0049dcc0(int p_value)
{
    for (int i = 0; i < m_count; i++) {
        CDaviRCPtr<CUnkValueListener> listener = m_items[i];
        if (listener.Get()) {
            listener->Call(p_value);
        }
    }
}

// The guard byte of the limit below. The compiler gives it this name.
// GLOBAL: KNIGHTRIDER 0x0065bc98
// ?$S1@?1??Unk0x00501240@@YAHPBM@Z@4EA

// Whether a point on the flat lies outside a small circle.
// FUNCTION: KNIGHTRIDER 0x00501240
int Unk0x00501240(const float* p_point)
{
    static float s_limit = g_unk0x00614968 * g_unk0x00614968 * 0.25f;
    float x = p_point[0];
    float y = p_point[1];
    return x * x + y * y > s_limit ? 1 : 0;
}

// Which of two values is ahead by at least the tolerance, and by how much.
// FUNCTION: KNIGHTRIDER 0x004c5070
int Unk0x004c5070(float p_first, float p_second, float p_tolerance, float* p_difference)
{
    *p_difference = 0.0f;
    if (p_first > p_second) {
        float difference = p_first - p_second;
        if (difference < p_tolerance) {
            return 0;
        }
        *p_difference = difference;
        return 1;
    }
    float difference = p_second - p_first;
    if (difference < p_tolerance) {
        return 0;
    }
    *p_difference = difference;
    return -1;
}

int Unk0x0051e080(void* p_first, void* p_second); // matched in leaf_getters_50e.cpp

inline const int& Smaller(const int& p_first, const int& p_second)
{
    return p_second < p_first ? p_second : p_first;
}

class CUnkLead {
public:
    float Unk0x0051ee20(void* p_first, void* p_second) const;
    float Unk0x0051ee80(void* p_first, void* p_second, float* p_x, float* p_y, int p_unused);

    int m_ahead;    // 0x00
    int m_behind;   // 0x04
    float m_rightX; // 0x08
    float m_rightY; // 0x0c
    float m_middleX; // 0x10
    float m_middleY; // 0x14
    float m_leftX;   // 0x18
    float m_leftY;   // 0x1c
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0051ee20
float CUnkLead::Unk0x0051ee20(void* p_first, void* p_second) const
{
    int difference = Unk0x0051e080(p_first, p_second);
    if (difference < 0) {
        int limit = m_behind;
        return static_cast<float>(Smaller(-difference, limit)) / limit * -1.0f;
    }
    int limit = m_ahead;
    return static_cast<float>(Smaller(difference, limit)) / limit;
}

#pragma auto_inline(on)

// Goes from the middle point towards one of the two others, as far as the number says.
// FUNCTION: KNIGHTRIDER 0x0051ee80
float CUnkLead::Unk0x0051ee80(void* p_first, void* p_second, float* p_x, float* p_y, int p_unused)
{
    float t = Unk0x0051ee20(p_first, p_second);
    if (t >= 0.0f) {
        *p_x = (m_leftX - m_middleX) * t + m_middleX;
        *p_y = (m_leftY - m_middleY) * t + m_middleY;
    }
    else {
        float u = -t;
        *p_x = (m_rightX - m_middleX) * u + m_middleX;
        *p_y = (m_rightY - m_middleY) * u + m_middleY;
    }
    return t;
}

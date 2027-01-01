// Functions that had no stub yet: listeners of menu properties, searches in lists, the brightness of a colour, a
// clock and the helpers of a row of named objects. All names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

extern const float g_unk0x0060e420; // 1.0

class CUnkOwner;

class CUnkFirstBase {
    int m_unk0x00;
};

class CUnkSecondBase {
    int m_unk0x00;
};

class CUnkTarget : public CUnkFirstBase, public CUnkSecondBase {};

class CUnkDelegate : public CDaviRC {
public:
    void Call(CUnkOwner* p_owner)
    {
        if (m_target && m_method) {
            (m_target->*m_method)(p_owner);
        }
    }

    void (CUnkTarget::*m_method)(CUnkOwner*); // 0x08
    CUnkTarget* m_target;                     // 0x10
};

class CUnkProperty0x4a6b80 : public CDaviRC {
public:
    void Unk0x4a6b80();

    CUnkOwner* m_owner; // 0x08
    char m_unk0x0c[0x14 - 0x0c];
    CDaviRCPtr<CUnkDelegate>* m_delegates; // 0x14
    int m_count;                           // 0x18
    char m_unk0x1c[0x2c - 0x1c];
    bool m_value;   // 0x2c
    bool m_initial; // 0x2d
};

// FUNCTION: KNIGHTRIDER 0x004a6b80
void CUnkProperty0x4a6b80::Unk0x4a6b80()
{
    CUnkOwner* owner = m_owner;
    for (int i = 0; i < m_count; i++) {
        CDaviRCPtr<CUnkDelegate> delegate = m_delegates[i];
        if (delegate.Get()) {
            delegate->Call(owner);
        }
    }
    m_value = m_initial;
}

class CUnkProperty0x4a6d40 : public CDaviRC {
public:
    void Unk0x4a6d40();

    CUnkOwner* m_owner; // 0x08
    char m_unk0x0c[0x14 - 0x0c];
    CDaviRCPtr<CUnkDelegate>* m_delegates; // 0x14
    int m_count;                           // 0x18
    char m_unk0x1c[0x2c - 0x1c];
    int m_value;   // 0x2c
    int m_initial; // 0x30
};

// FUNCTION: KNIGHTRIDER 0x004a6d40
void CUnkProperty0x4a6d40::Unk0x4a6d40()
{
    CUnkOwner* owner = m_owner;
    for (int i = 0; i < m_count; i++) {
        CDaviRCPtr<CUnkDelegate> delegate = m_delegates[i];
        if (delegate.Get()) {
            delegate->Call(owner);
        }
    }
    m_value = m_initial;
}

struct CUnkNearestNode {
    char m_unk0x00[0x08];
    float m_place[3]; // 0x08
};

class CUnkNearestList {
public:
    int Unk0x004ae1c0(const float* p_point) const;

    char m_unk0x00[0x08];
    CUnkNearestNode** m_nodes; // 0x08
    int m_count;               // 0x0c
};

// The number of the closest node, or -1 when there is none.
// FUNCTION: KNIGHTRIDER 0x004ae1c0
int CUnkNearestList::Unk0x004ae1c0(const float* p_point) const
{
    float best = 3.402823466e+38f;
    int result = -1;
    for (int i = 0; i < m_count; i++) {
        const float* place = m_nodes[i]->m_place;
        float x = p_point[0] - place[0];
        float y = p_point[1] - place[1];
        float z = p_point[2] - place[2];
        float distance = x * x + y * y + z * z;
        if (result == -1 || distance < best) {
            best = distance;
            result = i;
        }
    }
    return result;
}

// The lighting of a vehicle (the game's name), as far as it is needed here; vehicle_lighting.h has all of it.
class CVehicleLighting {
public:
    float Unk0x00510810(const float* p_colour) const;

    char m_unk0x00[0x60];
    float m_dimmer;    // 0x60
    float m_maxDimmer; // 0x64
    float m_multiply;  // 0x68
    char m_unk0x6c[0x84 - 0x6c];
    bool m_quadratic; // 0x84
};

// FUNCTION: KNIGHTRIDER 0x00510810
float CVehicleLighting::Unk0x00510810(const float* p_colour) const
{
    float value = p_colour[2] * 0.114f + p_colour[1] * 0.587f + p_colour[0] * 0.299f;
    if (m_quadratic) {
        value *= value;
    }
    value = (value * (m_maxDimmer - m_dimmer) + m_dimmer) * m_multiply;
    if (value > g_unk0x0060e420) {
        return g_unk0x0060e420;
    }
    if (value < 0.0f) {
        return 0.0f;
    }
    return value;
}

class CUnkStopwatch {
public:
    float Unk0x004de360(); // the time; state_forwarders.cpp
};

class CUnkClock {
public:
    void Unk0x004b44f0();

    char m_unk0x00[0x20];
    float m_now;     // 0x20
    float m_step;    // 0x24
    int m_frames;    // 0x28
    float m_maxStep; // 0x2c
    float m_lost;    // 0x30
};

// A new frame. A step that is too long is cut off, and the clock keeps what it lost.
// FUNCTION: KNIGHTRIDER 0x004b44f0
void CUnkClock::Unk0x004b44f0()
{
    if (!m_frames) {
        m_step = 0.0f;
        m_now = reinterpret_cast<CUnkStopwatch*>(this)->Unk0x004de360();
    }
    else {
        float now = reinterpret_cast<CUnkStopwatch*>(this)->Unk0x004de360() - m_lost;
        m_step = now - m_now;
        m_now = now;
        if (m_step > m_maxStep) {
            float lost = m_step - m_maxStep;
            m_step = m_maxStep;
            m_now = now - lost;
            m_lost += lost;
        }
    }
    m_frames++;
}

class CUnkEntry : public CDaviRC {
public:
    int m_value; // 0x08
};

class CUnkEntryRef {
public:
    CUnkEntryRef& operator=(const CUnkEntryRef& p_other);

    CDaviRCPtr<CUnkEntry> m_entry; // 0x00
};

// Takes another entry, but none that has no value.
// FUNCTION: KNIGHTRIDER 0x004b4170
CUnkEntryRef& CUnkEntryRef::operator=(const CUnkEntryRef& p_other)
{
    if (&p_other != this) {
        if (!p_other.m_entry.Get() || !p_other.m_entry->m_value) {
            m_entry = static_cast<CUnkEntry*>(0);
        }
        else {
            m_entry = p_other.m_entry;
        }
    }
    return *this;
}

// A flag and a number in the same room. Its copy writes both, as in leaf_methods_three.cpp.
struct CUnkTagged {
    CUnkTagged(const CUnkTagged& p_other)
    {
        m_flag = p_other.m_flag;
        m_number = p_other.m_number;
    }

    union {
        char m_flag;
        int m_number;
    };
};

// A counted object that is deleted without a mark in its count. The functions below show no such mark, other than those
// with a CDaviRC. The names are ours.
struct CUnkPlainCounted {
    virtual ~CUnkPlainCounted();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkPlainPtr {
    CUnkPlainPtr(const CUnkPlainPtr& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->m_refs++;
        }
    }

    void operator=(const CUnkPlainPtr& p_other)
    {
        if (p_other.m_object) {
            p_other.m_object->m_refs++;
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_other.m_object;
    }

    CUnkPlainCounted* m_object; // 0x00
};

struct CUnkNamedObject {
    CUnkTagged m_id;                // 0x00
    DaviString m_name;              // 0x04
    CUnkPlainPtr m_object;          // 0x08
    int m_first;                    // 0x0c
    int m_second;                   // 0x10
    int m_third;                    // 0x14
};

// The helpers of a growing row of these, as in davi_array.h. The loops are written out: through the templates there the
// items are copied to other registers first.
// FUNCTION: KNIGHTRIDER 0x00518f00
CUnkNamedObject* Unk0x00518f00(const CUnkNamedObject* p_from, const CUnkNamedObject* p_end, CUnkNamedObject* p_to)
{
    for (; p_from != p_end; p_from++, p_to++) {
        new (p_to) CUnkNamedObject(*p_from);
    }
    return p_to;
}

// FUNCTION: KNIGHTRIDER 0x00518f70
CUnkNamedObject* Unk0x00518f70(const CUnkNamedObject& p_item, int p_count, CUnkNamedObject* p_to)
{
    for (; p_count-- > 0; p_to++) {
        new (p_to) CUnkNamedObject(p_item);
    }
    return p_to;
}

// FUNCTION: KNIGHTRIDER 0x00518fe0
void Unk0x00518fe0(const CUnkNamedObject& p_item, int p_count, CUnkNamedObject* p_to)
{
    for (; p_count-- > 0; p_to++) {
        *p_to = p_item;
    }
}

// FUNCTION: KNIGHTRIDER 0x00519060
void Unk0x00519060(CUnkNamedObject* p_from, CUnkNamedObject* p_end, CUnkNamedObject* p_to)
{
    while (p_from != p_end) {
        *--p_to = *--p_end;
    }
}

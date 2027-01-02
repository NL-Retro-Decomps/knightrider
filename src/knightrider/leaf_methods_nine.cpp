// Functions that had no stub yet: circles around an axis, a timed slide, pointer changes and small state
// steps. The class names and method names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

#include <math.h>

extern const float g_unk0x00613b5c;
extern const float g_unk0x0060e420; // 1.0

struct CUnkPoint3 {
    float x;
    float y;
    float z;
};

// Wraps a flat point onto a cylinder of the given radius, one method per axis the cylinder lies along.
class CUnkBend {
public:
    void Unk0x004ef240(CUnkPoint3& p_out, const CUnkPoint3& p_point) const;
    void Unk0x004ef2d0(CUnkPoint3& p_out, const CUnkPoint3& p_point) const;
    void Unk0x004ef360(CUnkPoint3& p_out, const CUnkPoint3& p_point) const;

    char m_unk0x00[0x110];
    float m_radius; // 0x110
};

// FUNCTION: KNIGHTRIDER 0x004ef240
void CUnkBend::Unk0x004ef240(CUnkPoint3& p_out, const CUnkPoint3& p_point) const
{
    if (m_radius == 0.0f) {
        p_out = p_point;
        return;
    }
    float height = p_point.y;
    float angle = 3.14159265f - p_point.z / m_radius;
    p_out.x = p_point.x;
    float cosine = static_cast<float>(cos(angle));
    float up = cosine;
    float sine = static_cast<float>(sin(angle));
    p_out.y = (up + g_unk0x0060e420) * m_radius - cosine * height;
    p_out.z = sine * m_radius - sine * height;
}

// FUNCTION: KNIGHTRIDER 0x004ef2d0
void CUnkBend::Unk0x004ef2d0(CUnkPoint3& p_out, const CUnkPoint3& p_point) const
{
    if (m_radius == 0.0f) {
        p_out = p_point;
        return;
    }
    float height = p_point.x;
    float angle = 3.14159265f - p_point.z / m_radius;
    float cosine = static_cast<float>(cos(angle));
    float up = cosine;
    float sine = static_cast<float>(sin(angle));
    p_out.x = (up + g_unk0x0060e420) * m_radius - cosine * height;
    p_out.y = p_point.y;
    p_out.z = sine * m_radius - sine * height;
}

// FUNCTION: KNIGHTRIDER 0x004ef360
void CUnkBend::Unk0x004ef360(CUnkPoint3& p_out, const CUnkPoint3& p_point) const
{
    if (m_radius == 0.0f) {
        p_out = p_point;
        return;
    }
    float height = p_point.x;
    float angle = 3.14159265f - p_point.y / m_radius;
    float cosine = static_cast<float>(cos(angle));
    float up = cosine;
    float sine = static_cast<float>(sin(angle));
    p_out.x = (up + g_unk0x0060e420) * m_radius - cosine * height;
    p_out.y = sine * m_radius - sine * height;
    p_out.z = p_point.z;
}

class CUnkSlide {
public:
    bool Unk0x004ff740(float p_step);

    float m_length;   // 0x00
    float m_time;     // 0x04
    float m_fraction; // 0x08
    bool m_changed;   // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x004ff740
bool CUnkSlide::Unk0x004ff740(float p_step)
{
    bool changed = true;
    if (m_length != g_unk0x00613b5c) {
        if (m_time == g_unk0x00613b5c) {
            m_time = p_step + m_length;
            m_fraction = 1.0f;
        }
        else if (p_step > m_time) {
            m_fraction = 0.0f;
            changed = false;
        }
        else if (m_length > 0.0f) {
            m_fraction = (m_time - p_step) / m_length;
        }
        else {
            m_fraction = 0.0f;
        }
    }
    m_changed = changed;
    return changed;
}

// Counted like the engine's objects: nothing is written to the count before the object is deleted.
class CUnkCounted {
public:
    virtual ~CUnkCounted();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

template <class T>
class CUnkRef {
public:
    CUnkRef(const CUnkRef<T>& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkRef()
    {
        if (m_object) {
            m_object->Release();
        }
    }
    void operator=(const CUnkRef<T>& p_other)
    {
        if (p_other.m_object) {
            p_other.m_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_other.m_object;
    }

    T* m_object;
};

class CUnkDial : public CUnkCounted {
public:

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
    virtual void Unk0x60(float p_value, int p_unk);
};

class CUnkDialOwner {
public:
    void Unk0x00552ad0(float p_value);

    char m_unk0x00[0x94];
    bool m_shown; // 0x94
    char m_unk0x95[3];
    CUnkRef<CUnkDial> m_dial; // 0x98
    char m_unk0x9c[0xe0 - 0x9c];
    float m_base;  // 0xe0
    float m_range; // 0xe4
};

// FUNCTION: KNIGHTRIDER 0x00552ad0
void CUnkDialOwner::Unk0x00552ad0(float p_value)
{
    if (p_value < 0.0f) {
        p_value = 0.0f;
    }
    else if (p_value > g_unk0x0060e420) {
        p_value = 1.0f;
    }
    if (m_shown) {
        CUnkRef<CUnkDial> dial = m_dial;
        if (dial.m_object) {
            dial.m_object->Unk0x60(p_value * m_range + m_base, 1);
        }
    }
}

struct CUnkRiderBody {
    char m_unk0x00[0x270];
    void* m_rider; // 0x270
};

class CUnkSeat : public CDaviRC {
public:
    CUnkRiderBody* m_body; // 0x08
};

class CUnkSeatOwner {
public:
    void Unk0x00410880(CDaviRCPtr<CUnkSeat> p_seat);

    char m_unk0x00[0xdc];
    CDaviRCPtr<CUnkSeat> m_seat; // 0xdc
};

// FUNCTION: KNIGHTRIDER 0x00410880
void CUnkSeatOwner::Unk0x00410880(CDaviRCPtr<CUnkSeat> p_seat)
{
    if (m_seat != p_seat.Get()) {
        if (m_seat.Get()) {
            m_seat->m_body->m_rider = 0;
        }
        if (p_seat.Get()) {
            p_seat->m_body->m_rider = this;
        }
        m_seat = p_seat;
    }
}

class CUnkHolder {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual bool Unk0x14(CUnkRef<CUnkCounted> p_object);

    void Unk0x004a91c0(CUnkRef<CUnkCounted> p_object);

    void Unk0x004a9160(bool p_play, CUnkRef<CUnkCounted> p_object);

    char m_unk0x04[0x11 - 0x04];
    bool m_unk0x11;
    char m_unk0x12[0x2c - 0x12];
    CUnkRef<CUnkCounted> m_previous; // 0x2c
    CUnkRef<CUnkCounted> m_current;  // 0x30
};

// FUNCTION: KNIGHTRIDER 0x004a9160
void CUnkHolder::Unk0x004a9160(bool p_play, CUnkRef<CUnkCounted> p_object)
{
    if (p_play) {
        if (p_object.m_object != m_current.m_object) {
            Unk0x10();
            Unk0x004a91c0(p_object);
            m_unk0x11 = p_play;
        }
    }
    else {
        m_unk0x11 = false;
        Unk0x0c();
    }
}

// FUNCTION: KNIGHTRIDER 0x004a91c0
void CUnkHolder::Unk0x004a91c0(CUnkRef<CUnkCounted> p_object)
{
    if (Unk0x14(p_object)) {
        m_previous = m_current;
        m_current = p_object;
    }
}

class CUnkStateScreen {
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
    virtual void Unk0x6c(int p_key);
    virtual void Unk0x70(int p_key);
    virtual void Unk0x74(int p_key);
    virtual void Unk0x78(int p_key);

    void Unk0x0051cb10(int p_key);

    char m_unk0x04[0x0c];
    int m_state; // 0x10
};

// FUNCTION: KNIGHTRIDER 0x0051cb10
void CUnkStateScreen::Unk0x0051cb10(int p_key)
{
    switch (m_state) {
    case 0:
        Unk0x40();
        break;
    case 1:
        Unk0x74(p_key);
        Unk0x44();
        break;
    case 2:
        Unk0x78(p_key);
        Unk0x4c();
        break;
    case 4:
        Unk0x6c(p_key);
        break;
    case 3:
        Unk0x70(p_key);
        break;
    }
}

class CUnkEntry : public CDaviRC {
public:
    int m_value; // 0x08
};

// Copies the pointers of a range and drops those without a value.
// FUNCTION: KNIGHTRIDER 0x0052ee80
void Unk0x0052ee80(CDaviRCPtr<CUnkEntry>* p_first, CDaviRCPtr<CUnkEntry>* p_last, CDaviRCPtr<CUnkEntry>* p_out)
{
    for (; p_first != p_last; p_first++, p_out++) {
        if (p_first != p_out) {
            if (!p_first->Get() || !(*p_first)->m_value) {
                *p_out = static_cast<CUnkEntry*>(0);
            }
            else {
                *p_out = *p_first;
            }
        }
    }
}

struct CUnkSpot {
    char m_unk0x00[0x20];
    int m_kind; // 0x20
    float m_x;  // 0x24
    float m_y;  // 0x28
};

class CUnkSpots {
public:
    CUnkSpot* Unk0x004ad2b0(const float* p_point, int p_kind) const;

    char m_unk0x00[0x68];
    CUnkSpot** m_spots; // 0x68
    int m_count;        // 0x6c
};

// The closest spot of one kind on the flat, or of any kind when the kind is -1.
// FUNCTION: KNIGHTRIDER 0x004ad2b0
CUnkSpot* CUnkSpots::Unk0x004ad2b0(const float* p_point, int p_kind) const
{
    float best = 3.402823466e+38f;
    CUnkSpot* result = 0;
    for (int i = 0; i < m_count; i++) {
        if (p_kind == -1 || p_kind == m_spots[i]->m_kind) {
            float x = p_point[0] - m_spots[i]->m_x;
            float y = p_point[1] - m_spots[i]->m_y;
            float distance = x * x + y * y;
            if (distance < best) {
                best = distance;
                result = m_spots[i];
            }
        }
    }
    return result;
}

struct CUnkGearBody {
    char m_unk0x00[0x120];
    float m_speed; // 0x120
};

struct CUnkGearOwner {
    char m_unk0x00[0x14];
    CUnkGearBody* m_body; // 0x14
};

class CUnkGauge {
public:
    float Unk0x0042f260() const;

    char m_unk0x00[0xc4];
    CUnkGearOwner* m_owner; // 0xc4
    char m_unk0xc8[0x3b4 - 0xc8];
    int m_mode; // 0x3b4
    int m_unk0x3b8;
    float m_high; // 0x3bc
    float m_low;  // 0x3c0
};

static inline float Within(float p_value, float p_low, float p_high)
{
    if (p_value < p_low) {
        return p_low;
    }
    if (p_value > p_high) {
        return p_high;
    }
    return p_value;
}

// How far the speed is between the two ends of the gauge, from 0 to 1.
// FUNCTION: KNIGHTRIDER 0x0042f260
float CUnkGauge::Unk0x0042f260() const
{
    switch (m_mode) {
    case 1:
    case 2:
    case 3: {
        float low = m_low;
        float value = (m_owner->m_body->m_speed * 3.6f - low) / (m_high - low);
        return Within(value, 0.0f, g_unk0x0060e420);
    }
    case 0:
    case 4:
        return 0.0f;
    }
    return 0.0f;
}

// As in race_chunk_construction.cpp, with only what is used here.
class CDaviRaceChunk {
public:
    int m_unk0x00;
    int m_index;       // 0x04
    float m_point[3];  // 0x08
};

struct CUnkFoundSpot {
    char m_unk0x00[0x08];
    int m_id; // 0x08
    char m_unk0x0c[0x24 - 0x0c];
    float m_point[3]; // 0x24
};

class CKittVehicle {
public:
    const float* Unk0x00430de0(const CDaviRaceChunk* p_chunk);
};

// The point of the closest spot that belongs to the chunk, or the chunk's own. It does not use its object, but 0x00430930
// calls it as a method. That it is a race chunk is STRONGLY SUPPORTED (see kitt_target_guiding.cpp).
// FUNCTION: KNIGHTRIDER 0x00430de0
const float* CKittVehicle::Unk0x00430de0(const CDaviRaceChunk* p_chunk)
{
    CUnkFoundSpot* spot = reinterpret_cast<CUnkFoundSpot*>(
        reinterpret_cast<const CUnkSpots*>(p_chunk)->Unk0x004ad2b0(p_chunk->m_point, -1));
    if (spot && spot->m_id == p_chunk->m_index) {
        return spot->m_point;
    }
    return p_chunk->m_point;
}

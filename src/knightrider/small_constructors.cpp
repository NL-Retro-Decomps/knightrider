// Small constructors and calculations. CDaviInputManager and CDaviInterpolatedFormula are the game's names (from its
// RTTI); the other names, the members and the functions are ours.

#include <float.h>

struct CUnkInputState {
    CUnkInputState();

    int m_devices[17]; // 0x04
    bool m_unk0x4c;    // 0x48
    int m_unk0x4c2;    // 0x4c
    int m_unk0x50;     // 0x50
};

class CDaviInputManager : public CUnkInputState {
public:
    CDaviInputManager();
    virtual ~CDaviInputManager();
};

inline CUnkInputState::CUnkInputState()
{
    m_devices[0] = 0;
    m_devices[1] = 0;
    m_devices[2] = 0;
    m_devices[3] = 0;
    m_devices[4] = 0;
    m_devices[5] = 0;
    m_devices[6] = 0;
    m_devices[7] = 0;
    m_devices[8] = 0;
    m_devices[9] = 0;
    m_devices[10] = 0;
    m_devices[11] = 0;
    m_devices[12] = 0;
    m_devices[13] = 0;
    m_devices[14] = 0;
    m_devices[15] = 0;
    m_devices[16] = 0;
    m_unk0x4c = false;
    m_unk0x4c2 = 0;
    m_unk0x50 = 0;
}

// VTABLE: KNIGHTRIDER 0x00613470
// class CDaviInputManager

// FUNCTION: KNIGHTRIDER 0x004c6a60
CDaviInputManager::CDaviInputManager()
{
}

struct CUnkRange {
    CUnkRange() : m_min(-FLT_MAX), m_max(FLT_MAX), m_count(1) {}

    float m_min;
    float m_max;
    int m_count;
};

class CDaviInterpolatedFormula {
public:
    CDaviInterpolatedFormula();
    virtual ~CDaviInterpolatedFormula();

    CUnkRange m_input;  // 0x04
    CUnkRange m_output; // 0x10
    bool m_unk0x1c;     // 0x1c
    int m_unk0x20;      // 0x20
    int m_unk0x24;      // 0x24
    int m_unk0x28;      // 0x28
    int m_unk0x2c;      // 0x2c
    float (*m_interpolate)(float); // 0x30
    bool m_unk0x34;     // 0x34
    bool m_unk0x38a[3];
    bool m_unk0x38; // 0x38
};

#pragma auto_inline(off)
// Stand-in: the function at 0x004df090.
// STUB: KNIGHTRIDER 0x004df090
float Unk0x004df090(float p_value)
{
    return p_value;
}
#pragma auto_inline(on)

// VTABLE: KNIGHTRIDER 0x00613b88
// class CDaviInterpolatedFormula

// FUNCTION: KNIGHTRIDER 0x004dedd0
CDaviInterpolatedFormula::CDaviInterpolatedFormula()
    : m_unk0x1c(false), m_unk0x20(0), m_unk0x24(0), m_unk0x28(0), m_unk0x2c(0), m_interpolate(Unk0x004df090),
      m_unk0x34(true), m_unk0x38(false)
{
}

struct CUnkShare {
    int m_unk0x00;
    int m_percent; // 0x04
};

class CUnkShares {
public:
    int Unk0x004d33b0(unsigned int p_mask);

    CUnkShare* m_items; // 0x00
    int m_count;        // 0x04
};

// FUNCTION: KNIGHTRIDER 0x004d33b0
int CUnkShares::Unk0x004d33b0(unsigned int p_mask)
{
    unsigned int bit = 1;
    int result = 100;
    for (int i = 0; i < m_count; bit <<= 1, i++) {
        if (p_mask & bit) {
            result = m_items[i].m_percent * result / 100;
        }
    }
    return result;
}

struct CUnkCourseData {
    char m_unk0x00[0x0c];
    int m_length; // 0x0c
};

struct CUnkCourseHolder {
    char m_unk0x00[0x14];
    CUnkCourseData* m_data; // 0x14
};

struct CUnkCourseOwner {
    char m_unk0x00[0x64];
    CUnkCourseHolder* m_holder; // 0x64
};

struct CUnkCourse {
    char m_unk0x00[0x0c];
    CUnkCourseOwner* m_owner; // 0x0c
};

class CUnkCourseUser {
public:
    int Unk0x00422e30(int p_a, int p_b, CUnkCourse* p_course);
};

// The shortest way from p_b to p_a around a course.
// FUNCTION: KNIGHTRIDER 0x00422e30
int CUnkCourseUser::Unk0x00422e30(int p_a, int p_b, CUnkCourse* p_course)
{
    int length = p_course->m_owner->m_holder->m_data->m_length;
    if (length <= 0) {
        return 0;
    }
    int half = length / 2;
    int delta = p_a - p_b;
    if (delta < -half) {
        return delta + length;
    }
    if (delta > half) {
        delta -= length;
    }
    return delta;
}

struct CUnkVector4 {
    float m_x;
    float m_y;
    float m_z;
    float m_w;
};

struct CUnkPoint {
    void Set(float p_x, float p_y, float p_z)
    {
        m_x = p_x;
        m_y = p_y;
        m_z = p_z;
    }

    float m_x;
    float m_y;
    float m_z;
    float m_w;
};

struct CUnkBody {
    char m_unk0x00[0x90];
    CUnkPoint m_speed; // 0x90
    CUnkPoint m_spin;  // 0xa0
};

class CUnkPair {
public:
    void Unk0x00450cf0();

    char m_unk0x00[0xec];
    CUnkBody* m_first;  // 0xec
    CUnkBody* m_second; // 0xf0
};

// FUNCTION: KNIGHTRIDER 0x00450cf0
void CUnkPair::Unk0x00450cf0()
{
    m_first->m_speed.Set(0, 0, 0);
    m_first->m_spin.Set(0, 0, 0);
    m_second->m_speed.Set(0, 0, 0);
    m_second->m_spin.Set(0, 0, 0);
}

// GLOBAL: KNIGHTRIDER 0x0065ce00
CUnkVector4 g_unk0x0065ce00;

struct CUnkState {
    CUnkState() : m_value(g_unk0x0065ce00), m_unk0x10(false), m_unk0x11(true), m_unk0x14(1.0f) {}

    CUnkVector4 m_value; // 0x00
    bool m_unk0x10;      // 0x10
    bool m_unk0x11;      // 0x11
    float m_unk0x14;     // 0x14
};

// The same as CUnkState's, out of line in another file of the original.
struct CUnkStateCopy {
    CUnkStateCopy();

    CUnkVector4 m_value; // 0x00
    bool m_unk0x10;      // 0x10
    bool m_unk0x11;      // 0x11
    float m_unk0x14;     // 0x14
};

// FUNCTION: KNIGHTRIDER 0x004abe90
CUnkStateCopy::CUnkStateCopy() : m_value(g_unk0x0065ce00), m_unk0x10(false), m_unk0x11(true), m_unk0x14(1.0f)
{
}

class CUnkStateHolder {
public:
    CUnkStateHolder();

    int m_unk0x00;
    CUnkState m_state; // 0x04
    int m_unk0x1c;     // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x004acae0
CUnkStateHolder::CUnkStateHolder() : m_unk0x00(0), m_unk0x1c(0)
{
}

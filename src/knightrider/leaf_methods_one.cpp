// Small methods that call nothing by name. The class names, member names and method names are ours unless a
// comment says otherwise.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CUnk0x005161a0 {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08(const float* p_point);

    void Unk0x005161a0(const float* p_point);

    void SetPosition(float p_x, float p_y)
    {
        m_x = p_x;
        m_y = p_y;
    }

    char m_unk0x04[0x20];
    float m_x; // 0x24
    float m_y; // 0x28
};

// FUNCTION: KNIGHTRIDER 0x005161a0
void CUnk0x005161a0::Unk0x005161a0(const float* p_point)
{
    SetPosition(p_point[0], p_point[1]);
    Unk0x08(p_point);
}

// Switched on and off, telling a derived class only when it changes.
class CUnkSwitch {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10(int p_unk);
    virtual void Unk0x14(int p_unk);

    void Unk0x005192f0(int p_unk);
    void Unk0x00519310(int p_unk);

    int m_unk0x04;
    bool m_on; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x005192f0
void CUnkSwitch::Unk0x005192f0(int p_unk)
{
    if (m_on) {
        m_on = false;
        Unk0x10(p_unk);
    }
}

// FUNCTION: KNIGHTRIDER 0x00519310
void CUnkSwitch::Unk0x00519310(int p_unk)
{
    if (!m_on) {
        m_on = true;
        Unk0x14(p_unk);
    }
}

// CSteeringStrategy and CVehicleController are the game's names (from its RTTI); the layout is ours.
// VTABLE: KNIGHTRIDER 0x00615008
class CSteeringStrategy {
public:
    CSteeringStrategy(const DaviString& p_name);
    virtual ~CSteeringStrategy();

    int m_unk0x04;
    const DaviString* m_name; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x0050a030
CSteeringStrategy::CSteeringStrategy(const DaviString& p_name) : m_unk0x04(0), m_name(&p_name)
{
}

// VTABLE: KNIGHTRIDER 0x006150cc
class CVehicleController {
public:
    CVehicleController(const DaviString& p_name);
    virtual ~CVehicleController();

    int m_unk0x04;
    const DaviString* m_name; // 0x08
    int m_unk0x0c;
};

// FUNCTION: KNIGHTRIDER 0x0050b7d0
CVehicleController::CVehicleController(const DaviString& p_name) : m_unk0x04(0), m_name(&p_name), m_unk0x0c(0)
{
}

struct CUnkReset {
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
    virtual void Unk0x60(int p_first, int p_second);
};

class CUnk0x004eaa50 {
public:
    void Unk0x004eaa50();

    char m_unk0x00[0x98];
    CUnkReset* m_part; // 0x98
    char m_unk0x9c[0x100 - 0x9c];
    int m_unk0x100;
};

// FUNCTION: KNIGHTRIDER 0x004eaa50
void CUnk0x004eaa50::Unk0x004eaa50()
{
    m_unk0x100 = 0;
    m_part->Unk0x60(0, 1);
}

// Two words returned together; only the first is used.
struct CUnkTwoWords {
    void* m_first;
    void* m_second;
};

class CUnk0x00519280 {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual CUnkTwoWords Unk0x08(int p_unk);

    void* Unk0x00519280(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x00519280
void* CUnk0x00519280::Unk0x00519280(int p_unk)
{
    return Unk0x08(p_unk).m_first;
}

class CUnk0x0053e5d0 {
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
    virtual void Unk0x8c();
    virtual void Unk0x90();
    virtual void Unk0x94();
    virtual void Unk0x98();
    virtual void Unk0x9c();
    virtual void Unk0xa0();
    virtual void Unk0xa4();
    virtual void Unk0xa8();
    virtual void Unk0xac();
    virtual void Unk0xb0();
    virtual void Unk0xb4();
    virtual void Unk0xb8();
    virtual void Unk0xbc();
    virtual void Unk0xc0();
    virtual void Unk0xc4();
    virtual void Unk0xc8();
    virtual void Unk0xcc();
    virtual void Unk0xd0(int p_unk);

    void Unk0x0053e5d0(int p_unk);

    char m_unk0x04[0x290 - 4];
    bool m_on; // 0x290
};

// FUNCTION: KNIGHTRIDER 0x0053e5d0
void CUnk0x0053e5d0::Unk0x0053e5d0(int p_unk)
{
    if (m_on) {
        Unk0xd0(p_unk);
    }
}

// Both matched in other files.
bool Unk0x00432d60();
bool Unk0x00432cb0();

// FUNCTION: KNIGHTRIDER 0x00432d40
int Unk0x00432d40()
{
    return Unk0x00432d60() || Unk0x00432cb0();
}

struct CUnkObject0x0048d0b0 {
    CUnkObject0x0048d0b0();

    int m_unk0x00;
    bool m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
};

// FUNCTION: KNIGHTRIDER 0x0048d0b0
CUnkObject0x0048d0b0::CUnkObject0x0048d0b0()
    : m_unk0x00(0), m_unk0x04(true), m_unk0x08(0), m_unk0x0c(0), m_unk0x10(0), m_unk0x14(2)
{
}

// What the animation references tell when their value has changed.
class CUnkAnimationTarget {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual bool Unk0x14(bool p_value);

    void Change(bool p_value)
    {
        if (p_value != m_value) {
            Unk0x10();
            if (Unk0x14(p_value)) {
                m_previous = m_value;
                m_value = p_value;
            }
            m_done = true;
        }
    }

    char m_unk0x04[0x0d];
    bool m_done; // 0x11
    char m_unk0x12[0x1a];
    bool m_previous; // 0x2c
    bool m_value;    // 0x2d
};

// CDaviMenuAnimationCarouselRef and CDaviMenuAnimationEditRef are the game's names (from its RTTI).
class CDaviMenuAnimationCarouselRef {
public:
    void Unk0x00493c70();

    char m_unk0x00[0x10];
    CUnkAnimationTarget* m_target; // 0x10
    int m_unk0x14;
    int m_from; // 0x18
    int m_to;   // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x00493c70
void CDaviMenuAnimationCarouselRef::Unk0x00493c70()
{
    if (m_from != m_to) {
        CUnkAnimationTarget* target = m_target;
        if (target) {
            target->m_done = false;
            target->Unk0x0c();
        }
    }
}

class CDaviMenuAnimationEditRef {
public:
    void Unk0x00496680();
    void Unk0x004966d0();

    char m_unk0x00[0x10];
    CUnkAnimationTarget* m_target; // 0x10
    bool m_value; // 0x14
    char m_unk0x15[0x03];
    bool m_from;  // 0x18
    bool m_to;    // 0x19
};

// name guessed
// FUNCTION: KNIGHTRIDER 0x00496680
void CDaviMenuAnimationEditRef::Unk0x00496680()
{
    if (m_from != m_to && m_target) {
        m_target->Change(m_value);
    }
}

// FUNCTION: KNIGHTRIDER 0x004966d0
void CDaviMenuAnimationEditRef::Unk0x004966d0()
{
    if (m_from != m_to) {
        CUnkAnimationTarget* target = m_target;
        if (target) {
            target->m_done = false;
            target->Unk0x0c();
        }
    }
}

struct CUnkScreenPart {
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual int Unk0x14();
};

struct CUnkScreen {
    char m_unk0x00[0xd8];
    CUnkScreenPart* m_parts[1]; // 0xd8
};

struct CUnkScreenHolder {
    char m_unk0x00[0x14];
    CUnkScreen* m_screen; // 0x14
};

struct CUnkScreenUser {
    char m_unk0x00[0xc4];
    CUnkScreenHolder* m_holder; // 0xc4
};

// FUNCTION: KNIGHTRIDER 0x00513cb0
int Unk0x00513cb0(CUnkScreenUser* p_user, int p_part)
{
    return p_user->m_holder->m_screen->m_parts[p_part]->Unk0x14();
}

// FUNCTION: KNIGHTRIDER 0x00601510
float Unk0x00601510(const float* p_first, const float* p_second)
{
    return p_first[0] * p_second[0] + p_first[1] * p_second[1] + p_first[2] * p_second[2];
}

// Two pools that hand out runs of entries; the counts are matched in leaf_getters_50.cpp.
extern int g_unk0x00675744;
extern int g_unk0x00675764;

struct CUnkPoolEntry12 {
    int m_unk0x00[3];
};

struct CUnkPoolEntry16 {
    CUnkPoolEntry16(); // in small_vectors.cpp

    int m_unk0x00[4];
};

// How many entries each pool holds is not known.
// GLOBAL: KNIGHTRIDER 0x00668b30
CUnkPoolEntry12 g_unk0x00668b30[1];
extern CUnkPoolEntry16 g_unk0x00660b20[2048];

// FUNCTION: KNIGHTRIDER 0x00602d50
CUnkPoolEntry12* Unk0x00602d50(int p_count)
{
    CUnkPoolEntry12* first = &g_unk0x00668b30[g_unk0x00675744];
    g_unk0x00675744 += p_count;
    return first;
}

// FUNCTION: KNIGHTRIDER 0x006079a0
CUnkPoolEntry16* Unk0x006079a0(int p_count)
{
    CUnkPoolEntry16* first = &g_unk0x00660b20[g_unk0x00675764];
    g_unk0x00675764 += p_count;
    return first;
}

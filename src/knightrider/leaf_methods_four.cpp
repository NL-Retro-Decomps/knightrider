// Small functions that had no stub yet: list searches, comparisons and constructors with strings. The class
// names, member names and method names are ours unless a comment says otherwise.

#include "davi_memory.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "zeroed.h"
#include "read_value.h"

struct CUnkSideStep {
    CUnkSideStep(float p_x, float p_z) : x(p_x), z(p_z) {}

    float x;
    float z;
};

class CUnkSide {
public:
    int Unk0x004ad610(const float* p_point) const;

    char m_unk0x00[0x08];
    float m_x; // 0x08
    char m_unk0x0c[0x04];
    float m_z; // 0x10
    char m_unk0x14[0x50 - 0x14];
    float m_alongX; // 0x50
    float m_alongZ; // 0x54
};

// Which side of a line in the ground plane the point is on.
// FUNCTION: KNIGHTRIDER 0x004ad610
int CUnkSide::Unk0x004ad610(const float* p_point) const
{
    CUnkSideStep step(p_point[0] - m_x, p_point[2] - m_z);
    if (step.x * m_alongZ - step.z * m_alongX > 0.0f) {
        return 1;
    }
    return 0;
}

struct CUnkSaved {
    virtual ~CUnkSaved();

    int m_first;  // 0x04
    int m_second; // 0x08
    int m_unk0x0c;
    CUnkSaved* m_next; // 0x10
};

class CUnkSavedStack {
public:
    void Unk0x004ad740();

    int m_unk0x00;
    int m_first;  // 0x04
    int m_second; // 0x08
    int m_unk0x0c;
    CUnkSaved* m_next; // 0x10
};

// Takes the newest saved pair back.
// FUNCTION: KNIGHTRIDER 0x004ad740
void CUnkSavedStack::Unk0x004ad740()
{
    CUnkSaved* saved = m_next;
    if (saved) {
        m_next = saved->m_next;
        m_second = saved->m_second;
        m_first = saved->m_first;
        delete saved;
    }
    else {
        m_next = 0;
        m_first = -2;
        m_second = -2;
    }
}

struct CUnkCurveKey {
    short m_index; // 0x00
    short m_next;  // 0x02
    float m_weight;
};

class CUnkCurve {
public:
    float Unk0x004fae90(const CUnkCurveKey* p_key) const;

    char m_unk0x00[0x20];
    float* m_values; // 0x20
};

// The value at a key, between two entries of the table when the key names a second one.
// FUNCTION: KNIGHTRIDER 0x004fae90
float CUnkCurve::Unk0x004fae90(const CUnkCurveKey* p_key) const
{
    short next = p_key->m_next;
    if (next < 0) {
        return m_values[p_key->m_index];
    }
    return (m_values[next] - m_values[p_key->m_index]) * p_key->m_weight + m_values[p_key->m_index];
}

struct CUnkTagged {
    char m_unk0x00[0x48];
    int m_tag; // 0x48
};

class CUnkTaggedList {
public:
    CUnkTagged* Unk0x0051c6c0(int p_tag);

    char m_unk0x00[0x18];
    CUnkTagged** m_items; // 0x18
    int m_count;          // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x0051c6c0
CUnkTagged* CUnkTaggedList::Unk0x0051c6c0(int p_tag)
{
    for (int i = 0; i < m_count; i++) {
        if (m_items[i]->m_tag == p_tag) {
            return m_items[i];
        }
    }
    return 0;
}

struct CUnkPoint {
    bool Unk0x00521b10(const CUnkPoint& p_other) const;

    float m_x;
    float m_y;
    float m_z;
};

// FUNCTION: KNIGHTRIDER 0x00521b10
bool CUnkPoint::Unk0x00521b10(const CUnkPoint& p_other) const
{
    return m_x == p_other.m_x && m_y == p_other.m_y && m_z == p_other.m_z;
}

struct CUnkStep {
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual bool Unk0x10();
};

class CUnkSteps {
public:
    bool Unk0x004f6c60();

    char m_unk0x00[0xa4];
    CUnkStep** m_items; // 0xa4
    int m_count;        // 0xa8
};

// Whether every step is done.
// FUNCTION: KNIGHTRIDER 0x004f6c60
bool CUnkSteps::Unk0x004f6c60()
{
    for (int i = 0; i < m_count; i++) {
        if (!m_items[i]->Unk0x10()) {
            return false;
        }
    }
    return true;
}

struct CUnkWheel {
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual float Unk0x10();
};

struct CUnkWheelSet {
    char m_unk0x00[0xd8];
    CUnkWheel* m_wheels[1]; // 0xd8
};

class CUnkWheelSpeeds {
public:
    void Unk0x004ca080();

    int m_count; // 0x00
    char m_unk0x04[0x18];
    CUnkWheelSet* m_set; // 0x1c
    char m_unk0x20[0x0c];
    float* m_speeds; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x004ca080
void CUnkWheelSpeeds::Unk0x004ca080()
{
    for (int i = 0; i < m_count; i++) {
        float speed = m_set->m_wheels[i]->Unk0x10();
        // Radians per second to turns per minute.
        m_speeds[i] = -speed * 0.15915494f * 60.0f;
    }
}

struct CUnkScale {
    float m_x;
    float m_y;
    float m_z;
};

class CUnkScales {
public:
    void Unk0x00512b20(float* p_vector, int p_index) const;

    char m_unk0x00[0x2c];
    CUnkScale* m_scales; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x00512b20
void CUnkScales::Unk0x00512b20(float* p_vector, int p_index) const
{
    p_vector[0] = m_scales[p_index].m_x * p_vector[0];
    p_vector[1] = m_scales[p_index].m_y * p_vector[1];
    p_vector[2] = m_scales[p_index].m_z * p_vector[2];
}

struct CUnkTyre {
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
    virtual void Unk0x34(int p_unk);
};

struct CUnkTyreSet {
    char m_unk0x00[0xd8];
    CUnkTyre* m_tyres[4]; // 0xd8
};

struct CUnkTyreBody {
    char m_unk0x00[0x14];
    CUnkTyreSet* m_set; // 0x14
};

class CUnkTyreValues {
public:
    void Unk0x0050fee0();

    char m_unk0x00[0xc4];
    CUnkTyreBody* m_body; // 0xc4
    char m_unk0xc8[0x2e8 - 0xc8];
    int m_values[4]; // 0x2e8
};

// FUNCTION: KNIGHTRIDER 0x0050fee0
void CUnkTyreValues::Unk0x0050fee0()
{
    for (int i = 0; i < 4; i++) {
        m_body->m_set->m_tyres[i]->Unk0x34(m_values[i]);
    }
}

struct CUnkTwoNames {
    CUnkTwoNames(const DaviString& p_first, int p_second, int p_third, int p_fourth, const DaviString& p_fifth);

    DaviString m_unk0x00;
    DaviString m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
};

// FUNCTION: KNIGHTRIDER 0x00526650
CUnkTwoNames::CUnkTwoNames(const DaviString& p_first, int p_second, int p_third, int p_fourth,
                           const DaviString& p_fifth)
    : m_unk0x00(p_first), m_unk0x04(p_fifth)
{
    m_unk0x08 = p_second;
    m_unk0x0c = p_third;
    m_unk0x10 = p_fourth;
}

// VTABLE: KNIGHTRIDER 0x006166a0
class CUnkNamed0x00530880 : public CDaviRC {
public:
    CUnkNamed0x00530880();

    DaviString m_name; // 0x08
    int m_unk0x0c;
    int m_unk0x10;
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x00530880
CUnkNamed0x00530880::CUnkNamed0x00530880() : m_name(""), m_unk0x0c(2), m_unk0x10(0)
{
}
#pragma auto_inline(on)

// VTABLE: KNIGHTRIDER 0x00614494
class CUnkNamed0x004efae0 : public CDaviRC {
public:
    CUnkNamed0x004efae0(const DaviString& p_first, const DaviString& p_second);

    DaviString m_first;  // 0x08
    DaviString m_second; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x004efae0
CUnkNamed0x004efae0::CUnkNamed0x004efae0(const DaviString& p_first, const DaviString& p_second)
    : m_first(p_first), m_second(p_second)
{
}

// VTABLE: KNIGHTRIDER 0x0061535c
class CUnkNamed0x00515370 : public CDaviRC {
public:
    CUnkNamed0x00515370(int p_value, const DaviString& p_name);

    CUnkZeroed<int> m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    DaviString m_name; // 0x18
};

// FUNCTION: KNIGHTRIDER 0x00515370
CUnkNamed0x00515370::CUnkNamed0x00515370(int p_value, const DaviString& p_name)
    : m_unk0x0c(0), m_unk0x10(0), m_unk0x14(p_value), m_name(p_name)
{
}

struct CUnkNumberedEntry {
    char m_unk0x00[0x08];
    int m_number; // 0x08
};

class CUnkNumberedEntries {
public:
    CUnkNumberedEntry* Unk0x0051c740(int p_number);

    char m_unk0x00[0x30];
    CUnkNumberedEntry** m_items; // 0x30
    int m_count;                 // 0x34
};

// FUNCTION: KNIGHTRIDER 0x0051c740
CUnkNumberedEntry* CUnkNumberedEntries::Unk0x0051c740(int p_number)
{
    for (int i = 0; i < m_count; i++) {
        if (m_items[i]->m_number == p_number) {
            return m_items[i];
        }
    }
    return 0;
}

// Between the named object and the saved game there is a class that only keeps these three.
class CUnkSaveBase : public CUnkNamed0x00530880 {
public:
    CUnkSaveBase(int p_owner) : m_unk0x14(false), m_unk0x18(0x2e), m_owner(p_owner) {}

    bool m_unk0x14;
    int m_unk0x18;
    int m_owner; // 0x1c
};

int Unk0x00484500();

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // car_settings.cpp
};

// VTABLE: KNIGHTRIDER 0x0061662c
class CAppSaveGame : public CUnkSaveBase {
public:
    CAppSaveGame(int p_owner);
    virtual ~CAppSaveGame();
};

// The file is savegame.usr in the common folder. Does not match yet: the strings get other places on the stack.
// FUNCTION: KNIGHTRIDER 0x0052f1a0
CAppSaveGame::CAppSaveGame(int p_owner) : CUnkSaveBase(p_owner)
{
    m_name = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())
                 ->Unk0x004844c0(DaviString("savegame.usr"), DaviString("Common"));
}

class CUnkZeroed0x005118f0 {
public:
    CUnkZeroed0x005118f0();

    int m_unk0x00[0xf];
};

// VTABLE: KNIGHTRIDER 0x00614d98
class CDaviVehicleLODInfo : public CDaviRC {
public:
    CDaviVehicleLODInfo();
    virtual ~CDaviVehicleLODInfo();

    CUnkZeroed<int> m_unk0x08;
    CUnkZeroed<int> m_unk0x0c;
    CUnkZeroed<int> m_unk0x10;
    CUnkZeroed<int> m_unk0x14;
    bool m_unk0x18;
    CUnkZeroed<int> m_unk0x1c;
    bool m_unk0x20;
    CUnkZeroed0x005118f0 m_unk0x24; // 0x24
    int m_unk0x60;
    DaviString m_unk0x64;
    DaviString m_unk0x68;
    DaviString m_unk0x6c;
    DaviString m_unk0x70;
    int m_unk0x74;
    int m_unk0x78;
    int m_unk0x7c;
};

// FUNCTION: KNIGHTRIDER 0x005026e0
CDaviVehicleLODInfo::CDaviVehicleLODInfo()
    : m_unk0x18(false), m_unk0x20(false),
      m_unk0x60(0), m_unk0x64(""), m_unk0x68(""), m_unk0x6c(""), m_unk0x70(""), m_unk0x74(0), m_unk0x78(0),
      m_unk0x7c(0)
{
}

class CUnkStartable;

class CUnkCloner {
public:
    CUnkStartable* Unk0x004b84d0(); // tiny_calls2.cpp
};

// Holds a counted copy of what it is given.
class CUnkCopyHolder {
public:
    void Unk0x004f1420(CUnkCloner* p_source, int p_unk);

    char m_unk0x00[0x74];
    int m_unk0x74; // 0x74
    int m_unk0x78;
    CDaviRCPtr<CDaviRC> m_copy; // 0x7c
};

// FUNCTION: KNIGHTRIDER 0x004f1420
void CUnkCopyHolder::Unk0x004f1420(CUnkCloner* p_source, int p_unk)
{
    if (p_source) {
        m_copy = reinterpret_cast<CDaviRC*>(p_source->Unk0x004b84d0());
    }
    else {
        m_copy = 0;
    }
    m_unk0x74 = p_unk;
}

struct CUnkContactSide {
    char m_unk0x00[0xa4];
    struct CUnkContactUser* m_user; // 0xa4
};

struct CUnkContactUser {
    char m_unk0x00[0x24];
    void (*m_callback)(const void* p_contact, CUnkContactUser* p_user); // 0x24
};

struct CUnkContactPair {
    char m_unk0x00[0x30];
    CUnkContactSide* m_first;  // 0x30
    CUnkContactSide* m_second; // 0x34
};

struct CUnkContactEvent {
    char m_unk0x00[8];
    CUnkContactPair* m_pair; // 0x08
};

class CUnk0x004cbf90 {
public:
    CUnk0x004cbf90(void* p_value);

    void* m_unk0x00;
};

class CUnkContactSender {
public:
    void Unk0x004cd410(CUnkContactEvent* p_event);

    char m_unk0x00[8];
    CUnkContactSide* m_side; // 0x08
};

// Tells both sides of a contact about it, this object's own side first.
// FUNCTION: KNIGHTRIDER 0x004cd410
void CUnkContactSender::Unk0x004cd410(CUnkContactEvent* p_event)
{
    CUnk0x004cbf90 contact(p_event);
    CUnkContactUser* own;
    CUnkContactUser* other;
    CUnkContactPair* pair = p_event->m_pair;
    if (m_side == pair->m_first) {
        own = pair->m_first->m_user;
        other = pair->m_second->m_user;
    }
    else {
        own = pair->m_second->m_user;
        other = pair->m_first->m_user;
    }
    if (own && own->m_callback) {
        own->m_callback(&contact, own);
    }
    if (other && other->m_callback) {
        other->m_callback(&contact, other);
    }
}

struct CUnkGlyph {
    CUnkGlyph() : m_left(0), m_top(0), m_right(0), m_bottom(0), m_letter(0), m_known(false) {}

    float m_left;
    float m_top;
    float m_right;
    float m_bottom;
    unsigned char m_letter; // 0x10: the code of the character (0x004868b0)
    bool m_known;           // 0x11: whether the font has it (set by 0x004868b0, tested by 0x00486d80)
};

extern float g_unk0x00610d7c;

// What the font holds on to counts its references itself; its release does not mark the count.
class CUnkFontPart {
public:
    virtual ~CUnkFontPart();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// VTABLE: KNIGHTRIDER 0x00610ed0
class CDaviNiFont : public CDaviRC {
public:
    CDaviNiFont();
    virtual ~CDaviNiFont() {}

    DaviString m_unk0x08;
    CUnkGlyph m_glyphs[0x100]; // 0x0c
    DaviString m_unk0x140c;
    DaviString m_unk0x1410;
    int m_unk0x1414;
    int m_unk0x1418;
    CDaviRCPtr<CUnkFontPart> m_unk0x141c;
    CDaviRCPtr<CUnkFontPart> m_unk0x1420;
    CDaviRCPtr<CUnkFontPart> m_unk0x1424;
    CDaviRCPtr<CUnkFontPart> m_unk0x1428;
    float m_unk0x142c;
    float m_unk0x1430;
};

// FUNCTION: KNIGHTRIDER 0x00486310
CDaviNiFont::CDaviNiFont()
    : m_unk0x1414(0), m_unk0x1418(0), m_unk0x142c(g_unk0x00610d7c), m_unk0x1430(0.75f)
{
}

// SYNTHETIC: KNIGHTRIDER 0x004863a0
// CDaviNiFont::`scalar deleting destructor'

// The name of a language by its number.
class CUnkLanguages {
public:
    DaviString Unk0x0041a890(int p_language) const;
};

// FUNCTION: KNIGHTRIDER 0x0041a890
DaviString CUnkLanguages::Unk0x0041a890(int p_language) const
{
    switch (p_language) {
    case 0:
        return "dutch";
    case 1:
        return "english";
    case 2:
        return "french";
    case 3:
        return "german";
    }
    return "";
}

// The menu manager puts the menu folder in front of a file name. Does not match yet.
class CUnkMenuFiles {
public:
    void Unk0x0053b530(DaviString& p_file);
};

// FUNCTION: KNIGHTRIDER 0x0053b530
void CUnkMenuFiles::Unk0x0053b530(DaviString& p_file)
{
    p_file = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(p_file, "menu");
}

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

struct CUnkVector3 {
    CUnkVector3() {}
    CUnkVector3(float p_x, float p_y, float p_z) : x(p_x), y(p_y), z(p_z) {}

    float x;
    float y;
    float z;
};

// Points down by as much as keeps the length at one. Does not match yet.
class CUnkAim {
public:
    CUnkVector3 Unk0x00429050(float p_x);

    char m_unk0x00[0x164];
    CUnkVector3 m_direction; // 0x164
};

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

// FUNCTION: KNIGHTRIDER 0x00429050
CUnkVector3 CUnkAim::Unk0x00429050(float p_x)
{
    m_direction = CUnkVector3(ReadValue(p_x), 0.0f, -(float)sqrt(g_unk0x0060e420 - p_x * p_x));
    return m_direction;
}

class CLeaf0x004cd350 {
public:
    void Unk0x004cd350(unsigned char p_unk); // leaf_getters_100c.cpp
};

class CLeaf0x004cd340 {
public:
    int Unk0x004cd340(); // leaf_getters_50d.cpp
};

class RealWheel {
public:
    bool Unk0x004cd380(); // real_wheel.cpp
};

struct CUnkWheelUser {
    char m_unk0x00[0xa8];
    void (*m_begin)(const void* p_contact, CUnkWheelUser* p_user); // 0xa8
    void (*m_end)(const void* p_contact, CUnkWheelUser* p_user);   // 0xac
    int m_other;                                                   // 0xb0
};

struct CUnkWheelSide {
    char m_unk0x00[0xa4];
    CUnkWheelUser* m_user; // 0xa4
};

struct CUnkWheelPair {
    char m_unk0x00[0x30];
    CUnkWheelSide* m_first;  // 0x30
    CUnkWheelSide* m_second; // 0x34
};

struct CUnkWheelEvent {
    char m_unk0x00[4];
    CUnkWheelPair* m_pair; // 0x04
};

#define SWITCHED(user) reinterpret_cast<CLeaf0x004cd350*>(user)
#define VALUE(user) reinterpret_cast<CLeaf0x004cd340*>(user)->Unk0x004cd340()

// What happens when two things that both belong to someone start and stop touching.
class CUnkTouchListener {
public:
    void Unk0x004cd480(CUnkWheelEvent* p_event);
    void Unk0x004cd510(CUnkWheelEvent* p_event);
};

// FUNCTION: KNIGHTRIDER 0x004cd480
void CUnkTouchListener::Unk0x004cd480(CUnkWheelEvent* p_event)
{
    CUnkWheelUser* first = p_event->m_pair->m_first->m_user;
    if (first) {
        SWITCHED(first)->Unk0x004cd350(1);
        CUnkWheelUser* second = p_event->m_pair->m_second->m_user;
        if (second) {
            SWITCHED(second)->Unk0x004cd350(1);
            first->m_other = VALUE(second);
            second->m_other = VALUE(first);
            CUnk0x004cbf90 contact(p_event);
            if (first->m_begin) {
                first->m_begin(&contact, first);
            }
            if (second->m_begin) {
                second->m_begin(&contact, second);
            }
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x004cd510
void CUnkTouchListener::Unk0x004cd510(CUnkWheelEvent* p_event)
{
    CUnkWheelUser* first = p_event->m_pair->m_first->m_user;
    if (first) {
        SWITCHED(first)->Unk0x004cd350(0);
        CUnkWheelUser* second = p_event->m_pair->m_second->m_user;
        if (second) {
            SWITCHED(second)->Unk0x004cd350(0);
            if (!reinterpret_cast<RealWheel*>(first)->Unk0x004cd380()) {
                first->m_other = 0;
            }
            if (!reinterpret_cast<RealWheel*>(second)->Unk0x004cd380()) {
                second->m_other = 0;
            }
            CUnk0x004cbf90 contact(p_event);
            if (first->m_end) {
                first->m_end(&contact, first);
            }
            if (second->m_end) {
                second->m_end(&contact, second);
            }
        }
    }
}

struct CUnkPointerRow {
    void Clear()
    {
        void** items = m_items;
        int capacity = m_capacity;
        DaviMemory::Get()->Free(items, capacity * sizeof(void*));
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    void** m_items;
    int m_count;
    int m_capacity;
};

class CUnkThreeRows {
public:
    bool Unk0x004d7580();

    int m_unk0x00;
    CUnkPointerRow m_first;  // 0x04
    CUnkPointerRow m_second; // 0x10
    CUnkPointerRow m_third;  // 0x1c
};

// Does not match yet.
// FUNCTION: KNIGHTRIDER 0x004d7580
bool CUnkThreeRows::Unk0x004d7580()
{
    m_first.Clear();
    m_second.Clear();
    m_third.Clear();
    return true;
}

// Lists the messages it was given, one to a line. Does not match yet.
class CUnkErrorList {
public:
    DaviString Unk0x004bea60() const;

    char m_unk0x00[0x18];
    DaviString* m_messages; // 0x18
    int m_count;            // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x004bea60
DaviString CUnkErrorList::Unk0x004bea60() const
{
    DaviString text;
    if (m_count == 1) {
        text = *m_messages;
    }
    else {
        for (int i = 0; i < m_count; i++) {
            if (i > 0) {
                text += ",\n";
            }
            int count = m_count;
            text += DaviString::Format("Error[ %d/%d ]='%s'", i, count, m_messages[i].Text());
        }
    }
    return text;
}

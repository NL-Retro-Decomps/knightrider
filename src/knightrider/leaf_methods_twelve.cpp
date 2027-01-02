// Functions that had no stub yet: menu properties that hold a number or a pair of numbers, their setters, a
// search for the closest spot and ranges of counted pointers. CDaviMenuProperty is the game's name (from its
// RTTI); the other names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "menu_control_field.h"

class CUnkPropertyEvents {
public:
    CUnkPropertyEvents() : m_unk0x00(0), m_unk0x04(0), m_unk0x08(0) {}

    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
};

class CUnkPropertyBase : public CDaviMenuObject {
public:
    CUnkPropertyBase(const DaviString& p_name) : m_unk0x08(0), m_name(p_name) {}

    int m_unk0x08;     // 0x08
    DaviString m_name; // 0x0c
};

struct CUnkPoint2 {
    float x;
    float y;
};

template <class T>
class CUnkMenuProperty : public CUnkPropertyBase {
public:
    CUnkMenuProperty(const DaviString& p_name, T p_value, bool p_flag);

    bool m_flag;       // 0x10
    bool m_unk0x11;    // 0x11
    CUnkPropertyEvents m_unk0x14;
    CUnkPropertyEvents m_unk0x20;
    T m_value;    // 0x2c
    T m_initial;
    T m_previous;
};

// VTABLE: KNIGHTRIDER 0x006126b0
// class CUnkMenuProperty<float>

// VTABLE: KNIGHTRIDER 0x006126ec
// class CUnkMenuProperty<CUnkPoint2>

// TEMPLATE: KNIGHTRIDER 0x004a7310
// CUnkMenuProperty<float>::CUnkMenuProperty<float>

// TEMPLATE: KNIGHTRIDER 0x004a75e0
// CUnkMenuProperty<CUnkPoint2>::CUnkMenuProperty<CUnkPoint2>

template <class T>
CUnkMenuProperty<T>::CUnkMenuProperty(const DaviString& p_name, T p_value, bool p_flag)
    : CUnkPropertyBase(p_name), m_flag(p_flag), m_unk0x11(false)
{
    m_value = p_value;
    m_initial = p_value;
    m_previous = p_value;
}

template class CUnkMenuProperty<float>;
template class CUnkMenuProperty<CUnkPoint2>;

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

struct CUnkColour {
    float r;
    float g;
    float b;
    float a;
};

class CUnkColourProperty : public CDaviRC {
public:
    void Unk0x004a7650();

    CUnkOwner* m_owner; // 0x08
    char m_unk0x0c[0x14 - 0x0c];
    CDaviRCPtr<CUnkDelegate>* m_delegates; // 0x14
    int m_count;                           // 0x18
    char m_unk0x1c[0x2c - 0x1c];
    CUnkColour m_value;   // 0x2c
    CUnkColour m_initial; // 0x3c
};

// FUNCTION: KNIGHTRIDER 0x004a7650
void CUnkColourProperty::Unk0x004a7650()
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

class CUnkFloatSetting {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14(float p_value);

    void Unk0x004a1b80(CDaviSettingInfo* p_setting);

    char m_unk0x04[0x28];
    float m_value;    // 0x2c
    float m_initial;  // 0x30
    float m_previous; // 0x34
};

// A setting of a percentage.
// FUNCTION: KNIGHTRIDER 0x004a1b80
void CUnkFloatSetting::Unk0x004a1b80(CDaviSettingInfo* p_setting)
{
    float value = p_setting->Unk0x004dd850().ToInt() * 0.01f;
    Unk0x14(value);
    m_value = value;
    m_initial = value;
    m_previous = value;
}

class CUnkTextSetting {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14(DaviString p_value);

    void Unk0x004a1d80(CDaviSettingInfo* p_setting);

    char m_unk0x04[0x28];
    DaviString m_value;    // 0x2c
    DaviString m_initial;  // 0x30
    DaviString m_previous; // 0x34
};

// FUNCTION: KNIGHTRIDER 0x004a1d80
void CUnkTextSetting::Unk0x004a1d80(CDaviSettingInfo* p_setting)
{
    DaviString value = p_setting->Unk0x004dd850();
    Unk0x14(value);
    m_value = value;
    m_initial = value;
    m_previous = value;
}

struct CUnkPlace {
    int m_unk0x00;
    int m_index; // 0x04
    char m_unk0x08[0x18];
    int m_kind; // 0x20
    float m_x;  // 0x24
    float m_y;  // 0x28
};

class CUnkPlaces {
public:
    CUnkPlace* Unk0x004b1690(const float* p_point, int p_kind) const;

    char m_unk0x00[0x08];
    CUnkPlace** m_places; // 0x08
    int m_count;          // 0x0c
};

// The closest numbered place on the flat, of one kind or of any kind when the kind is -1.
// FUNCTION: KNIGHTRIDER 0x004b1690
CUnkPlace* CUnkPlaces::Unk0x004b1690(const float* p_point, int p_kind) const
{
    float best = 3.402823466e+38f;
    CUnkPlace* result = 0;
    for (int i = 0; i < m_count; i++) {
        CUnkPlace* place = m_places[i];
        if (place->m_index != -1 && (p_kind == -1 || p_kind == place->m_kind)) {
            float x = p_point[0] - place->m_x;
            float y = p_point[1] - place->m_y;
            float distance = x * x + y * y;
            if (distance < best) {
                best = distance;
                result = place;
            }
        }
    }
    return result;
}

// Moves counted pointers to memory that holds none yet.
// FUNCTION: KNIGHTRIDER 0x004c9460
CDaviRCPtr<CDaviRC>* Unk0x004c9460(CDaviRCPtr<CDaviRC>* p_first, CDaviRCPtr<CDaviRC>* p_last,
    CDaviRCPtr<CDaviRC>* p_to)
{
    for (; p_first != p_last; p_first++) {
        new (p_to) CDaviRCPtr<CDaviRC>(*p_first);
        p_first->~CDaviRCPtr<CDaviRC>();
        p_to++;
    }
    return p_to;
}

struct CUnkPointerPair {
    CDaviRCPtr<CDaviRC> m_first;
    CDaviRCPtr<CDaviRC> m_second;
};

// FUNCTION: KNIGHTRIDER 0x004b4360
void Unk0x004b4360(CUnkPointerPair* p_first, CUnkPointerPair* p_last)
{
    for (; p_first != p_last; p_first++) {
        p_first->~CUnkPointerPair();
    }
}

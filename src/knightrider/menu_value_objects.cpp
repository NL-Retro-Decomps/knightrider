#include "menu_control_field.h"

// Constructors of four classes of menu objects that hold a value. The class names are not known; these and
// the member names are ours.

// The value, its default and the value before it.
template <class T>
struct CUnkHeldValue {
    CUnkHeldValue(T p_value) : m_value(p_value), m_default(p_value), m_previous(p_value) {}

    T m_value;
    T m_default;
    T m_previous;
};

class CUnkNamedValue : public CDaviMenuObject {
public:
    CUnkNamedValue(const DaviString& p_name, bool p_flag)
        : m_unk0x08(0), m_name(p_name), m_unk0x10(p_flag), m_unk0x11(false), m_unk0x14(0), m_unk0x18(0),
          m_unk0x1c(0), m_unk0x20(0), m_unk0x24(0), m_unk0x28(0)
    {
    }

    int m_unk0x08;     // 0x08
    DaviString m_name; // 0x0c
    bool m_unk0x10;    // 0x10
    bool m_unk0x11;    // 0x11
    int m_unk0x14;
    int m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20;
    int m_unk0x24;
    int m_unk0x28; // 0x28
};

// VTABLE: KNIGHTRIDER 0x00611850
// class CUnkValue0x004a6ce0

class CUnkValue0x004a6ce0 : public CUnkNamedValue {
public:
    CUnkValue0x004a6ce0(const DaviString& p_name, bool p_value, bool p_flag);

    CUnkHeldValue<bool> m_held; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x004a6ce0
CUnkValue0x004a6ce0::CUnkValue0x004a6ce0(const DaviString& p_name, bool p_value, bool p_flag)
    : CUnkNamedValue(p_name, p_flag), m_held(p_value)
{
}

// VTABLE: KNIGHTRIDER 0x00612638
// class CUnkValue0x004a6f90

class CUnkValue0x004a6f90 : public CUnkNamedValue {
public:
    CUnkValue0x004a6f90(const DaviString& p_name, int p_value, bool p_flag);

    CUnkHeldValue<int> m_held; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x004a6f90
CUnkValue0x004a6f90::CUnkValue0x004a6f90(const DaviString& p_name, int p_value, bool p_flag)
    : CUnkNamedValue(p_name, p_flag), m_held(p_value)
{
}

// VTABLE: KNIGHTRIDER 0x00612674
// class CUnkValue0x004a7150

class CUnkValue0x004a7150 : public CUnkNamedValue {
public:
    CUnkValue0x004a7150(const DaviString& p_name, bool p_value, bool p_flag);

    CUnkHeldValue<bool> m_held; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x004a7150
CUnkValue0x004a7150::CUnkValue0x004a7150(const DaviString& p_name, bool p_value, bool p_flag)
    : CUnkNamedValue(p_name, p_flag), m_held(p_value)
{
}

// VTABLE: KNIGHTRIDER 0x006127ac
// class CUnkValue0x004a81b0

class CUnkValue0x004a81b0 : public CUnkNamedValue {
public:
    CUnkValue0x004a81b0(const DaviString& p_name, int p_value, bool p_flag);

    CUnkHeldValue<int> m_held; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x004a81b0
CUnkValue0x004a81b0::CUnkValue0x004a81b0(const DaviString& p_name, int p_value, bool p_flag)
    : CUnkNamedValue(p_name, p_flag), m_held(p_value)
{
}

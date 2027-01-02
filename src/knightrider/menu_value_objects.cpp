#include "davi_string.h"
#include "davi_rc_ptr.h"
#include "davi_rc.h"
#include "davi_array.h"
#include "menu_control_field.h"

// Constructors of six classes of menu properties that hold a value. In the game they are CDaviMenuProperty<T> (from its RTTI, see
// data/classes.tsv); the names CUnkValue0x... and the member names are ours.

// The value, its default and the value before it.
template <class T>
struct CUnkHeldValue {
    CUnkHeldValue(T p_value) : m_value(p_value), m_default(p_value), m_previous(p_value) {}

    T m_value;
    T m_default;
    T m_previous;
};

// The elements of the rows below. Their destructor is called, not put in place.
class CFixedProperty;

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr();

    CFixedProperty* m_object;
};

// CDaviMenuPropertyBase is the game's name (from its RTTI, table 0x006111a8), and so is CDaviMenuProperty<T> for the classes
// below it. CONFIRMED by its own constructor 0x004a16d0 and by 0x004a78e0: it has
// only these two members, its table is stored right after them.
class CDaviMenuPropertyBase : public CDaviMenuObject {
public:
    CDaviMenuPropertyBase(const DaviString& p_name) : m_unk0x08(0), m_name(p_name) {}

    int m_unk0x08;     // 0x08
    DaviString m_name; // 0x0c
};

// VTABLE: KNIGHTRIDER 0x00611850
// class CUnkValue0x004a6ce0

class CUnkValue0x004a6ce0 : public CDaviMenuPropertyBase {
public:
    CUnkValue0x004a6ce0(const DaviString& p_name, bool p_value, bool p_flag);

    bool m_unk0x10;
    bool m_unk0x11;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x14;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x20;
    CUnkHeldValue<bool> m_held; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x004a6ce0
CUnkValue0x004a6ce0::CUnkValue0x004a6ce0(const DaviString& p_name, bool p_value, bool p_flag)
    : CDaviMenuPropertyBase(p_name), m_unk0x10(p_flag), m_unk0x11(false), m_held(p_value)
{
}

// VTABLE: KNIGHTRIDER 0x00612638
// class CUnkValue0x004a6f90

class CUnkValue0x004a6f90 : public CDaviMenuPropertyBase {
public:
    CUnkValue0x004a6f90(const DaviString& p_name, int p_value, bool p_flag);

    bool m_unk0x10;
    bool m_unk0x11;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x14;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x20;
    CUnkHeldValue<int> m_held; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x004a6f90
CUnkValue0x004a6f90::CUnkValue0x004a6f90(const DaviString& p_name, int p_value, bool p_flag)
    : CDaviMenuPropertyBase(p_name), m_unk0x10(p_flag), m_unk0x11(false), m_held(p_value)
{
}

// VTABLE: KNIGHTRIDER 0x00612674
// class CUnkValue0x004a7150

class CUnkValue0x004a7150 : public CDaviMenuPropertyBase {
public:
    CUnkValue0x004a7150(const DaviString& p_name, char p_value, bool p_flag);

    bool m_unk0x10;
    bool m_unk0x11;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x14;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x20;
    CUnkHeldValue<char> m_held; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x004a7150
CUnkValue0x004a7150::CUnkValue0x004a7150(const DaviString& p_name, char p_value, bool p_flag)
    : CDaviMenuPropertyBase(p_name), m_unk0x10(p_flag), m_unk0x11(false), m_held(p_value)
{
}

// VTABLE: KNIGHTRIDER 0x006127ac
// class CUnkValue0x004a81b0

class CUnkValue0x004a81b0 : public CDaviMenuPropertyBase {
public:
    CUnkValue0x004a81b0(const DaviString& p_name, int p_value, bool p_flag);

    bool m_unk0x10;
    bool m_unk0x11;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x14;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x20;
    CUnkHeldValue<int> m_held; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x004a81b0
CUnkValue0x004a81b0::CUnkValue0x004a81b0(const DaviString& p_name, int p_value, bool p_flag)
    : CDaviMenuPropertyBase(p_name), m_unk0x10(p_flag), m_unk0x11(false), m_held(p_value)
{
}

// A value of four numbers.
struct CUnkQuad {
    CUnkQuad() : m_a(0), m_b(0), m_c(0), m_d(0) {}

    int m_a;
    int m_b;
    int m_c;
    int m_d;
};

// VTABLE: KNIGHTRIDER 0x00612728
// class CUnkValue0x004a78e0

class CUnkValue0x004a78e0 : public CDaviMenuPropertyBase {
public:
    CUnkValue0x004a78e0(const DaviString& p_name, CUnkQuad p_value, bool p_flag);

    bool m_unk0x10;
    bool m_unk0x11;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x14;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x20;
    CUnkQuad m_values[3]; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x004a78e0
CUnkValue0x004a78e0::CUnkValue0x004a78e0(const DaviString& p_name, CUnkQuad p_value, bool p_flag)
    : CDaviMenuPropertyBase(p_name), m_unk0x10(p_flag), m_unk0x11(false)
{
    m_values[0] = p_value;
    m_values[1] = p_value;
    m_values[2] = p_value;
}

// VTABLE: KNIGHTRIDER 0x0061274c
// class CUnkValue0x004a7bf0

class CUnkValue0x004a7bf0 : public CDaviMenuPropertyBase {
public:
    CUnkValue0x004a7bf0(const DaviString& p_name, DaviString p_value, bool p_flag);

    bool m_unk0x10;
    bool m_unk0x11;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x14;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x20;
    DaviString m_values[3]; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x004a7bf0
CUnkValue0x004a7bf0::CUnkValue0x004a7bf0(const DaviString& p_name, DaviString p_value, bool p_flag)
    : CDaviMenuPropertyBase(p_name), m_unk0x10(p_flag), m_unk0x11(false)
{
    m_values[0] = p_value;
    m_values[1] = p_value;
    m_values[2] = p_value;
}

// Two of the menu properties (CDaviMenuProperty<T> in the game), only as far as their destructors go.
// VTABLE: KNIGHTRIDER 0x006110f4
class CDaviMenuPropertyInt : public CDaviObjectVirtual {
public:
    CDaviMenuPropertyInt();

    int m_unk0x04[2];
    DaviString m_name; // 0x0c
    bool m_unk0x10;
    bool m_unk0x11;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x14;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x20;
    int m_values[3]; // 0x2c
};

// Only here so that the compiler writes the table and the deleting destructor.
CDaviMenuPropertyInt::CDaviMenuPropertyInt()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00499cf0
// CDaviMenuPropertyInt::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x006111b8
class CDaviMenuPropertyString : public CDaviObjectVirtual {
public:
    CDaviMenuPropertyString();

    int m_unk0x04[2];
    DaviString m_name; // 0x0c
    bool m_unk0x10;
    bool m_unk0x11;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x14;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x20;
    DaviString m_values[3]; // 0x2c
};

// Only here so that the compiler writes the table and the deleting destructor.
CDaviMenuPropertyString::CDaviMenuPropertyString()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00491b40
// CDaviMenuPropertyString::`scalar deleting destructor'

// Only the reference count of the node, as in menu_property_node.cpp.
class NiNode {
public:
    virtual ~NiNode();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// VTABLE: KNIGHTRIDER 0x006115e8
class CDaviMenuPropertyNode : public CDaviObjectVirtual {
public:
    CDaviMenuPropertyNode();

    int m_unk0x04[2];
    DaviString m_name; // 0x0c
    bool m_unk0x10;
    bool m_unk0x11;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x14;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x20;
    CDaviRCPtr<NiNode> m_values[3]; // 0x2c
};

// Only here so that the compiler writes the table and the deleting destructor.
CDaviMenuPropertyNode::CDaviMenuPropertyNode()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004a87e0
// CDaviMenuPropertyNode::`scalar deleting destructor'

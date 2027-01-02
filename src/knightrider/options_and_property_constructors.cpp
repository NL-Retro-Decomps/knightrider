// Constructors of options, a property of a game object and two objects of the renderer. The class names are
// the game's (from its RTTI, data/classes.tsv) or those of the tables annotated elsewhere; the members are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

struct CUnkDirection {
    CUnkDirection(float p_x, float p_y, float p_z) : x(p_x), y(p_y), z(p_z) {}

    float x;
    float y;
    float z;
};

struct CUnkTriple3 {
    float x;
    float y;
    float z;
};

extern CUnkTriple3 g_unk0x0065ce60; // the zero vector, defined in small_vectors.cpp

// The engine's.
class CUnkEngine0x0058eef0 {
public:
    CUnkEngine0x0058eef0(const CUnkDirection& p_direction, float p_value);

    char m_unk0x00[0x10];
};

extern const unsigned short g_unk0x006133fc; // the key that clears a control

class CDaviObjectRefProp : public CDaviRC {};

class CDaviObjectWithRefProp {
public:
    void Unk0x004da6b0(); // ref_prop_on_demand.cpp

    CDaviObjectRefProp* Proxy()
    {
        Unk0x004da6b0();
        return m_proxy;
    }

    int m_unk0x00;
    CDaviObjectRefProp* m_proxy; // 0x04
};

struct CUnkProxyPointer {
    CUnkProxyPointer(CDaviObjectWithRefProp* p_object) : m_proxy(!p_object ? 0 : p_object->Proxy()) {}

    CDaviRCPtr<CDaviObjectRefProp> m_proxy;
};

// STRONGLY SUPPORTED: this class has only the two flags. 0x004ba040 stores this table right after them, and its own table after
// all the other members. The three functions are not pure in the game: its table has small empty ones (0x004b9a60 twice, 0x004cbac0).
// VTABLE: KNIGHTRIDER 0x006130e8
class CDaviGameObjectProperty : public CDaviRC {
public:
    CDaviGameObjectProperty() : m_unk0x08(false), m_unk0x09(true) {}

    virtual void VUnk0x04() = 0;
    virtual void VUnk0x08() = 0;
    virtual void VUnk0x0c() = 0;

    bool m_unk0x08;
    bool m_unk0x09;
};

class CDaviGameObjectLightingProperty : public CDaviGameObjectProperty {
public:
    CDaviGameObjectLightingProperty(void* p_first, void* p_second, CDaviObjectWithRefProp* p_object);
    virtual ~CDaviGameObjectLightingProperty();
    virtual void VUnk0x04();
    virtual void VUnk0x08();
    virtual void VUnk0x0c();

    void* m_unk0x0c;
    void* m_unk0x10;
    int m_unk0x14;
    int m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20;
    CUnkEngine0x0058eef0 m_unk0x24; // 0x24
    bool m_unk0x34;
    bool m_unk0x35;
    bool m_unk0x36;
    float m_unk0x38;
    char m_unk0x3c[0x58 - 0x3c];
    int m_unk0x58;
    CUnkProxyPointer m_target; // 0x5c
    int m_unk0x60;
};

// FUNCTION: KNIGHTRIDER 0x004ba040
CDaviGameObjectLightingProperty::CDaviGameObjectLightingProperty(void* p_first, void* p_second,
                                                                 CDaviObjectWithRefProp* p_object)
    : m_unk0x0c(p_second), m_unk0x10(p_first), m_unk0x14(0), m_unk0x18(0), m_unk0x1c(0), m_unk0x20(0),
      m_unk0x24(CUnkDirection(0.0f, 0.0f, 1.0f), 0.1f), m_unk0x34(false), m_unk0x35(false), m_unk0x36(false),
      m_unk0x38(1.0f), m_unk0x58(0), m_target(p_object), m_unk0x60(0)
{
}

// The table is annotated in deleting_destructors2.cpp.
class CUnkProjectedShadowBase {
public:
    CUnkProjectedShadowBase(CDaviObjectWithRefProp* p_object);
    virtual ~CUnkProjectedShadowBase();

    bool m_unk0x04;
    int m_unk0x08;
    float m_unk0x0c;
    float m_unk0x10;
    int m_unk0x14;
    bool m_unk0x18;
    int m_unk0x1c;
    CUnkTriple3 m_unk0x20;
    float m_unk0x2c;
    float m_unk0x30;
    float m_unk0x34;
    CUnkEngine0x0058eef0 m_unk0x38; // 0x38
    CUnkProxyPointer m_target;      // 0x48
};

// FUNCTION: KNIGHTRIDER 0x00602040
CUnkProjectedShadowBase::CUnkProjectedShadowBase(CDaviObjectWithRefProp* p_object)
    : m_unk0x04(true), m_unk0x08(0), m_unk0x0c(1.2f), m_unk0x10(1.2f), m_unk0x14(0), m_unk0x18(false), m_unk0x1c(0),
      m_unk0x20(g_unk0x0065ce60), m_unk0x2c(0.0f), m_unk0x30(0.0f), m_unk0x34(0.0f),
      m_unk0x38(CUnkDirection(0.0f, 0.0f, 1.0f), 0.3f), m_target(p_object)
{
}

class CGameData {
public:
    CGameData(); // 0x0053a700
    virtual void Unk0x00();

    int m_unk0x04; // 0x04
};

struct CUnkKeyBinding {
    void Set(const unsigned short& p_key, int p_code)
    {
        m_key = p_key;
        m_code = p_code;
    }

    unsigned short m_key;
    int m_code;
};

// VTABLE: KNIGHTRIDER 0x006166cc
// VTABLE: KNIGHTRIDER 0x006166cc
class CUnkOptionKeys : public CGameData {
public:
    CUnkOptionKeys();

    CUnkKeyBinding m_keys[16]; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x00530e30
CUnkOptionKeys::CUnkOptionKeys()
{
    m_keys[0].Set(g_unk0x006133fc, 0x5e);
    m_keys[1].Set(g_unk0x006133fc, 0x63);
    m_keys[2].Set(g_unk0x006133fc, 0x59);
    m_keys[3].Set(g_unk0x006133fc, 0x60);
    m_keys[4].Set(g_unk0x006133fc, 0x61);
    m_keys[5].Set(g_unk0x006133fc, 0x38);
    m_keys[6].Set(g_unk0x006133fc, 0x66);
    m_keys[7].Set(g_unk0x006133fc, 0x65);
    m_keys[8].Set(g_unk0x006133fc, 0x5d);
    m_keys[9].Set(g_unk0x006133fc, 0x64);
    m_keys[10].Set(g_unk0x006133fc, 0x5f);
    m_keys[11].Set(g_unk0x006133fc, 0x1f);
    m_keys[12].Set(g_unk0x006133fc, 0x2b);
    m_keys[13].Set(g_unk0x006133fc, 0x2c);
    m_keys[14].Set(g_unk0x006133fc, 0x1b);
    m_keys[15].Set(g_unk0x006133fc, 0);
}

struct CUnkThreeChoices {
    void Clear()
    {
        for (int i = 0; i < 3; i++) {
            m_values[i] = -1;
        }
    }
    void Reset(int p_first, int p_second, int p_third)
    {
        Clear();
        m_values[0] = p_first;
        m_values[1] = p_second;
        m_values[2] = p_third;
    }

    int m_values[3];
};

// VTABLE: KNIGHTRIDER 0x006166dc
class CGeneralOptions : public CGameData {
public:
    CGeneralOptions();

    CUnkThreeChoices m_unk0x08; // 0x08
    CUnkOptionKeys m_keys;      // 0x14
    int m_unk0x9c;
    int m_unk0xa0;
    int m_unk0xa4;
    int m_unk0xa8;
    int m_unk0xac;
    int m_unk0xb0;
    int m_unk0xb4;
    int m_unk0xb8;
    int m_unk0xbc;
    int m_unk0xc0;
    DaviString m_unk0xc4;
    int m_unk0xc8;
};

// FUNCTION: KNIGHTRIDER 0x005313e0
CGeneralOptions::CGeneralOptions()
    : m_unk0x9c(0), m_unk0xa0(1), m_unk0xa4(100), m_unk0xa8(75), m_unk0xac(75), m_unk0xb0(1), m_unk0xb4(0),
      m_unk0xb8(5), m_unk0xbc(1), m_unk0xc0(0), m_unk0xc4(""), m_unk0xc8(50)
{
    m_unk0x08.Clear();
    m_unk0x08.m_values[0] = 3;
    m_unk0x08.m_values[1] = 5;
    m_unk0x08.m_values[2] = -1;
}

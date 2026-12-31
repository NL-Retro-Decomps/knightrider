// Small methods and constructors of menus, controllers and others. The class names that are not the game's RTTI
// names, and all member names, are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CUnkChoice {
public:
    void Unk0x004210c0();
};

class CDebugMenuItemToggleList {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void Unk0x14(int p_unk);

    void Unk0x00421130(int p_unk);
    void Unk0x00421180(int p_unk);

    char m_unk0x04[0x98];
    int m_count; // 0x9c
    int m_unk0xa0;
    int m_chosen; // 0xa4
};

// FUNCTION: KNIGHTRIDER 0x00421130
void CDebugMenuItemToggleList::Unk0x00421130(int p_unk)
{
    if (m_count <= 0) {
        m_chosen = -1;
    }
    else if (--m_chosen < 0) {
        m_chosen = m_count - 1;
    }
    reinterpret_cast<CUnkChoice*>(this)->Unk0x004210c0();
    Unk0x14(p_unk);
}

extern const float g_unk0x0063ca6c;
extern const float g_unk0x0060e420;

class CUnk0x004c7ad0 {
public:
    float Unk0x004c7ad0(float p_value);

    char m_unk0x00[0x10c];
    float m_unk0x10c;
};

// FUNCTION: KNIGHTRIDER 0x004c7ad0
float CUnk0x004c7ad0::Unk0x004c7ad0(float p_value)
{
    float value = (g_unk0x0063ca6c * m_unk0x10c + g_unk0x0060e420) * p_value;
    if (value < -1.0f) {
        return -1.0f;
    }
    if (value > g_unk0x0060e420) {
        return g_unk0x0060e420;
    }
    return value;
}

extern const float g_unk0x00613b5c;

// VTABLE: KNIGHTRIDER 0x0061521c
class CUnk0x0050e380 : public CDaviRC {
public:
    CUnk0x0050e380();
    virtual ~CUnk0x0050e380();

    int m_unk0x08;
    float m_unk0x0c;
    float m_unk0x10;
    float m_unk0x14;
    bool m_unk0x18;
    char m_unk0x19[0x1c - 0x19];
    bool m_unk0x1c;
    int m_unk0x20;
    int m_unk0x24;
    int m_unk0x28;
    int m_unk0x2c;
    int m_unk0x30;
};

// FUNCTION: KNIGHTRIDER 0x0050e380
CUnk0x0050e380::CUnk0x0050e380()
    : m_unk0x08(0), m_unk0x0c(2.0f), m_unk0x10(g_unk0x00613b5c), m_unk0x14(1.0f), m_unk0x18(true), m_unk0x1c(false),
      m_unk0x20(0), m_unk0x24(0), m_unk0x28(0), m_unk0x2c(0), m_unk0x30(0)
{
}

class CGOControllerChopperType;

// The game calls it CGOController (from its RTTI).
class CGOController {
public:
    CGOController(int p_unk, void* p_owner);
    virtual ~CGOController();

    char m_unk0x04[0xcc];
};

class CGOControllerChopper : public CGOController {
public:
    CGOControllerChopper(void* p_unk, CGOControllerChopperType* p_type);
    virtual ~CGOControllerChopper();

    int m_unk0xd0;
    int m_unk0xd4;
    int m_unk0xd8;
    int m_unk0xdc;
    int m_unk0xe0;
};

// FUNCTION: KNIGHTRIDER 0x00435da0
CGOControllerChopper::CGOControllerChopper(void* p_unk, CGOControllerChopperType* p_type)
    : CGOController(reinterpret_cast<int>(p_unk), p_type), m_unk0xd0(-1), m_unk0xd4(0), m_unk0xd8(0), m_unk0xdc(0), m_unk0xe0(0)
{
}

class CUnkPlainCounted {
public:
    virtual ~CUnkPlainCounted();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnk0x00517390 {
public:
    void Unk0x00517390(CDaviRCPtr<CUnkPlainCounted> p_value);

    CDaviRCPtr<CUnkPlainCounted> m_object;
};

// FUNCTION: KNIGHTRIDER 0x00517390
void CUnk0x00517390::Unk0x00517390(CDaviRCPtr<CUnkPlainCounted> p_value)
{
    m_object = p_value;
}

class CUnk0x005176d0 {
public:
    void Unk0x005176d0(CDaviRCPtr<CUnkPlainCounted> p_value);

    char m_unk0x00[8];
    CDaviRCPtr<CUnkPlainCounted> m_object; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x005176d0
void CUnk0x005176d0::Unk0x005176d0(CDaviRCPtr<CUnkPlainCounted> p_value)
{
    m_object = p_value;
}

// FUNCTION: KNIGHTRIDER 0x00421180
void CDebugMenuItemToggleList::Unk0x00421180(int p_unk)
{
    if (m_count <= 0) {
        m_chosen = -1;
    }
    else if (++m_chosen >= m_count) {
        m_chosen = 0;
    }
    reinterpret_cast<CUnkChoice*>(this)->Unk0x004210c0();
    Unk0x14(p_unk);
}

#include "davi_string.h"

// The types of three force systems make their systems: each gives it a name from its own and a number. The
// class names are the game's (from its RTTI); members, functions, arguments and the number's meaning are ours.
// The other vtables are annotated in derived_classes.cpp.

class CForceSystem;

class CForceSystemType {
public:
    virtual ~CForceSystemType();
    virtual void Unk0x04();
    virtual CForceSystem* Create(int p_unk); // vtable+0x08

    DaviString m_name; // 0x04
    int m_unk0x08;     // 0x08
};

class CForceSystem {
public:
    CForceSystem(int p_unk, const DaviString& p_name, CForceSystemType* p_type);
    virtual ~CForceSystem();

    char m_unk0x04[0x1c - 0x04];
};

class CGVDownForceSystem : public CForceSystem {
public:
    CGVDownForceSystem(int p_unk, const DaviString& p_name, CForceSystemType* p_type);
    virtual ~CGVDownForceSystem();

    float m_unk0x1c; // 0x1c
    float m_unk0x20;
    float m_unk0x24;
    float m_unk0x28;
    float m_unk0x2c;
};

class CKITTDownForceSystem : public CForceSystem {
public:
    CKITTDownForceSystem(int p_unk, const DaviString& p_name, CForceSystemType* p_type);
    virtual ~CKITTDownForceSystem();

    float m_unk0x1c; // 0x1c
    float m_unk0x20;
    float m_unk0x24;
    float m_unk0x28;
    float m_unk0x2c;
    int m_unk0x30; // 0x30
    int m_unk0x34;
    int m_unk0x38;
    int m_unk0x3c;
    int m_unk0x40;
    int m_unk0x44;
};

// VTABLE: KNIGHTRIDER 0x0060f628
class CKITTTurboBoostSystem : public CForceSystem {
public:
    CKITTTurboBoostSystem(int p_unk, const DaviString& p_name, CForceSystemType* p_type);
    virtual ~CKITTTurboBoostSystem();

    float m_unk0x1c; // 0x1c
    float m_unk0x20;
    float m_unk0x24;
    float m_unk0x28;
    float m_unk0x2c;
    float m_unk0x30; // 0x30
    float m_unk0x34;
    float m_unk0x38;
    int m_unk0x3c;
    float m_unk0x40; // 0x40
    float m_unk0x44;
    float m_unk0x48;
    float m_unk0x4c;
    float m_unk0x50; // 0x50
    float m_unk0x54;
    float m_unk0x58;
    float m_unk0x5c;
    float m_unk0x60; // 0x60
    float m_unk0x64;
    int m_unk0x68;
    int m_unk0x6c;
    int m_unk0x70; // 0x70
    int m_unk0x74;
    int m_unk0x78;
    bool m_unk0x7c;
    int m_unk0x80; // 0x80
    bool m_unk0x84;
    int m_unk0x88;
    int m_unk0x8c;
};

class CGVDownForceSystemType : public CForceSystemType {
public:
    virtual CForceSystem* Create(int p_unk);
};

class CKITTDownForceSystemType : public CForceSystemType {
public:
    virtual CForceSystem* Create(int p_unk);
};

class CKITTTurboBoostSystemType : public CForceSystemType {
public:
    virtual CForceSystem* Create(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x00427180
CForceSystem* CGVDownForceSystemType::Create(int p_unk)
{
    DaviString name = DaviString::Format("%s_%d", m_name.Text(), m_unk0x08);
    return new CGVDownForceSystem(p_unk, name, this);
}

// FUNCTION: KNIGHTRIDER 0x004279e0
CForceSystem* CKITTDownForceSystemType::Create(int p_unk)
{
    DaviString name = DaviString::Format("%s_%d", m_name.Text(), m_unk0x08);
    return new CKITTDownForceSystem(p_unk, name, this);
}

// FUNCTION: KNIGHTRIDER 0x0042b2a0
CForceSystem* CKITTTurboBoostSystemType::Create(int p_unk)
{
    DaviString name = DaviString::Format("%s_%d", m_name.Text(), m_unk0x08);
    return new CKITTTurboBoostSystem(p_unk, name, this);
}

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004271f0
CGVDownForceSystem::CGVDownForceSystem(int p_unk, const DaviString& p_name, CForceSystemType* p_type)
    : CForceSystem(p_unk, p_name, p_type),
      m_unk0x1c(20.0f), m_unk0x20(5.0f), m_unk0x24(5.0f), m_unk0x28(30.0f), m_unk0x2c(5.0f)
{
}

// FUNCTION: KNIGHTRIDER 0x00427a50
CKITTDownForceSystem::CKITTDownForceSystem(int p_unk, const DaviString& p_name, CForceSystemType* p_type)
    : CForceSystem(p_unk, p_name, p_type),
      m_unk0x1c(20.0f), m_unk0x20(5.0f), m_unk0x24(5.0f), m_unk0x28(30.0f), m_unk0x2c(5.0f), m_unk0x30(0), m_unk0x34(0), m_unk0x38(0), m_unk0x3c(0), m_unk0x40(0), m_unk0x44(0)
{
}

// FUNCTION: KNIGHTRIDER 0x0042b310
CKITTTurboBoostSystem::CKITTTurboBoostSystem(int p_unk, const DaviString& p_name, CForceSystemType* p_type)
    : CForceSystem(p_unk, p_name, p_type),
      m_unk0x1c(0.5f), m_unk0x20(1.25f), m_unk0x24(0.5f), m_unk0x28(1.0f), m_unk0x2c(0.8f), m_unk0x30(25.0f), m_unk0x34(0.2f), m_unk0x38(0.5f), m_unk0x3c(2), m_unk0x40(2.0f), m_unk0x44(0.5f), m_unk0x48(0.1f), m_unk0x4c(4.0f), m_unk0x50(4.0f), m_unk0x54(0.4f), m_unk0x58(1.5f), m_unk0x5c(1.25f), m_unk0x60(1.25f), m_unk0x64(9.0f), m_unk0x68(3), m_unk0x6c(0), m_unk0x70(0), m_unk0x74(0), m_unk0x78(0), m_unk0x7c(false), m_unk0x80(0), m_unk0x84(false), m_unk0x88(0), m_unk0x8c(3)
{
}
#pragma auto_inline(on)

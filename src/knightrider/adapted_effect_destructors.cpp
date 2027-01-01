// Destructors of the physics effect, a form that asks for a database and a kind of race menu window. The class
// names are the game's (from its RTTI); members and method names are ours. The first two constructors here only
// make the compiler write the deleting destructors.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"


class CDaviGameObject {
public:
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc0];
};

class CDaviGameObjectPhysics {
public:
    virtual ~CDaviGameObjectPhysics();

    char m_unk0x04[0x14];
};

class CDaviGameObjectWithPhysics : public CDaviGameObject {
public:
    CDaviGameObjectPhysics m_body; // 0xc4
};

class CUnkPlainHeld {
public:
    virtual ~CUnkPlainHeld();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkPlainHandle {
    ~CUnkPlainHandle()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkPlainHeld* m_object;
};

// SYNTHETIC: KNIGHTRIDER 0x004f8de0
// CEffectPhysics::`scalar deleting destructor'

class CEffectPhysics : public CDaviGameObjectWithPhysics {
public:
    CEffectPhysics();

    CDaviRCPtr<CDaviRC> m_unk0xdc;
    // 0xe0 to 0x11c is the CUnkEffectFader of effect_fader.h; only its last member, the node, has a destructor. With
    // that class here, the constructor below makes this file write a destructor of the base class that differs
    // (0x004be400).
    char m_unk0xe0[0x118 - 0xe0];
    CUnkPlainHandle m_node; // 0x118
};

CEffectPhysics::CEffectPhysics()
{
}

#pragma auto_inline(off)

class CRaceMenuWindowBase {
public:
    virtual ~CRaceMenuWindowBase();

    char m_unk0x04[0x294];
};

// SYNTHETIC: KNIGHTRIDER 0x0053eb00
// CFormBaseRequester::`scalar deleting destructor'

class CFormBaseRequester : public CRaceMenuWindowBase {
public:
    CFormBaseRequester();

    DaviString m_unk0x298;
    DaviString m_unk0x29c;
    int m_unk0x2a0;
    DaviString m_unk0x2a4;
};

CFormBaseRequester::CFormBaseRequester()
{
}

class CRaceMenuWindowBaseType {
public:
    CRaceMenuWindowBaseType(const DaviString& p_name); // effect_gearbox_constructors.cpp
    virtual ~CRaceMenuWindowBaseType();

    char m_unk0x04[0x40];
};

class CRaceMenuRequesterType {
public:
    void Unk0x0051dd30();
};

// VTABLE: KNIGHTRIDER 0x00615848
class CRaceMenuWindowType : public CRaceMenuWindowBaseType {
public:
    CRaceMenuWindowType(const DaviString& p_name);
    virtual ~CRaceMenuWindowType();

    int m_unk0x44;
    int m_unk0x48;
};

// FUNCTION: KNIGHTRIDER 0x0051dc60
CRaceMenuWindowType::CRaceMenuWindowType(const DaviString& p_name) : CRaceMenuWindowBaseType(p_name), m_unk0x44(0), m_unk0x48(-1)
{
}

// FUNCTION: KNIGHTRIDER 0x0051dc90
CRaceMenuWindowType::~CRaceMenuWindowType()
{
    reinterpret_cast<CRaceMenuRequesterType*>(this)->Unk0x0051dd30();
    m_unk0x44 = 0;
    m_unk0x48 = -1;
}

// The background of a form. CFormBackgroundType is the game's name (from its RTTI).
// VTABLE: KNIGHTRIDER 0x00617388
class CFormBackgroundType : public CRaceMenuWindowType {
public:
    CFormBackgroundType(int p_unk);
    virtual ~CFormBackgroundType();

    int m_unk0x4c;
};

// FUNCTION: KNIGHTRIDER 0x00540440
CFormBackgroundType::CFormBackgroundType(int p_unk) : CRaceMenuWindowType("M_Background"), m_unk0x4c(p_unk)
{
}

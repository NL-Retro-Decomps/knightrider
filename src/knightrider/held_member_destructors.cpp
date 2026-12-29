// Destructors of objects that hold references to other objects. The class names are the game's (from its
// RTTI); the member and helper names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#pragma auto_inline(off)

// A counted object without the -1 on its release.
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

struct CUnkHeldCount {
    int m_unk0x00;
    int m_count; // 0x04
};

class CUnkHeldUsed {
public:
    virtual void Unk0x00(int p_flags);

    CUnkHeldCount* m_uses; // 0x04
};

class CUnkHeldUser : public CDaviRC {
public:
    CUnkHeldUsed* m_used; // 0x08
};

// A reference to a user of an object, which deletes that object when only it and one other still use it.
struct CUnkHeldRef {
    ~CUnkHeldRef()
    {
        if (m_user.Get() && m_user->m_used && m_user->m_used->m_uses && m_user->m_used->m_uses->m_count - 1 == 1) {
            m_user->m_used->Unk0x00(1);
        }
    }

    CDaviRCPtr<CUnkHeldUser> m_user;
};

class CDaviCameraPropertyStatic {
public:
    virtual ~CDaviCameraPropertyStatic();

    char m_unk0x04[8];
};

class CAppCameraPropertyStaticSuperPursuitMode : public CDaviCameraPropertyStatic {
public:
    virtual ~CAppCameraPropertyStaticSuperPursuitMode();

    CUnkHeldRef m_target; // 0x0c
    char m_unk0x10[0x10];
    CDaviRCPtr<CUnkPlainHeld> m_unk0x20;
};

// FUNCTION: KNIGHTRIDER 0x004057b0
CAppCameraPropertyStaticSuperPursuitMode::~CAppCameraPropertyStaticSuperPursuitMode()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00405790
// CAppCameraPropertyStaticSuperPursuitMode::`scalar deleting destructor'

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc0];
};

class CGOController : public CDaviGameObject {
public:
    virtual ~CGOController();

    DaviString m_unk0xc4;
    CUnkHeldRef m_unk0xc8;
};

// FUNCTION: KNIGHTRIDER 0x0052def0
CGOController::~CGOController()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0052ded0
// CGOController::`scalar deleting destructor'

class CRaceMenuWindowBaseType {
public:
    virtual ~CRaceMenuWindowBaseType();

    char m_unk0x04[0x40];
};

// VTABLE: KNIGHTRIDER 0x006155a0
class CRaceMenuRequesterType : public CRaceMenuWindowBaseType {
public:
    virtual ~CRaceMenuRequesterType();
    void Unk0x0051dd30();

    int m_unk0x44;
    int m_unk0x48;
};

// FUNCTION: KNIGHTRIDER 0x0051c890
CRaceMenuRequesterType::~CRaceMenuRequesterType()
{
    Unk0x0051dd30();
    m_unk0x44 = 0;
    m_unk0x48 = -1;
}

// SYNTHETIC: KNIGHTRIDER 0x0053e0f0
// CRaceMenuRequesterType::`scalar deleting destructor'

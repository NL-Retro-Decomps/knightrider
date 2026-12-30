// Destructors of objects that hold references to other objects. The class names are the game's (from its
// RTTI); the member and helper names are ours.

#include "davi_array.h"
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
    CRaceMenuWindowBaseType(const DaviString& p_name); // effect_gearbox_constructors.cpp
    virtual ~CRaceMenuWindowBaseType();

    char m_unk0x04[0x40];
};

// VTABLE: KNIGHTRIDER 0x006155a0
class CRaceMenuRequesterType : public CRaceMenuWindowBaseType {
public:
    CRaceMenuRequesterType(void* p_name); // the name, as derived_constructors.cpp passes it
    virtual ~CRaceMenuRequesterType();
    void Unk0x0051dd30();

    int m_unk0x44;
    int m_unk0x48;
};

// FUNCTION: KNIGHTRIDER 0x0051c860
CRaceMenuRequesterType::CRaceMenuRequesterType(void* p_name)
    : CRaceMenuWindowBaseType(*static_cast<const DaviString*>(p_name)), m_unk0x44(0), m_unk0x48(-1)
{
}

// FUNCTION: KNIGHTRIDER 0x0051c890
CRaceMenuRequesterType::~CRaceMenuRequesterType()
{
    Unk0x0051dd30();
    m_unk0x44 = 0;
    m_unk0x48 = -1;
}

// SYNTHETIC: KNIGHTRIDER 0x0053e0f0
// CRaceMenuRequesterType::`scalar deleting destructor'

class CUnkPhysicsShape {
public:
    virtual ~CUnkPhysicsShape();
};

class CUnkPhysicsBody {
public:
    virtual void Unk0x00();
    virtual ~CUnkPhysicsBody();

    char m_unk0x04[0x2c];
    int m_unk0x30;
};

// The same class as in deleting_destructors3.cpp, with its destructor in the class so that it is put in place.
class CDaviGameObjectPhysics {
public:
    virtual ~CDaviGameObjectPhysics()
    {
        if (m_shape) {
            delete m_shape;
            m_shape = 0;
        }
        m_body->m_unk0x30 = 0;
        delete m_body;
    }

    int m_unk0x04;
    int m_unk0x08;
    CUnkPhysicsShape* m_shape; // 0x0c
    int m_unk0x10;
    CUnkPhysicsBody* m_body; // 0x14
};

struct CUnkPhantomLink {
    int m_unk0x00;
    int m_unk0x04;
};

struct CUnkPhantomData {
    int m_unk0x00;
};

class CDaviGameObjectPhantom : public CDaviGameObject {
public:
    virtual ~CDaviGameObjectPhantom();

    CDaviGameObjectPhysics m_physics; // 0xc4
    CUnkPhantomLink* m_unk0xdc;
    int m_unk0xe0;
    CUnkPhantomData* m_unk0xe4;
};

// FUNCTION: KNIGHTRIDER 0x004bb160
CDaviGameObjectPhantom::~CDaviGameObjectPhantom()
{
    m_unk0xdc->m_unk0x04 = 0;
    if (m_unk0xe4) {
        delete m_unk0xe4;
    }
}

// The next two have their destructor only through CDaviGameObjectPhysics.
class CDaviGameObjectWithPhysics : public CDaviGameObject {
public:
    CDaviGameObjectWithPhysics();

    CDaviGameObjectPhysics m_physics; // 0xc4
};

// Only here so that the compiler writes the table and the deleting destructor.
CDaviGameObjectWithPhysics::CDaviGameObjectWithPhysics()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004be400
// CDaviGameObjectWithPhysics::`scalar deleting destructor'

class CDaviGameObjectPhantomPhysics : public CDaviGameObjectPhysics {
public:
    CDaviGameObjectPhantomPhysics();
};

// Only here so that the compiler writes the table and the deleting destructor.
CDaviGameObjectPhantomPhysics::CDaviGameObjectPhantomPhysics()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004bb410
// CDaviGameObjectPhantomPhysics::`scalar deleting destructor'

class CUnkChildOwner {
public:
    void Unk0x00605c10(); // start_position.cpp
};

// VTABLE: KNIGHTRIDER 0x006131b8
class CDaviGameObjectSun : public CDaviGameObject {
public:
    CDaviGameObjectSun();
    virtual ~CDaviGameObjectSun() { m_unk0xc4->Unk0x00605c10(); }

    CUnkChildOwner* m_unk0xc4;
};

// Only here so that the compiler writes the table and the deleting destructor.
CDaviGameObjectSun::CDaviGameObjectSun()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004bdd60
// CDaviGameObjectSun::`scalar deleting destructor'

class CMovieCameraTrigger : public CDaviGameObjectPhantom {
public:
    CMovieCameraTrigger();

    char m_unk0xe8[0x2c];
    DaviString m_unk0x114;
    char m_unk0x118[0x120 - 0x114 - sizeof(DaviString)];
    DaviString m_unk0x120;
    char m_unk0x124[0x12c - 0x120 - sizeof(DaviString)];
    CDaviRCPtr<CDaviRC> m_unk0x12c;
    CDaviRCPtr<CDaviRC> m_unk0x130;
    CDaviRCPtr<CDaviRC> m_unk0x134;
};

// Only here so that the compiler writes the table and the deleting destructor.
CMovieCameraTrigger::CMovieCameraTrigger()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00431e30
// CMovieCameraTrigger::`scalar deleting destructor'

struct CUnkBoardLine {
    int m_unk0x00;
    DaviString m_text;
};

// VTABLE: KNIGHTRIDER 0x0060f9c4
class CKittBoardComputer : public CDaviObjectVirtual {
public:
    CKittBoardComputer();

    int m_unk0x04;
    DaviArray<DaviString> m_unk0x08;
    DaviString m_unk0x14;
    DaviString m_unk0x18;
    DaviString m_unk0x1c;
    int m_unk0x20[3];
    DaviArray<CUnkBoardLine> m_unk0x2c;
};

// Only here so that the compiler writes the table and the deleting destructor.
CKittBoardComputer::CKittBoardComputer()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00435500
// CKittBoardComputer::`scalar deleting destructor'

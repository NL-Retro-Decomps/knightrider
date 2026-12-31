// The destructors of a few classes that let go of what they hold. The class names are the game's (from its RTTI);
// the other files declare these classes without their members. The member and method names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

struct CUnkHeldShared {
    virtual void Unk0x00();

    int m_refs; // 0x04
};

struct CUnkHeldTarget {
    virtual void Unk0x00(int p_others);

    CUnkHeldShared* m_shared; // 0x04
};

class CUnkHeld : public CDaviRC {
public:
    CUnkHeldTarget* m_target; // 0x08
};

// A holder that tells the target to clean up when only one other keeps it, and then lets go of it.
struct CUnkHeldPtr {
    ~CUnkHeldPtr()
    {
        if (m_held.Get()) {
            CUnkHeld* held = m_held.Get();
            if (held->m_target && held->m_target->m_shared) {
                if (held->m_target->m_shared->m_refs - 1 == 1) {
                    held->m_target->Unk0x00(1);
                }
            }
        }
    }

    CDaviRCPtr<CUnkHeld> m_held;
};

class CDaviCameraPropertyStatic {
public:
    virtual ~CDaviCameraPropertyStatic();
};

class CRaceMenuStateBase {
public:
    virtual ~CRaceMenuStateBase();
};

class CSndSource {
public:
    virtual ~CSndSource();
};

// The destructor of the base is the one the classes between leave in place (0x004bde50).
class CDaviGameObjectType {
public:
    virtual ~CDaviGameObjectType();
};

class CRaceGameObjectEntityType : public CDaviGameObjectType {
};

// What the menu state made, with its destructor in the sixth slot.
struct CUnkMadeForMenu {
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual ~CUnkMadeForMenu();
};

// The voice of a source, with its destructor in the fifth slot.
struct CUnkSourceVoice {
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual ~CUnkSourceVoice();
    virtual void Unk0x14();
};

class CUnkOwnCounted {
public:
    void Unk0x00403d90();
};

struct CUnkOwnPtr {
    ~CUnkOwnPtr()
    {
        if (m_object) {
            m_object->Unk0x00403d90();
        }
    }

    CUnkOwnCounted* m_object;
};

struct CUnkForceOwner {
    char m_unk0x00[0xc];
    int m_count; // 0x0c
};

// VTABLE: KNIGHTRIDER 0x0060e560
class CAppCameraPropertyStaticDebugInfo : public CDaviCameraPropertyStatic {
public:
    virtual ~CAppCameraPropertyStaticDebugInfo();

    char m_unk0x04[8];
    CUnkHeldPtr m_unk0x0c;
    CDaviRCPtr<CDaviRC> m_unk0x10;
};

// VTABLE: KNIGHTRIDER 0x0060e578
class CAppCameraPropertyStaticKittInfo : public CDaviCameraPropertyStatic {
public:
    virtual ~CAppCameraPropertyStaticKittInfo();

    char m_unk0x04[0xc];
    CUnkHeldPtr m_unk0x10;
    int m_unk0x14;
    CDaviRCPtr<CDaviRC> m_unk0x18;
    CDaviRCPtr<CDaviRC> m_unk0x1c;
};

// VTABLE: KNIGHTRIDER 0x0061568c
class CRaceMenuState : public CRaceMenuStateBase {
public:
    virtual ~CRaceMenuState();

    char m_unk0x04[0x24];
    CUnkMadeForMenu* m_unk0x28;
};

// VTABLE: KNIGHTRIDER 0x006139bc
class CSndSource2d : public CSndSource {
public:
    virtual ~CSndSource2d();
    void Unk0x004d3870();

    char m_unk0x04[0x44];
    CUnkSourceVoice* m_unk0x48;
};

// VTABLE: KNIGHTRIDER 0x00613590
class CForceSystem {
public:
    virtual ~CForceSystem();

    int m_unk0x04;
    void* m_unk0x08;
    int m_unk0x0c;
    DaviString m_unk0x10;
    int m_unk0x14;
    CUnkForceOwner* m_unk0x18;
};

class CDaviGameObjectCollisionFilterType : public CRaceGameObjectEntityType {
public:
    virtual ~CDaviGameObjectCollisionFilterType();

    char m_unk0x04[0x30];
    DaviArray<CUnkOwnPtr> m_unk0x34;
};

// The base of the game's CSndSourceMusic is CSndSource2d, that of CSndSource3d the plain source.
// VTABLE: KNIGHTRIDER 0x006139f0
class CSndSourceMusic : public CSndSource2d {
public:
    virtual ~CSndSourceMusic();
};

// VTABLE: KNIGHTRIDER 0x00613a24
class CSndSource3d : public CSndSource {
public:
    virtual ~CSndSource3d();

    void Unk0x004d3870()
    {
        reinterpret_cast<CSndSource2d*>(this)->Unk0x004d3870();
    }

    char m_unk0x04[0x44];
    CUnkSourceVoice* m_unk0x48;
};

// VTABLE: KNIGHTRIDER 0x0060f9ac
class CAppCameraPropertyStaticTimeAndLapView : public CDaviCameraPropertyStatic {
public:
    virtual ~CAppCameraPropertyStaticTimeAndLapView();

    char m_unk0x04[8];
    CUnkHeldPtr m_unk0x0c;
    CDaviRCPtr<CDaviRC> m_unk0x10;
    CDaviRCPtr<CDaviRC> m_unk0x14;
};

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x004d3870
void CSndSource2d::Unk0x004d3870()
{
    m_unk0x48->Unk0x14();
}

// FUNCTION: KNIGHTRIDER 0x00404060
CAppCameraPropertyStaticDebugInfo::~CAppCameraPropertyStaticDebugInfo()
{
}

// FUNCTION: KNIGHTRIDER 0x00404470
CAppCameraPropertyStaticKittInfo::~CAppCameraPropertyStaticKittInfo()
{
}

// FUNCTION: KNIGHTRIDER 0x0051c9d0
CRaceMenuState::~CRaceMenuState()
{
    if (m_unk0x28) {
        delete m_unk0x28;
        m_unk0x28 = 0;
    }
}

// FUNCTION: KNIGHTRIDER 0x004d3790
CSndSource2d::~CSndSource2d()
{
    if (m_unk0x48) {
        Unk0x004d3870();
        delete m_unk0x48;
        m_unk0x48 = 0;
    }
}

// FUNCTION: KNIGHTRIDER 0x004cab70
CForceSystem::~CForceSystem()
{
    delete m_unk0x08;
    m_unk0x18->m_count++;
}

// FUNCTION: KNIGHTRIDER 0x0052e6d0
CDaviGameObjectCollisionFilterType::~CDaviGameObjectCollisionFilterType()
{
}

// FUNCTION: KNIGHTRIDER 0x004349f0
CAppCameraPropertyStaticTimeAndLapView::~CAppCameraPropertyStaticTimeAndLapView()
{
}

// FUNCTION: KNIGHTRIDER 0x004d3900
CSndSourceMusic::~CSndSourceMusic()
{
    if (m_unk0x48) {
        Unk0x004d3870();
        delete m_unk0x48;
        m_unk0x48 = 0;
    }
}

// FUNCTION: KNIGHTRIDER 0x004d3ac0
CSndSource3d::~CSndSource3d()
{
    if (m_unk0x48) {
        Unk0x004d3870();
        delete m_unk0x48;
        m_unk0x48 = 0;
    }
}

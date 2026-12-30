// Destructors of objects that keep a row of counted pointers. The class names are the game's (from its
// RTTI); the member and helper names are ours.

#define DAVI_RC_CALLS_DELETE_THIS

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// The same counting as CDaviRC, for the rows whose release the original puts in place as a whole.
class CUnkHeld {
public:
    virtual ~CUnkHeld();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

#pragma auto_inline(off)

class CUnkNamedAt0x0c;
int Unk0x0040b4d0(CDaviRCPtr<CUnkNamedAt0x0c> p_entry, const DaviString& p_key); // name_comparators.cpp
typedef int (*CUnkNameCompare)(CDaviRCPtr<CUnkNamedAt0x0c>, const DaviString&);

class CRaceGameLevel {
public:
    CRaceGameLevel(void* p_unk, int p_value); // 0x004e7ba0
    virtual ~CRaceGameLevel();

    char m_unk0x04[0xb0];
};

// VTABLE: KNIGHTRIDER 0x0060e68c
class CAppGameLevel : public CRaceGameLevel {
public:
    CAppGameLevel(void* p_unk);
    virtual ~CAppGameLevel();

    DaviArray<CDaviRCPtr<CUnkHeld> > m_unk0xb4;
    int m_descending; // 0xc0
    CUnkNameCompare m_compare;
    bool m_unique;
    int m_unk0xcc;
};

// name_comparators.cpp
// FUNCTION: KNIGHTRIDER 0x0040b480
CAppGameLevel::CAppGameLevel(void* p_unk)
    : CRaceGameLevel(p_unk, 0), m_descending(0), m_compare(Unk0x0040b4d0), m_unique(true), m_unk0xcc(0)
{
}

// FUNCTION: KNIGHTRIDER 0x0040b540
CAppGameLevel::~CAppGameLevel()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0040b520
// CAppGameLevel::`scalar deleting destructor'

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc0];
};

// VTABLE: KNIGHTRIDER 0x0060ef98
class CDaviGameObjectCinematicDirector : public CDaviGameObject {
public:
    virtual ~CDaviGameObjectCinematicDirector();

    DaviArray<CDaviRCPtr<CUnkHeld> > m_unk0xc4;
};

// FUNCTION: KNIGHTRIDER 0x00420190
CDaviGameObjectCinematicDirector::~CDaviGameObjectCinematicDirector()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00420170
// CDaviGameObjectCinematicDirector::`scalar deleting destructor'

struct CUnk0x00487270 {
    CUnk0x00487270(int p_unk);
    ~CUnk0x00487270();

    char m_unk0x00[0x74];
};

// VTABLE: KNIGHTRIDER 0x0060efd8
class CDebugMenuItem : public CDaviObjectVirtual {
public:
    CDebugMenuItem(const DaviString& p_text);
    virtual ~CDebugMenuItem();

    int m_unk0x04;
    DaviArray<CDaviRCPtr<CDaviRC> > m_unk0x08;
    bool m_unk0x14;
    DaviString m_unk0x18;
    CUnk0x00487270 m_unk0x1c;
    int m_unk0x90;
    int m_unk0x94;
};

// STUB: KNIGHTRIDER 0x004870d0
CUnk0x00487270::CUnk0x00487270(int p_unk)
{
}

// FUNCTION: KNIGHTRIDER 0x00420960
CDebugMenuItem::CDebugMenuItem(const DaviString& p_text)
    : m_unk0x04(0), m_unk0x14(false), m_unk0x18(p_text), m_unk0x1c(0), m_unk0x90(0), m_unk0x94(0)
{
}

// FUNCTION: KNIGHTRIDER 0x004209e0
CDebugMenuItem::~CDebugMenuItem()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004209c0
// CDebugMenuItem::`scalar deleting destructor'

struct CUnkRows0x00531840 {
    void Unk0x00531840();
};

// VTABLE: KNIGHTRIDER 0x006166f4
class CGameScore : public CDaviObjectVirtual {
public:
    virtual ~CGameScore();

    int m_unk0x04;
    DaviArray<CDaviRCPtr<CDaviRC> > m_unk0x08;
};

// FUNCTION: KNIGHTRIDER 0x005317d0
CGameScore::~CGameScore()
{
    reinterpret_cast<CUnkRows0x00531840*>(this)->Unk0x00531840();
}

// SYNTHETIC: KNIGHTRIDER 0x00531ae0
// CGameScore::`scalar deleting destructor'

// A counted object whose release the original puts in place without the -1.
class CUnkPlainRow {
public:
    virtual ~CUnkPlainRow();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// A reference to a user of an object, which deletes that object when only it and one other still use it.
struct CUnkRowCount {
    int m_unk0x00;
    int m_count; // 0x04
};

class CUnkRowUsed {
public:
    virtual void Unk0x00(int p_flags);

    CUnkRowCount* m_uses; // 0x04
};

class CUnkRowUser : public CDaviRC {
public:
    CUnkRowUsed* m_used; // 0x08
};

struct CUnkRowRef {
    ~CUnkRowRef()
    {
        if (m_user.Get() && m_user->m_used && m_user->m_used->m_uses && m_user->m_used->m_uses->m_count - 1 == 1) {
            m_user->m_used->Unk0x00(1);
        }
    }

    CDaviRCPtr<CUnkRowUser> m_user;
};

// VTABLE: KNIGHTRIDER 0x00614694
class CEffectParticleSystemEvent : public CDaviObjectVirtual {
public:
    CEffectParticleSystemEvent();
    virtual ~CEffectParticleSystemEvent();

    int m_unk0x04;
    CDaviRCPtr<CUnkHeld> m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    CDaviRCPtr<CUnkPlainRow> m_unk0x14;
    CDaviRCPtr<CUnkHeld> m_unk0x18;
    CUnkRowRef m_unk0x1c;
    CDaviRCPtr<CUnkHeld> m_unk0x20;
};

// FUNCTION: KNIGHTRIDER 0x004f5950
CEffectParticleSystemEvent::CEffectParticleSystemEvent() : m_unk0x04(0), m_unk0x0c(0), m_unk0x10(0)
{
}

// FUNCTION: KNIGHTRIDER 0x004f59a0
CEffectParticleSystemEvent::~CEffectParticleSystemEvent()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004f5980
// CEffectParticleSystemEvent::`scalar deleting destructor'

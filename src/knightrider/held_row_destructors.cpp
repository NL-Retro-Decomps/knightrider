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

class CRaceGameLevel {
public:
    virtual ~CRaceGameLevel();

    char m_unk0x04[0xb0];
};

// VTABLE: KNIGHTRIDER 0x0060e68c
class CAppGameLevel : public CRaceGameLevel {
public:
    virtual ~CAppGameLevel();

    DaviArray<CDaviRCPtr<CUnkHeld> > m_unk0xb4;
};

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
    ~CUnk0x00487270();

    char m_unk0x00[4];
};

// VTABLE: KNIGHTRIDER 0x0060efd8
class CDebugMenuItem : public CDaviObjectVirtual {
public:
    virtual ~CDebugMenuItem();

    int m_unk0x04;
    DaviArray<CDaviRCPtr<CDaviRC> > m_unk0x08;
    int m_unk0x14;
    DaviString m_unk0x18;
    CUnk0x00487270 m_unk0x1c;
};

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

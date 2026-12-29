// The destructor of a game state with rows of names. The class name is the game's (from its RTTI); the member
// and helper names are ours.

#define DAVI_RC_CALLS_DELETE_THIS

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#pragma auto_inline(off)

// A counted object with the -1 on its release, put in place.
class CUnkHeldState {
public:
    virtual ~CUnkHeldState();

    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

void Unk0x0043ba00(DaviString* p_first, DaviString* p_last);

struct CUnkStateRow {
    ~CUnkStateRow()
    {
        Unk0x0043ba00(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    DaviString* m_items;
    int m_count;
    int m_capacity;
};

struct CUnkStateList {
    DaviString m_name;
    CUnkStateRow m_row;            // 0x04
    CDaviRCPtr<CDaviRC> m_unk0x10;
};

class CAppGameState {
public:
    virtual ~CAppGameState();

    char m_unk0x04[0x3c];
};

// VTABLE: KNIGHTRIDER 0x0060e6ec
class CAppGameStateBriefing : public CAppGameState {
public:
    virtual ~CAppGameStateBriefing();

    DaviArray<DaviString> m_unk0x40;
    DaviArray<int> m_unk0x4c;
    int m_unk0x58[3];
    CUnkStateList m_unk0x64;
    char m_unk0x78[0x1c];
    CDaviRCPtr<CUnkHeldState> m_unk0x94;
    CDaviRCPtr<CUnkHeldState> m_unk0x98;
};

// FUNCTION: KNIGHTRIDER 0x0040b8e0
CAppGameStateBriefing::~CAppGameStateBriefing()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0040b8c0
// CAppGameStateBriefing::`scalar deleting destructor'

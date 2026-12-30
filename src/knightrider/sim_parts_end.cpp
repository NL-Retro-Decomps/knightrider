// The destructor of the parts of the simulation. The names are ours, except CDaviRC and CDaviNiFontTextMgr.

// the items of the kept row are released by a call
#pragma inline_depth(5)

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CDaviNiFontTextMgr {
public:
    virtual ~CDaviNiFontTextMgr(); // counted_constructors_two.cpp

    char m_unk0x04[0x54 - 4];
};

// A counted object with the -1 on its release, put in place.
class CUnkSimHeld {
public:
    virtual ~CUnkSimHeld();

    __forceinline void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkShownSim {
    ~CUnkShownSim()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkSimHeld* m_object;
};

// The parts of the simulation, which begin with a counted object.
class CUnkSimParts {
public:
    ~CUnkSimParts();

    CDaviRC m_counted;                      // 0x00
    CDaviNiFontTextMgr m_texts;             // 0x08
    DaviArray<CDaviRCPtr<CDaviRC> > m_kept; // 0x5c
    char m_unk0x68[0x8c - 0x68];
    CUnkShownSim m_shown; // 0x8c
    char m_unk0x90[0x9c - 0x90];
    DaviArray<int> m_numbers; // 0x9c
    char m_unk0xa8[0xc0 - 0xa8];
};

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x00417a80
CUnkSimParts::~CUnkSimParts()
{
}

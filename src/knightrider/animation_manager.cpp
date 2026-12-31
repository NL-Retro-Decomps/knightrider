// The constructor and deleting destructor of the menu animation manager. The class name CDaviMenuAnimationManager is
// the game's (from its RTTI); the member names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

#pragma auto_inline(off)

// Counted objects that the animation manager holds.
class CUnkAnimationSource {
public:
    virtual ~CUnkAnimationSource();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CFixedProperty : public CDaviRC {};

class CUnkSequencePlayer {
public:
    void Unk0x00490c30(); // queued_sequences.cpp
};

// VTABLE: KNIGHTRIDER 0x00610fb4
class CDaviMenuAnimationManager : public CDaviObjectVirtual {
public:
    CDaviMenuAnimationManager();
    virtual ~CDaviMenuAnimationManager()
    {
        reinterpret_cast<CUnkSequencePlayer*>(this)->Unk0x00490c30();
    }

    int m_unk0x04;
    CDaviRCPtr<CUnkAnimationSource> m_source;           // 0x08
    CDaviRCPtr<CDaviRC> m_owner;                        // 0x0c
    DaviArray<CDaviRCPtr<CFixedProperty> > m_shared;    // 0x10
    DaviArray<int> m_queue;                             // 0x1c
    int m_unk0x28;
    int m_unk0x2c;
    int m_unk0x30;
};

// SYNTHETIC: KNIGHTRIDER 0x00490a80
// CDaviMenuAnimationManager::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x00490a40
CDaviMenuAnimationManager::CDaviMenuAnimationManager() : m_unk0x04(0x0), m_unk0x28(0x0), m_unk0x2c(0x0), m_unk0x30(0x0)
{
}

// At this depth the end of an item in a template (davi_array.h) stays a call of the deleting destructor. The compiler
// makes the templates at the end of the file, so that is where the depth counts.
#pragma inline_depth(4)

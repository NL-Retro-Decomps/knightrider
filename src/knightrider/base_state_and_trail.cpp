// Destructors of a game state and of a trail. CDaviGameState and CEffectParticleTrail are the game's names (from its
// RTTI), the others are ours.

#include "davi_array.h"
#include "davi_memory.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CUnkHeld : public CDaviRC {};

// The steps are LIKELY: with these, the compiler clears the members the way the original does.
template <class T>
struct CUnkOwnedRow {
    ~CUnkOwnedRow() { DropAll(); }

    void DropAll()
    {
        Free();
        Forget();
    }
    void Free()
    {
        DestroyItems(m_items, m_items + m_count);
        operator delete(m_items);
    }
    void Forget()
    {
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    T* m_items;     // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

class CDaviGameState : public CDaviRC {
public:
    CDaviGameState();
    virtual ~CDaviGameState();

    CDaviRCPtr<CUnkHeld> m_unk0x08; // 0x08
    CDaviRCPtr<CUnkHeld> m_unk0x0c; // 0x0c
    int m_unk0x10;
    bool m_unk0x14;
    bool m_unk0x15;
    CUnkOwnedRow<DaviString> m_unk0x18; // 0x18
    int m_unk0x24;
};

// Only so that the compiler writes the table.
CDaviGameState::CDaviGameState()
{
}

// FUNCTION: KNIGHTRIDER 0x004be810
CDaviGameState::~CDaviGameState()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004be760
// CDaviGameState::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x006146b0
class CEffectParticleTrail : public CDaviRC {
public:
    virtual ~CEffectParticleTrail();
    void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); }

    CDaviRCPtr<CUnkHeld> m_unk0x08; // 0x08
    CDaviRCPtr<CUnkHeld> m_unk0x0c; // 0x0c
    CUnkOwnedRow<int> m_unk0x10;    // 0x10
    CDaviRCPtr<CUnkHeld> m_unk0x1c; // 0x1c
    char m_unk0x20[0x34 - 0x20];
};

// The deleting destructor (pooled_deleting_destructors.cpp) calls this one.
#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004f7d30
CEffectParticleTrail::~CEffectParticleTrail()
{
}
#pragma auto_inline(on)

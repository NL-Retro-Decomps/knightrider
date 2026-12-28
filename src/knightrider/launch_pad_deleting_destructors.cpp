// Deleting destructors of the particle launch pads: each releases its counted pointers and gives its memory back
// to the pools of DaviMemory. The class names are the game's (from its RTTI); members and sizes are ours, the
// sizes being what the program frees.

#include "davi_memory.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CEffectParticleLaunchPad : public CDaviRC {
public:
    CEffectParticleLaunchPad();
    void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); }

    char m_unk0x08[0x74];
    CDaviRCPtr<CDaviRC> m_unk0x7c;
    char m_unk0x80[0x4];
    CDaviRCPtr<CDaviRC> m_unk0x84;
};

// Only so that the compiler writes the table.
CEffectParticleLaunchPad::CEffectParticleLaunchPad()
{
}

class CEffectParticleLaunchPadPoint : public CEffectParticleLaunchPad {
public:
    CEffectParticleLaunchPadPoint();

    char m_unk0x88[0x34];
    CDaviRCPtr<CDaviRC> m_unk0xbc;
};

CEffectParticleLaunchPadPoint::CEffectParticleLaunchPadPoint()
{
}

class CEffectParticleLaunchPadParticle : public CEffectParticleLaunchPad {
public:
    CEffectParticleLaunchPadParticle();

    CDaviRCPtr<CDaviRC> m_unk0x88;
    char m_unk0x8c[0x34];
};

CEffectParticleLaunchPadParticle::CEffectParticleLaunchPadParticle()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004f1370
// CEffectParticleLaunchPad::`scalar deleting destructor'

// SYNTHETIC: KNIGHTRIDER 0x004f1d30
// CEffectParticleLaunchPadPoint::`scalar deleting destructor'

// SYNTHETIC: KNIGHTRIDER 0x004f1ec0
// CEffectParticleLaunchPadParticle::`scalar deleting destructor'

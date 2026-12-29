// Deleting destructors of the particle launch pads: each releases its counted pointers and gives its memory back
// to the pools of DaviMemory. The class names are the game's (from its RTTI); members and sizes are ours, the
// sizes being what the program frees.

#include "davi_memory.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

// VTABLE: KNIGHTRIDER 0x00614530
class CEffectParticleLaunchPad : public CDaviRC {
public:
    CEffectParticleLaunchPad();
    CEffectParticleLaunchPad(CDaviRC* p_unk);
    void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); }

    char m_unk0x08[0x68];
    float m_unk0x70;
    int m_unk0x74;
    int m_unk0x78;
    CDaviRCPtr<CDaviRC> m_unk0x7c;
    bool m_unk0x80;
    CDaviRCPtr<CDaviRC> m_unk0x84;
};

// Only so that the compiler writes the table.
CEffectParticleLaunchPad::CEffectParticleLaunchPad()
{
}

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004f1330
CEffectParticleLaunchPad::CEffectParticleLaunchPad(CDaviRC* p_unk)
    : m_unk0x70(-1.0f), m_unk0x74(0), m_unk0x78(0), m_unk0x80(false), m_unk0x84(p_unk)
{
}
#pragma auto_inline(on)

class CEffectParticleLaunchPadPoint : public CEffectParticleLaunchPad {
public:
    CEffectParticleLaunchPadPoint();

    char m_unk0x88[0x34];
    CDaviRCPtr<CDaviRC> m_unk0xbc;
};

CEffectParticleLaunchPadPoint::CEffectParticleLaunchPadPoint()
{
}

// VTABLE: KNIGHTRIDER 0x006145a0
class CEffectParticleLaunchPadParticle : public CEffectParticleLaunchPad {
public:
    CEffectParticleLaunchPadParticle();
    CEffectParticleLaunchPadParticle(CDaviRC* p_particle, CDaviRC* p_unk);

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

// VTABLE: KNIGHTRIDER 0x0061454c
class CEffectParticleLaunchPadNode : public CEffectParticleLaunchPad {
public:
    CEffectParticleLaunchPadNode(CDaviRC* p_node, CDaviRC* p_unk);

    CDaviRCPtr<CDaviRC> m_node; // 0x88
};

// FUNCTION: KNIGHTRIDER 0x004f1810
CEffectParticleLaunchPadNode::CEffectParticleLaunchPadNode(CDaviRC* p_node, CDaviRC* p_unk)
    : CEffectParticleLaunchPad(p_unk), m_node(p_node)
{
}

// VTABLE: KNIGHTRIDER 0x00614568
class CEffectParticleLaunchPadGeometry : public CEffectParticleLaunchPad {
public:
    CEffectParticleLaunchPadGeometry(CDaviRC* p_geometry, CDaviRC* p_unk);

    CDaviRCPtr<CDaviRC> m_geometry; // 0x88
};

// FUNCTION: KNIGHTRIDER 0x004f18d0
CEffectParticleLaunchPadGeometry::CEffectParticleLaunchPadGeometry(CDaviRC* p_geometry, CDaviRC* p_unk)
    : CEffectParticleLaunchPad(p_unk), m_geometry(p_geometry)
{
}

// FUNCTION: KNIGHTRIDER 0x004f1e80
CEffectParticleLaunchPadParticle::CEffectParticleLaunchPadParticle(CDaviRC* p_particle, CDaviRC* p_unk)
    : CEffectParticleLaunchPad(p_unk), m_unk0x88(p_particle)
{
}

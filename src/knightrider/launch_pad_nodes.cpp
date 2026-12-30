// The particle launch pads at a node and at a geometry. Their destructor calls DeleteThis for the pointers of the
// launch pad itself. The class names are the game's (from its RTTI); members and sizes are ours.

#include "davi_memory.h"
#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_rc.h"
#include "davi_rc_ptr.h"

// Its table and constructors are in launch_pad_deleting_destructors.cpp.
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

// A pointer to the node, whose release does not mark the count before it deletes.
struct CUnkLoose {
    virtual ~CUnkLoose();
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkLoosePtr {
    CUnkLoosePtr(CDaviRC* p_object) : m_object(reinterpret_cast<CUnkLoose*>(p_object))
    {
        if (m_object) {
            m_object->m_refs++;
        }
    }
    ~CUnkLoosePtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkLoose* m_object;
};

// The one of the node and of the geometry is the same code.
// SYNTHETIC: KNIGHTRIDER 0x004f1850
// CEffectParticleLaunchPadNode::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x0061454c
class CEffectParticleLaunchPadNode : public CEffectParticleLaunchPad {
public:
    CEffectParticleLaunchPadNode(CDaviRC* p_node, CDaviRC* p_unk);

    CUnkLoosePtr m_node; // 0x88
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


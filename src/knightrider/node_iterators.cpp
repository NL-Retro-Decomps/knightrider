// Objects that go through a node of a scene and all below it. CDaviNiObjectIterator, CDaviShadowSkinIterator and
// CDaviRaceChunkSystemIteratorStaticGeom are the game's names (from its RTTI), the others are ours.

#define NODE_POINTER_IS_PASSED_ON
#include "node_pointer.h"
#include "davi_array.h"

class CUnkOwnCounted {
public:
    virtual ~CUnkOwnCounted();

    void Unk0x00403d90()
    {
        if (--m_refCount == 0) {
            delete this;
        }
    }

    int m_refCount; // 0x04
};

// Many files call this one.
// TEMPLATE: KNIGHTRIDER 0x00403d90
// CUnkOwnCounted::Unk0x00403d90

struct CUnkFoundPart {
    ~CUnkFoundPart()
    {
        if (m_object) {
            m_object->Unk0x00403d90();
        }
    }

    CUnkOwnCounted* m_object; // 0x00
};

// The steps are LIKELY: with this many, the compiler stops putting the calls in place where the original does.
struct CUnkFoundRow {
    CUnkFoundRow() : m_items(0), m_count(0), m_capacity(0) {}
    ~CUnkFoundRow() { DropAll(); }

    void DropAll() { Clear(); }
    void Clear()
    {
        DestroyItems(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CUnkFoundPart* m_items; // 0x00
    int m_count;            // 0x04
    int m_capacity;         // 0x08
};

class CDaviNiObjectIterator {
public:
    CDaviNiObjectIterator() {}
    virtual void Unk0x00() = 0;
    virtual ~CDaviNiObjectIterator() {}
    virtual void Unk0x00489910(void* p_node);

    CUnkFoundRow m_found; // 0x04
};

// VTABLE: KNIGHTRIDER 0x0060e5e0
// class CDaviNiObjectIterator

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x00489910
void CDaviNiObjectIterator::Unk0x00489910(void* p_node)
{
}
#pragma auto_inline(on)

// Shared with the other iterators.
// SYNTHETIC: KNIGHTRIDER 0x004c0280
// CDaviNiObjectIterator::`scalar deleting destructor'

class CUnkCountedNode {
public:
    virtual ~CUnkCountedNode();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// The counted pointer to a node, as a parameter: here the function that gets it releases it.
inline CDaviRCPtr<NiNode>::~CDaviRCPtr()
{
    CUnkCountedNode* object = reinterpret_cast<CUnkCountedNode*>(m_object);
    if (object) {
        object->Release();
    }
}

class CShadowSkin;

// VTABLE: KNIGHTRIDER 0x00612c48
class CDaviShadowSkinIterator : public CDaviNiObjectIterator {
public:
    CDaviShadowSkinIterator(bool p_unk0x10, CShadowSkin* p_target, int p_unk0x18)
        : m_unk0x10(p_unk0x10), m_target(p_target), m_unk0x18(p_unk0x18)
    {
    }
    virtual void Unk0x00();

    bool m_unk0x10;    // 0x10
    CShadowSkin* m_target; // 0x14
    int m_unk0x18;     // 0x18
};

// Goes through a node and what is below it for a shadow.
// FUNCTION: KNIGHTRIDER 0x004b3000
void Unk0x004b3000(CDaviRCPtr<NiNode> p_node, CShadowSkin* p_target, int p_unk0, bool p_unk1)
{
    CDaviShadowSkinIterator iterator(p_unk1, p_target, p_unk0);
    iterator.Unk0x00489910(reinterpret_cast<CUnkCountedNode*>(p_node.m_object));
}

class CUnkChunkSystem;

// VTABLE: KNIGHTRIDER 0x00612a88
class CDaviRaceChunkSystemIteratorStaticGeom : public CDaviNiObjectIterator {
public:
    CDaviRaceChunkSystemIteratorStaticGeom(bool p_unk0x10, CUnkChunkSystem* p_target, int p_unk0x18)
        : m_unk0x10(p_unk0x10), m_target(p_target), m_unk0x18(p_unk0x18)
    {
    }
    virtual void Unk0x00();

    bool m_unk0x10;    // 0x10
    CUnkChunkSystem* m_target; // 0x14
    int m_unk0x18;     // 0x18
};

// The same for the pieces of a track.
// FUNCTION: KNIGHTRIDER 0x004aff00
void Unk0x004aff00(CDaviRCPtr<NiNode> p_node, CUnkChunkSystem* p_target, int p_unk0, bool p_unk1)
{
    CDaviRaceChunkSystemIteratorStaticGeom iterator(p_unk1, p_target, p_unk0);
    iterator.Unk0x00489910(reinterpret_cast<CUnkCountedNode*>(p_node.m_object));
}

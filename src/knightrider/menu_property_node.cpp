#include "davi_rc_ptr.h"

// The constructors of the menu property of a node and of the three properties derived from it. The names of
// CDaviMenuProperty, CDaviMenuPropertyNode and the three derived classes, of NiNode and of NiPointer are the
// game's (from its RTTI); the game's NiPointer<NiNode> stands here as a CDaviRCPtr, which compiles alike.
// Members, arguments and functions are ours.

class CDaviMenuObject;

// Only the reference count of the node: it is deleted when its last reference goes.
class NiNode {
public:
    virtual ~NiNode();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// The template <NiPointer<NiNode> > of the game.
class CUnkMenuPropertyOfNode {
public:
    CUnkMenuPropertyOfNode(CDaviMenuObject* p_owner, CDaviRCPtr<NiNode> p_node, int p_unk);
    virtual void Unk0x00();
};

// VTABLE: KNIGHTRIDER 0x006115e8
class CDaviMenuPropertyNode : public CUnkMenuPropertyOfNode {
public:
    CDaviMenuPropertyNode(CDaviMenuObject* p_owner, CDaviRCPtr<NiNode> p_node, int p_unk);
};

// VTABLE: KNIGHTRIDER 0x006115c4
class CDaviMenuPropertyCarousel : public CDaviMenuPropertyNode {
public:
    CDaviMenuPropertyCarousel(CDaviMenuObject* p_owner, CDaviRCPtr<NiNode> p_node, int p_unk);
};

// VTABLE: KNIGHTRIDER 0x006119ac
class CDaviMenuPropertyEdit : public CDaviMenuPropertyNode {
public:
    CDaviMenuPropertyEdit(CDaviMenuObject* p_owner, CDaviRCPtr<NiNode> p_node, int p_unk);
};

// VTABLE: KNIGHTRIDER 0x00612168
class CDaviMenuPropertySliderThumb : public CDaviMenuPropertyNode {
public:
    CDaviMenuPropertySliderThumb(CDaviMenuObject* p_owner, CDaviRCPtr<NiNode> p_node, int p_unk);
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x00494170
CDaviMenuPropertyNode::CDaviMenuPropertyNode(CDaviMenuObject* p_owner, CDaviRCPtr<NiNode> p_node, int p_unk)
    : CUnkMenuPropertyOfNode(p_owner, p_node, p_unk)
{
}

// FUNCTION: KNIGHTRIDER 0x00494120
CDaviMenuPropertyCarousel::CDaviMenuPropertyCarousel(
    CDaviMenuObject* p_owner, CDaviRCPtr<NiNode> p_node, int p_unk)
    : CDaviMenuPropertyNode(p_owner, p_node, p_unk)
{
}

// FUNCTION: KNIGHTRIDER 0x00496d60
CDaviMenuPropertyEdit::CDaviMenuPropertyEdit(CDaviMenuObject* p_owner, CDaviRCPtr<NiNode> p_node, int p_unk)
    : CDaviMenuPropertyNode(p_owner, p_node, p_unk)
{
}

// FUNCTION: KNIGHTRIDER 0x0049d210
CDaviMenuPropertySliderThumb::CDaviMenuPropertySliderThumb(
    CDaviMenuObject* p_owner, CDaviRCPtr<NiNode> p_node, int p_unk)
    : CDaviMenuPropertyNode(p_owner, p_node, p_unk)
{
}
#pragma auto_inline(on)

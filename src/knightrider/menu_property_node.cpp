#include "davi_rc_ptr.h"

// The constructors of the menu property of a node and of the three properties derived from it. The names of
// CDaviMenuProperty, CDaviMenuPropertyNode and the three derived classes, of NiNode and of NiPointer are the
// game's (from its RTTI); the game's NiPointer<NiNode> stands here as a CDaviRCPtr, which compiles alike.
// Members, arguments and functions are ours.

class DaviString;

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

// The template <NiPointer<NiNode> > of the game; its constructor is in menu_value_pointers.cpp.
class CUnkValue0x004a8490 {
public:
    CUnkValue0x004a8490(const DaviString& p_name, CDaviRCPtr<NiNode> p_node, bool p_flag);
    virtual void Unk0x00();
};

class CDaviMenuPropertyNode : public CUnkValue0x004a8490 {
public:
    CDaviMenuPropertyNode(const DaviString& p_name, CDaviRCPtr<NiNode> p_node, bool p_flag);
};

// VTABLE: KNIGHTRIDER 0x006115c4
class CDaviMenuPropertyCarousel : public CDaviMenuPropertyNode {
public:
    CDaviMenuPropertyCarousel(const DaviString& p_name, CDaviRCPtr<NiNode> p_node, bool p_flag);
};

// VTABLE: KNIGHTRIDER 0x006119ac
class CDaviMenuPropertyEdit : public CDaviMenuPropertyNode {
public:
    CDaviMenuPropertyEdit(const DaviString& p_name, CDaviRCPtr<NiNode> p_node, bool p_flag);
};

// VTABLE: KNIGHTRIDER 0x00612168
class CDaviMenuPropertySliderThumb : public CDaviMenuPropertyNode {
public:
    CDaviMenuPropertySliderThumb(const DaviString& p_name, CDaviRCPtr<NiNode> p_node, bool p_flag);
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x00494170
CDaviMenuPropertyNode::CDaviMenuPropertyNode(const DaviString& p_name, CDaviRCPtr<NiNode> p_node, bool p_flag)
    : CUnkValue0x004a8490(p_name, p_node, p_flag)
{
}

// FUNCTION: KNIGHTRIDER 0x00494120
CDaviMenuPropertyCarousel::CDaviMenuPropertyCarousel(
    const DaviString& p_name, CDaviRCPtr<NiNode> p_node, bool p_flag)
    : CDaviMenuPropertyNode(p_name, p_node, p_flag)
{
}

// FUNCTION: KNIGHTRIDER 0x00496d60
CDaviMenuPropertyEdit::CDaviMenuPropertyEdit(const DaviString& p_name, CDaviRCPtr<NiNode> p_node, bool p_flag)
    : CDaviMenuPropertyNode(p_name, p_node, p_flag)
{
}

// FUNCTION: KNIGHTRIDER 0x0049d210
CDaviMenuPropertySliderThumb::CDaviMenuPropertySliderThumb(
    const DaviString& p_name, CDaviRCPtr<NiNode> p_node, bool p_flag)
    : CDaviMenuPropertyNode(p_name, p_node, p_flag)
{
}
#pragma auto_inline(on)

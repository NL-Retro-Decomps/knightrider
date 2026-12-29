// The class name is the game's (from its RTTI). The other names are ours.

#include "davi_menu_node.h"

// FUNCTION: KNIGHTRIDER 0x004a1000
CDaviMenuNode::CDaviMenuNode(void* p_unk1, void* p_unk2) : CDaviGameObject(p_unk1, p_unk2)
{
    m_pCounted = new CDaviMenuAnimationManager();
}

// FUNCTION: KNIGHTRIDER 0x004a10c0
void CDaviMenuNode::Unk0x004a10c0()
{
    if (m_pCounted.Get() != 0) {
        m_pCounted.Get()->Release();
    }
    m_pCounted.Clear();
    Unk0x004b7330();
}

// The callee is not decompiled yet; keep the call so the function shape matches.
#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x004b6ee0
CDaviGameObject::CDaviGameObject(void* p_a, void* p_b)
{
}

// STUB: KNIGHTRIDER 0x004b7330
void CDaviGameObject::Unk0x004b7330()
{
}

#pragma auto_inline(on)

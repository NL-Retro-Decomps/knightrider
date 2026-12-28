// The class name is the game's (from its RTTI). The other names are ours.

#include "davi_rc.h"

// The base of the menu node. name guessed: only this one function is known.
// The destructor is defined in game_object_forward.cpp; declaring it virtual
// here puts the base subobject at offset 0 like the original.
class CDaviGameObject {
public:
    void Unk0x004b7330(); // name guessed: CDaviGameObject vtable slot 12
    virtual ~CDaviGameObject();
};

class CDaviMenuNode : public CDaviGameObject {
public:
    // name guessed: CDaviMenuNode vtable slot 12 (offset 0x30); overrides the base
    virtual void Unk0x004a10c0();

    char m_unk0x04[0xc0];
    CDaviRC* m_pCounted; // 0xc4 // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004a10c0
void CDaviMenuNode::Unk0x004a10c0()
{
    if (m_pCounted != 0) {
        m_pCounted->Release();
    }
    m_pCounted = 0;
    Unk0x004b7330();
}

// The callee is not decompiled yet; keep the call so the function shape matches.
#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x004b7330
void CDaviGameObject::Unk0x004b7330()
{
}

#pragma auto_inline(on)
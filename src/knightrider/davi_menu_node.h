#ifndef DAVI_MENU_NODE_H
#define DAVI_MENU_NODE_H

// The class names are the game's (from its RTTI). The other names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

// The base of the menu node. name guessed: only this one function is known.
// The destructor is defined in game_object_forward.cpp; declaring it virtual
// here puts the base subobject at offset 0 like the original.
class CDaviGameObject {
public:
    CDaviGameObject(void* p_a, void* p_b);
    void Unk0x004b7330(); // name guessed: CDaviGameObject vtable slot 12
    virtual ~CDaviGameObject();
};

class CDaviMenuAnimationManager : public CDaviRC {
public:
    CDaviMenuAnimationManager();

    char m_unk0x08[0x2c]; // 0x08: after CDaviRC::m_refs at 0x04
};

// VTABLE: KNIGHTRIDER 0x00611160
class CDaviMenuNode : public CDaviGameObject {
public:
    CDaviMenuNode(void* p_unk1, void* p_unk2);
    virtual ~CDaviMenuNode() {}

    // name guessed: CDaviMenuNode vtable slot 12 (offset 0x30); overrides the base
    virtual void Unk0x004a10c0();

    char m_unk0x04[0xc0];
    CDaviRCPtr<CDaviRC> m_pCounted; // 0xc4 // name guessed
};

// SYNTHETIC: KNIGHTRIDER 0x004a22f0
// CDaviMenuNode::`scalar deleting destructor'

#endif

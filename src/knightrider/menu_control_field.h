// A field of a menu form. The class name CDaviMenuControlField is the game's (from its RTTI), the other names
// are ours. The classes between it and CDaviObjectVirtual are left out, and m_unk0x04 is their reference count.

#ifndef MENU_CONTROL_FIELD_H
#define MENU_CONTROL_FIELD_H

#include "davi_rc.h"
#include "davi_string.h"

// VTABLE: KNIGHTRIDER 0x00611acc
class CDaviMenuControlField : public CDaviObjectVirtual {
public:
    virtual ~CDaviMenuControlField();
    void* Unk0x00499630();

    int m_unk0x04;       // 0x04
    int m_unk0x08;       // 0x08
    int m_unk0x0c;       // 0x0c
    DaviString m_unk0x10; // 0x10
};

#endif

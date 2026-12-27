// A field of a menu form. The class name CDaviMenuControlField is the game's (from its RTTI), the other names
// are ours. The classes between it and CDaviObjectVirtual are left out, and m_unk0x04 is their reference count.

#ifndef MENU_CONTROL_FIELD_H
#define MENU_CONTROL_FIELD_H

#include "davi_rc.h"
#include "davi_string.h"

// The base of the field. LIKELY CDaviMenuObject, the first class the RTTI lists above it. It has no members of
// its own here: the constructor of the field stores this table before it writes them (0x499600).
// VTABLE: KNIGHTRIDER 0x00610fd0
class CDaviMenuObject : public CDaviRC {
public:
    virtual void* Unk0x00490a70();
};

// VTABLE: KNIGHTRIDER 0x00611acc
class CDaviMenuControlField : public CDaviMenuObject {
public:
    CDaviMenuControlField();
    virtual ~CDaviMenuControlField();
    virtual void* Unk0x00490a70(); // at 0x00499630

    int m_unk0x08;        // 0x08
    int m_unk0x0c;        // 0x0c
    DaviString m_unk0x10; // 0x10
};

#endif

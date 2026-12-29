#ifndef DAVI_GAME_OBJECT_WATER_H
#define DAVI_GAME_OBJECT_WATER_H

// The deleting destructor of CDaviGameObjectWater. The class name is the game's (from its RTTI);
// the member names are ours. The class declares no destructor of its own: the compiler's
// deleting destructor stores no table of its own, as in the original.

#include "davi_array.h"
#include "davi_rc_ptr.h"

// What the counted pointer at 0xe0 points to: it deletes itself where it is released.
struct CUnkWaterObject {
    virtual ~CUnkWaterObject();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
};

// VTABLE: KNIGHTRIDER 0x006161e8
class CDaviGameObjectWater : public CDaviGameObject {
public:
    CDaviGameObjectWater(); // only so that the compiler writes the table

    char m_unk0x04[0xc4 - 4];
    char m_unk0xc4[0xd4 - 0xc4];
    DaviArray<void*> m_unk0xd4;             // name guessed
    CDaviRCPtr<CUnkWaterObject> m_unk0xe0;  // name guessed
};

// SYNTHETIC: KNIGHTRIDER 0x0052c1a0
// CDaviGameObjectWater::`scalar deleting destructor'

#endif

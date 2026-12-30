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
    CDaviGameObject(void* p_name, void* p_type); // game_object_constructor.cpp
    virtual ~CDaviGameObject();
};

// VTABLE: KNIGHTRIDER 0x006161e8
class CDaviGameObjectWater : public CDaviGameObject {
public:
    CDaviGameObjectWater(void* p_name, void* p_type, float p_a, float p_b, float p_c, float p_d);

    char m_unk0x04[0xc4 - 4];
    float m_unk0xc4;                        // name guessed
    float m_unk0xc8;
    float m_unk0xcc;
    bool m_unk0xd0;
    DaviArray<void*> m_unk0xd4;             // name guessed
    CDaviRCPtr<CUnkWaterObject> m_unk0xe0;  // name guessed
    int m_unk0xe4;
    float m_unk0xe8;
    float m_unk0xec;
    float m_unk0xf0;
    float m_unk0xf4;
};

// SYNTHETIC: KNIGHTRIDER 0x0052c1a0
// CDaviGameObjectWater::`scalar deleting destructor'

#endif

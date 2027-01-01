#ifndef DAVI_GAME_OBJECT_WATER_H
#define DAVI_GAME_OBJECT_WATER_H

// A piece of water, with its deleting destructor. The class name is the game's (from its RTTI);
// the member names are ours. The class declares no destructor of its own: the compiler's
// deleting destructor stores no table of its own, as in the original.

#include "davi_array.h"
#include "davi_rc_ptr.h"
#include "stepped_countdown.h"

// The element of the rows of points, under the name that it has in leaf_methods_three.cpp.
struct CUnkTriple {
    CUnkTriple() {}
    CUnkTriple(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkTriple operator+(const CUnkTriple& p_other) const
    {
        return CUnkTriple(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }

    float m_x;
    float m_y;
    float m_z;
};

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
    CDaviGameObjectWater(void* p_name, void* p_type, float p_waveAmp, float p_waveTime, float p_wavePeriodX,
        float p_wavePeriodY);

    void Unk0x0052c210();                       // sine_table_and_controls.cpp
    void Unk0x0052c260();                       // water_waves.cpp
    bool Unk0x0052c430(int p_unk0, int p_unk1); // water_waves.cpp

    char m_unk0x04[0xc4 - 4];
    CUnkSteppedCountdown m_countdown;    // 0xc4: one wave
    DaviArray<CUnkTriple> m_rest;        // 0xd4: where the points are in the world when there are no waves
    CDaviRCPtr<CUnkWaterObject> m_shape; // 0xe0
    float m_now;                         // 0xe4: 0x0052c420 (slot 1, the step) stores the time here
    // The names of the settings that 0x0052bff0 reads.
    float m_waveTime;    // 0xe8: "wavetime"
    float m_waveAmp;     // 0xec: "waveamp"
    float m_wavePeriodX; // 0xf0: "waveperiodX"
    float m_wavePeriodY; // 0xf4: "waveperiodY"
};

// SYNTHETIC: KNIGHTRIDER 0x0052c1a0
// CDaviGameObjectWater::`scalar deleting destructor'

#endif

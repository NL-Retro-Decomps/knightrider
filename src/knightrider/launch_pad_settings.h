#ifndef LAUNCH_PAD_SETTINGS_H
#define LAUNCH_PAD_SETTINGS_H

#include "davi_rc.h"

struct CUnkVector3;
struct IniSection;
class CUnkScaledPlace;

// From where and in which directions a launch pad sends its particles. The class name is the game's (CONFIRMED: the
// constructor stores the vtable that the RTTI gives to it); the members are named after the settings that 0x004f1220
// reads.
// VTABLE: KNIGHTRIDER 0x00614524
class CEffectParticleLaunchPadSettings : public CDaviRC {
public:
    CEffectParticleLaunchPadSettings(); // leaf_methods_three.cpp
    void Unk0x004f1070(const CUnkScaledPlace* p_pad, CUnkVector3* p_place, CUnkVector3* p_speed); // launch_place.cpp
    void Unk0x004f1220(IniSection* p_section); // launch_settings.cpp

    int m_shape;       // 0x08
    float m_minZ;      // 0x0c: the angles from the z axis
    float m_maxZ;      // 0x10
    float m_minY;      // 0x14: the angles around the z axis, counted from the x axis (0x004f10ce-0x004f10df), although
    float m_maxY;      // 0x18: the settings are called LaunchAngleFromYMin and LaunchAngleFromYMax
    float m_minRadius; // 0x1c
    float m_maxRadius; // 0x20
};

CEffectParticleLaunchPadSettings* Unk0x004f1030(IniSection* p_section); // leaf_methods_three.cpp: makes and reads one

#endif

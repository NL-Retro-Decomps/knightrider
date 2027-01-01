#ifndef AI_DRIVER_STEERING_PARTS_H
#define AI_DRIVER_STEERING_PARTS_H

// What a computer driver steers its car with: the controls of the car and the calculations, for 0x0051a6d0
// (ai_driver_steering_plain.cpp) and 0x0051e6d0 (ai_driver_steering.cpp). The names are ours.

#include "ai_vehicle_driver.h"

#include <math.h>

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

class CLeaf0x0051a6b0 {
public:
    // leaf_getters_100b.cpp: the acceleration that changes the first speed to the second over a distance
    float Unk0x0051a6b0(float p_unk1, float p_unk2, float p_unk3);
};

class CUnkSteps {
public:
    // leaf_methods_three.cpp: the radius of the corner that a speed is for. STRONGLY SUPPORTED: it looks the speed up in the row
    // at 0x118 and gives (2 * index)^2 (0x0051adb0). 0x0051acd0 goes the other way in the same row: it takes the speed at
    // sqrt(radius) / 2 (0x0051ad70).
    float Unk0x0051ad00(float p_value);
};

// small_methods2.cpp and leaf_methods_seven.cpp: the controls of the car
class CUnkControls {
public:
    void Unk0x0050b850(); // lets go of everything
};

class CUnk0x0050b8d0 {
public:
    void Unk0x0050b8d0(bool p_unk);
};

class CUnk0x0050b8f0 {
public:
    void Unk0x0050b8f0(float p_steering);
};

class CUnk0x0050b930 {
public:
    void Unk0x0050b930(float p_gas);
};

class CUnk0x0050b950 {
public:
    void Unk0x0050b950(float p_brake);
};

class CUnk0x0050b970 {
public:
    void Unk0x0050b970(bool p_boosted);
};

class CUnk0x0050b9d0 {
public:
    void Unk0x0050b9d0(int p_unk); // the handbrake
};

// That these are functions serves the match: the three numbers are copied.
inline CUnkVector Place(const CUnkBody* p_body)
{
    return p_body->m_place;
}

// The speed of the car in its own directions: to the side, ahead (m_unk0x238 of CUnkBody) and up.
inline CUnkVector OwnSpeed(const CUnkBody* p_body)
{
    return *reinterpret_cast<const CUnkVector*>(&p_body->m_unk0x228[0x234 - 0x228]);
}

// Found by searching, for 0x0051e6d0: read through these, the length in Level and the distance ahead match.
inline float X(const CUnkVector& p_vector)
{
    return p_vector.m_x;
}

inline float Y(const CUnkVector& p_vector)
{
    return p_vector.m_y;
}

// Makes the length of the level part one, or makes it zero, as in road_chunks_near_place.cpp. Nothing here uses the height.
inline void Level(CUnkVector& p_vector)
{
    float length = static_cast<float>(sqrt(Y(p_vector) * Y(p_vector) + X(p_vector) * X(p_vector)));
    if (length > 0.000001f) {
        float scale = g_unk0x0060e420 / length;
        p_vector.m_x *= scale;
        p_vector.m_y *= scale;
    }
    else {
        p_vector.m_x = 0.0f;
        p_vector.m_y = 0.0f;
    }
}

// Brings an angle within half a turn on both sides.
inline float Wrap(float p_angle)
{
    return p_angle - static_cast<float>(floor((p_angle - -3.1415927f) * 0.15915494f)) * 6.2831855f;
}

#endif

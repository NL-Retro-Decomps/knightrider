// A debug print that goes nowhere, a car's steps of one frame and two string comparisons for sorting. The names
// are ours.

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "davi_string.h"

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x004d0290
void Unk0x004d0290(const char* p_format, ...)
{
    char text[0x800];
    va_list arguments;
    va_start(arguments, p_format);
    text[0x7ff] = 0;
    _vsnprintf(text, 0x7ff, p_format, arguments);
    va_end(arguments);
}

struct CUnkNamedRow {
    DaviString m_name; // 0x00
};

// FUNCTION: KNIGHTRIDER 0x004d0410
int Unk0x004d0410(const CUnkNamedRow* p_left, const CUnkNamedRow* p_right)
{
    return _strcmpi(p_left->m_name.Text(), p_right->m_name.Text());
}

struct CUnkLaterNamedRow {
    char m_unk0x00[0x1c];
    DaviString m_name; // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x004d0430
int Unk0x004d0430(const CUnkLaterNamedRow* p_left, const CUnkNamedRow* p_right)
{
    return _strcmpi(p_left->m_name.Text(), p_right->m_name.Text());
}

class CUnkFrameParts {
public:
    void Unk0x004c98e0();
};

class CUnkWheelSpeeds {
public:
    void Unk0x004ca080();
};

class CUnkEffectSetup {
public:
    void Unk0x004ca2a0();
};

class CLeaf0x004c98d0 {
public:
    int* Unk0x004c98d0(int p_unk); // leaf_getters_50.cpp

    char m_unk0x00[0x18];
};

class CLeaf0x004c9d60 {
public:
    int* Unk0x004c9d60(int p_unk); // leaf_getters_50.cpp

    char m_unk0x00[0x30];
};

class CUnkFrameShown {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24(int p_row, float p_value);
    virtual void V28();
};

struct CUnkFrameEngine {
    char m_unk0x00[0xc4];
    CUnkFrameShown* m_shown; // 0xc4
};

struct CIntPtr;

class CLeaf0x004c9d70 {
public:
    void Unk0x004c9d70(CIntPtr* p_unk); // leaf_getters_100b.cpp
};

class CUnkSamples {
public:
    void Unk0x004c9d20(); // tiny_methods2.cpp
};

class CUnk0x004cafe0 {
public:
    void Unk0x004cafe0(const int& p_value); // small_methods.cpp

    char m_unk0x00[0x28];
};

class CLeaf0x004cafc0 {
public:
    void Unk0x004cafc0(); // leaf_getters_50.cpp
};

class CUnk0x004caff0 {
public:
    void* Unk0x004caff0(); // trivial_methods.cpp
};

class CUnk0x004c9ab0 {
public:
    void Unk0x004c9ab0(const int& p_value); // small_methods.cpp

    char m_unk0x00[0x14];
};

class CLeaf0x004c9aa0 {
public:
    void Unk0x004c9aa0(); // leaf_getters_50.cpp
};

class CUnk0x004c9ac0 {
public:
    void* Unk0x004c9ac0(); // trivial_methods.cpp
};

class CUnk0x004ca630 {
public:
    void Unk0x004ca630(const int& p_value); // small_methods.cpp

    char m_unk0x00[0x64];
};

class CUnk0x004ca620 {
public:
    void Unk0x004ca620(); // leaf_getters.cpp
};

class CUnkFrameCar {
public:
    void Unk0x004ca040(int p_value);
    void Unk0x004ca0c0();
    void Unk0x004ca160(int p_value);
    void Unk0x004ca210();
    float& Value(int p_row) { return m_values[p_row]; }

    int m_count; // 0x00
    char m_unk0x04[0x1c - 4];
    CUnkFrameEngine* m_engine; // 0x1c
    float* m_values;           // 0x20
    char m_unk0x24[0x2c - 0x24];
    char m_unk0x2c[0x38 - 0x2c];
    CUnk0x004ca630 m_total;  // 0x38
    CUnk0x004c9ab0 m_second; // 0x9c
    CUnk0x004cafe0 m_first;  // 0xb0
    CLeaf0x004c9d60 m_source; // 0xd8
    CUnkFrameParts m_parts; // 0x108
};

// STUB: KNIGHTRIDER 0x004c98e0
void CUnkFrameParts::Unk0x004c98e0()
{
}

// FUNCTION: KNIGHTRIDER 0x004ca0c0
void CUnkFrameCar::Unk0x004ca0c0()
{
    reinterpret_cast<CLeaf0x004c9d70*>(&m_source)->Unk0x004c9d70(reinterpret_cast<CIntPtr*>(m_unk0x2c));
    reinterpret_cast<CUnkSamples*>(&m_source)->Unk0x004c9d20();
    m_first.Unk0x004cafe0(*reinterpret_cast<int*>(m_source.m_unk0x00 + 4));
    reinterpret_cast<CLeaf0x004cafc0*>(&m_first)->Unk0x004cafc0();
    m_second.Unk0x004c9ab0(*static_cast<int*>(reinterpret_cast<CUnk0x004caff0*>(&m_first)->Unk0x004caff0()));
    reinterpret_cast<CLeaf0x004c9aa0*>(&m_second)->Unk0x004c9aa0();
    m_total.Unk0x004ca630(*static_cast<int*>(reinterpret_cast<CUnk0x004c9ac0*>(&m_second)->Unk0x004c9ac0()));
    reinterpret_cast<CUnk0x004ca620*>(&m_total)->Unk0x004ca620();
}

// STUB: KNIGHTRIDER 0x004ca160
void CUnkFrameCar::Unk0x004ca160(int p_value)
{
}

// FUNCTION: KNIGHTRIDER 0x004ca210
void CUnkFrameCar::Unk0x004ca210()
{
    for (int i = 0; i < m_count; i++) {
        Value(i) = *reinterpret_cast<float*>(m_source.Unk0x004c9d60(i));
        Value(i) *= 0.07957747f;
        Value(i) += *reinterpret_cast<float*>(reinterpret_cast<CLeaf0x004c98d0*>(&m_parts)->Unk0x004c98d0(i));
        m_engine->m_shown->V24(i, Value(i));
    }
    m_engine->m_shown->V28();
}

// FUNCTION: KNIGHTRIDER 0x004ca040
void CUnkFrameCar::Unk0x004ca040(int p_value)
{
    reinterpret_cast<CUnkWheelSpeeds*>(this)->Unk0x004ca080();
    Unk0x004ca0c0();
    reinterpret_cast<CUnkEffectSetup*>(this)->Unk0x004ca2a0();
    Unk0x004ca160(p_value);
    m_parts.Unk0x004c98e0();
    Unk0x004ca210();
}

class CUnkTwoWays {
public:
    void Unk0x004ce600(int p_value);
    void Unk0x004ce7d0(int p_value);
    void Unk0x004cea20(int p_value);

    char m_unk0x00[0x30c];
    bool m_off; // 0x30c
};

// STUB: KNIGHTRIDER 0x004ce7d0
void CUnkTwoWays::Unk0x004ce7d0(int p_value)
{
}

// STUB: KNIGHTRIDER 0x004cea20
void CUnkTwoWays::Unk0x004cea20(int p_value)
{
}

// FUNCTION: KNIGHTRIDER 0x004ce600
void CUnkTwoWays::Unk0x004ce600(int p_value)
{
    if (!m_off) {
        Unk0x004ce7d0(p_value);
        Unk0x004cea20(p_value);
    }
}

class CUnkSlot {
public:
    void Unk0x004cbdb0(int p_value);
};

class CUnkSlotTable {
public:
    void Unk0x004cd300(int p_value, int p_index);

    char m_unk0x00[0x14];
    CUnkSlot** m_slots; // 0x14
};

// FUNCTION: KNIGHTRIDER 0x004cd300
void CUnkSlotTable::Unk0x004cd300(int p_value, int p_index)
{
    if (m_slots[p_index]) {
        m_slots[p_index]->Unk0x004cbdb0(p_value);
    }
}

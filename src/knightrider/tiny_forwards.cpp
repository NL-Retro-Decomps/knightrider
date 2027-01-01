// Functions that only go on to another one. The names are ours.

#include "davi_array.h"

class CLeaf0x00421e00 {
public:
    int Unk0x00421e00(); // leaf_getters_50f.cpp
    int Unk0x00421e10();
};

// FUNCTION: KNIGHTRIDER 0x00421e10
int CLeaf0x00421e00::Unk0x00421e10()
{
    return Unk0x00421e00();
}

class CLeaf0x00602d70 {
public:
    static void Unk0x00602d70(); // leaf_getters_50.cpp
    static void Unk0x006079c0();
    static void Unk0x006071a0();
};

extern int g_unk0x00675764; // leaf_getters_100.cpp
extern int g_unk0x00675760;

// Empties the pools.
#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x006079c0
void CLeaf0x00602d70::Unk0x006079c0()
{
    Unk0x00602d70();
    g_unk0x00675764 = 0;
}

// FUNCTION: KNIGHTRIDER 0x006071a0
void CLeaf0x00602d70::Unk0x006071a0()
{
    Unk0x006079c0();
    g_unk0x00675760 = 0;
}
#pragma auto_inline(on)

class CUnkModelShower {
public:
    void Unk0x0049bea0(); // group_loads.cpp
};

class CUnkSwitchedItem {
public:
    void Unk0x0049bde0();
};

// FUNCTION: KNIGHTRIDER 0x0049bde0
void CUnkSwitchedItem::Unk0x0049bde0()
{
    reinterpret_cast<CUnkModelShower*>(this)->Unk0x0049bea0();
}

// Two rows, of which the second is emptied once more.
class CUnkTwoRows {
public:
    CUnkTwoRows();

    DaviArray<int> m_first;  // 0x00
    DaviArray<int> m_second; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x004caba0
CUnkTwoRows::CUnkTwoRows()
{
    m_second.Clear(false);
}

float Unk0x00568a50(); // the time of NetImmerse

class CUnkTimeSource {
public:
    virtual float Now();
};

// FUNCTION: KNIGHTRIDER 0x004b44e0
float CUnkTimeSource::Now()
{
    return Unk0x00568a50();
}

// Steps of the state of a mission and of the physics. All names are ours.

#include "davi_array.h"

void Unk0x004a9290();                                // trivial_methods.cpp
void Unk0x00518300(void* p_items, int p_capacity);   // menu_progress_end.cpp

inline void DestroyNumbers(int* p_from, int* p_end)
{
    reinterpret_cast<void (*)(int*, int*)>(Unk0x004a9290)(p_from, p_end);
}

struct CUnkNumberRow {
    ~CUnkNumberRow()
    {
        DestroyNumbers(m_items, m_items + m_count);
        Unk0x00518300(m_items, m_capacity);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    int* m_items;   // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

template <class T>
struct CUnkKeptRow {
    void Empty()
    {
        DestroyItems(m_items, m_items + m_count);
        m_count = 0;
    }

    T* m_items;     // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

extern float g_unk0x00614964; // small_defaults.cpp

class CUnk0x00508cd0 {
public:
    void Unk0x00508cd0();

    int m_unk0x00;
    CUnkKeptRow<CUnkNumberRow> m_unk0x04; // 0x04
    CUnkKeptRow<int> m_unk0x10;           // 0x10
    CUnkKeptRow<int> m_unk0x1c;           // 0x1c
    float m_unk0x28;
    int m_unk0x2c;
    int m_unk0x30;
    bool m_unk0x34;
    CUnkKeptRow<int> m_unk0x38; // 0x38
    int m_unk0x44;
    int m_unk0x48;
    int m_unk0x4c;
    bool m_unk0x50;
    int m_unk0x54;
    int m_unk0x58;
    int m_unk0x5c;
    float m_unk0x60;
    float m_unk0x64;
    int m_unk0x68;
    bool m_unk0x6c;
    int m_unk0x70;
    int m_unk0x74;
    int m_unk0x78;
    int m_unk0x7c;
    int m_unk0x80;
    int m_unk0x84;
};

// FUNCTION: KNIGHTRIDER 0x00508cd0
void CUnk0x00508cd0::Unk0x00508cd0()
{
    m_unk0x38.Empty();
    m_unk0x1c.Empty();
    m_unk0x10.Empty();
    m_unk0x04.Empty();
    m_unk0x34 = false;
    m_unk0x2c = -1;
    m_unk0x48 = 0;
    m_unk0x4c = 0;
    m_unk0x80 = -1;
    m_unk0x54 = 0;
    m_unk0x6c = false;
    m_unk0x50 = false;
    m_unk0x84 = 0;
    m_unk0x78 = 0;
    m_unk0x30 = 0;
    m_unk0x44 = 0;
    m_unk0x70 = -1;
    m_unk0x7c = -1;
    m_unk0x28 = g_unk0x00614964;
    m_unk0x5c = 0;
    m_unk0x58 = 0;
    m_unk0x64 = 0.01f;
    m_unk0x60 = 0.1f;
    m_unk0x68 = 0;
    m_unk0x74 = 0;
}

class CUnkWorld {
public:
    char m_unk0x00[0x18];
    bool m_free; // 0x18
};

extern CUnkWorld* g_unk0x0065b5e8; // handlers_and_factories.cpp
CUnkWorld* Unk0x004cba90();        // handlers_and_factories.cpp

inline CUnkWorld* World()
{
    return g_unk0x0065b5e8 ? g_unk0x0065b5e8 : Unk0x004cba90();
}

void Unk0x004d0260(bool p_busy);

// A time as whole steps and what is left.
struct CUnkSplitTime {
    CUnkSplitTime(float p_time)
    {
        m_whole = static_cast<float>(static_cast<int>(p_time));
        m_rest = p_time - m_whole;
    }

    float m_whole; // 0x00
    float m_rest;  // 0x04
};

class CUnkSteppedWorld {
public:
    void Unk0x00458cc0(float p_time);
    void Unk0x00458c80(CUnkSplitTime p_time);
};

class CUnkHandleQueue {
public:
    void Unk0x004d1250(); // leaf_methods_three.cpp
};

class CUnkPhysicsClock {
public:
    void Unk0x004d13e0(float p_time);

    char m_unk0x00[0x14];
    CUnkSteppedWorld* m_world; // 0x14
    char m_unk0x18[0x84 - 0x18];
    float m_time; // 0x84
    float m_step; // 0x88
    bool m_busy;  // 0x8c
    char m_unk0x8d[0x98 - 0x8d];
    int m_steps; // 0x98
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004d0260
void Unk0x004d0260(bool p_busy)
{
}

// LIBRARY: KNIGHTRIDER 0x00458c80
// CUnkSteppedWorld::Unk0x00458c80

void CUnkSteppedWorld::Unk0x00458c80(CUnkSplitTime p_time)
{
}

// LIBRARY: KNIGHTRIDER 0x00458cc0
// CUnkSteppedWorld::Unk0x00458cc0

void CUnkSteppedWorld::Unk0x00458cc0(float p_time)
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x004d13e0
void CUnkPhysicsClock::Unk0x004d13e0(float p_time)
{
    m_busy = true;
    if (++m_steps == 0) {
        m_steps = 1;
    }
    Unk0x004d0260(true);
    m_step = p_time;
    m_time += p_time;
    if (World()->m_free) {
        m_world->Unk0x00458cc0(p_time);
    }
    else {
        m_world->Unk0x00458c80(m_time);
    }
    Unk0x004d0260(false);
    m_busy = false;
    reinterpret_cast<CUnkHandleQueue*>(this)->Unk0x004d1250();
}

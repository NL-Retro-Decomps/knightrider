// Ending a lap: its time and its split times are kept, and the fastest lap is looked up again. All names are ours.

#include "davi_array.h"

struct IniEntry;
struct IniSection;

// Declared whole, so that their functions stay calls to the copies the linker kept.
template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const;
};

template <>
class DaviArray<IniEntry*> {
public:
    void Reserve(int p_capacity);
};

class CUnkValueRow {
public:
    int m_unk0x00[3];
};

template <>
class DaviArray<CUnkValueRow> {
public:
    void Reserve(int p_capacity);
};


class CUnkWordsCopy {
public:
    CUnkWordsCopy(const CUnkWordsCopy& p_other); // leaf_methods_three.cpp

    int m_words[3];
};

class CLeaf0x00490320 {
public:
    int Unk0x00490320(int p_needed); // leaf_getters_100b.cpp: the next capacity of a row
};

struct CUnkTimeRow {
    int Count() const { return m_count; }
    float* m_items;
    int m_count;
    int m_capacity;

    void Add(float p_time)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<IniEntry*>*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        new (m_items + m_count) float(p_time);
        m_count++;
    }
};

struct CUnkSplitRow {
    CUnkWordsCopy* m_items;
    int m_count;
    int m_capacity;

    void Add(const CUnkWordsCopy& p_splits)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<CUnkValueRow>*>(this)->Reserve(
                reinterpret_cast<CLeaf0x00490320*>(this)->Unk0x00490320(m_count + 1));
        }
        new (m_items + m_count) CUnkWordsCopy(p_splits);
        m_count++;
    }
};

class CUnkOneBased {
public:
    void Unk0x005095f0();        // tiny_methods2.cpp
    bool Unk0x00509610() const;  // tiny_methods2.cpp
};

class CLeaf0x005095c0 {
public:
    float Unk0x005095c0(float* p_time); // leaf_getters_100b.cpp
};

class CUnkLapTimer {
public:
    void Unk0x00509180(float p_time);
    void Unk0x005094e0(float* p_time);

    int m_unk0x00;
    CUnkSplitRow m_laps;        // 0x04
    DaviArray<float> m_current; // 0x10
    CUnkTimeRow m_times;        // 0x1c
    int m_unk0x28;
    int m_fastest;              // 0x2c
    char m_unk0x30[0x44 - 0x30];
    int m_lapsToDrive; // 0x44
    char m_unk0x48[0x5c - 0x48];
    float m_start;     // 0x5c
    char m_unk0x60[0x6c - 0x60];
    bool m_finished;   // 0x6c
    char m_unk0x6d[0x80 - 0x6d];
    int m_lap;         // 0x80
    int m_state;       // 0x84
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x00509180
void CUnkLapTimer::Unk0x00509180(float p_time)
{
    if (m_times.m_count == m_lap) {
        m_times.Add(p_time);
        m_laps.Add(*reinterpret_cast<CUnkWordsCopy*>(&m_current));
        m_current.Clear(true);
        float fastest = -1.0f;
        for (int i = 0; i < m_times.Count(); i++) {
            if (fastest == -1.0f) {
                fastest = m_times.m_items[i];
                m_fastest = i;
            }
            else if (fastest > m_times.m_items[i]) {
                fastest = m_times.m_items[i];
                m_fastest = i;
            }
        }
    }
}

#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x005094e0
void CUnkLapTimer::Unk0x005094e0(float* p_time)
{
    if (m_lap == -1) {
        m_lap = 0;
    }
    if (m_state == 1) {
        reinterpret_cast<CUnkOneBased*>(this)->Unk0x005095f0();
    }
    else if (reinterpret_cast<CUnkOneBased*>(this)->Unk0x00509610()) {
        Unk0x00509180(*p_time - m_start);
        if (++m_lap == m_lapsToDrive) {
            m_finished = true;
            *reinterpret_cast<float*>(&m_unk0x28) = reinterpret_cast<CLeaf0x005095c0*>(this)->Unk0x005095c0(p_time);
        }
        reinterpret_cast<CUnkOneBased*>(this)->Unk0x005095f0();
    }
    m_state = 0;
}

// Counting how often a number came up. The names are ours.

#include "davi_array.h"

class CUnk0x0051e0a0 {
public:
    CUnk0x0051e0a0(const char* p_name, void* p_unk0x04); // name_links.cpp

    int m_number; // 0x00
    int m_times;  // 0x04
};

struct CUnkNumbered;

// As the general one, with the growth of the callers that add one.
template <>
inline int DaviArray<CUnk0x0051e0a0*>::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (extra < m_count ? m_count : extra);
    if (capacity > 0x1fffffff) {
        capacity = 0x1fffffff;
    }
    return capacity;
}

class CUnkNumberedList {
public:
    CUnkNumbered* Unk0x0051e210(int p_number); // leaf_methods_three.cpp
    void Unk0x0051e2a0(int p_number);

    char m_unk0x00[0x10];
    float m_most;                       // 0x10
    DaviArray<CUnk0x0051e0a0*> m_items; // 0x14
};

// FUNCTION: KNIGHTRIDER 0x0051e2a0
void CUnkNumberedList::Unk0x0051e2a0(int p_number)
{
    CUnk0x0051e0a0* item = reinterpret_cast<CUnk0x0051e0a0*>(Unk0x0051e210(p_number));
    if (item) {
        if (item->m_times < m_most) {
            item->m_times++;
        }
    }
    else {
        m_items.Add(new CUnk0x0051e0a0(reinterpret_cast<const char*>(p_number), reinterpret_cast<void*>(1)));
    }
}

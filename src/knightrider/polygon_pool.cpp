// Taking a polygon from the pool, which grows when all are in use. CDaviNiPolygon and DaviMemory are the game's names,
// the others are ours.

#include "davi_memory.h"

class CDaviMenuAnimationRef;

// 0x0060a2f0: the copy of CopyItems for pointers, annotated in davi_menu_animation.cpp.
CDaviMenuAnimationRef** CopyPointers(
    CDaviMenuAnimationRef** p_from, CDaviMenuAnimationRef** p_end, CDaviMenuAnimationRef** p_to);

inline void** AllocatePooled(int& p_capacity)
{
    int size = p_capacity * sizeof(void*);
    int given;
    void** items = (void**) DaviMemory::Get()->Allocate(size, &given);
    if (items && given != size) {
        p_capacity = (unsigned int) given / sizeof(void*);
    }
    return items;
}

inline void GiveBack(void** p_items, int p_count)
{
    DaviMemory::Get()->Free(p_items, p_count * sizeof(void*));
}

struct CUnkPooledRow {
    __forceinline void Append(void* const& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = NextCapacity(m_count + 1);
            void** items = AllocatePooled(capacity);
            CopyPointers(
                reinterpret_cast<CDaviMenuAnimationRef**>(m_items),
                reinterpret_cast<CDaviMenuAnimationRef**>(m_items + m_count),
                reinterpret_cast<CDaviMenuAnimationRef**>(items));
            GiveBack(m_items, m_capacity);
            m_items = items;
            m_capacity = capacity;
        }
        void** end = m_items + m_count;
        if (end) {
            *end = p_item;
        }
        m_count++;
    }

    int NextCapacity(int p_needed) const
    {
        int extra = p_needed - m_count;
        int capacity = m_count + (m_count > extra ? m_count : extra);
        if (capacity > 0x1fffffff) {
            capacity = 0x1fffffff;
        }
        return capacity;
    }

    void** m_items; // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

// static_row_675738.cpp
class CUnkPooledStatics {
public:
    static CUnkPooledRow s_row;
};

class CDaviNiPolygon {
public:
    CDaviNiPolygon();
    virtual ~CDaviNiPolygon();

    char m_unk0x04[0x20 - 0x04];
};

class CUnkPoolSource;

class CUnkPooledCopy {
public:
    static CUnkPoolSource* Unk0x00602c00();
};

extern int g_unk0x00675748; // leaf_getters_50.cpp

// Set while a new one is made.
// GLOBAL: KNIGHTRIDER 0x0067574c
bool g_unk0x0067574c;

// FUNCTION: KNIGHTRIDER 0x00602c00
CUnkPoolSource* CUnkPooledCopy::Unk0x00602c00()
{
    if ((unsigned int) g_unk0x00675748 >= (unsigned int) CUnkPooledStatics::s_row.m_count) {
        g_unk0x0067574c = true;
        CUnkPooledStatics::s_row.Append(new CDaviNiPolygon);
        g_unk0x0067574c = false;
    }
    void* polygon = CUnkPooledStatics::s_row.m_items[g_unk0x00675748];
    g_unk0x00675748++;
    return reinterpret_cast<CUnkPoolSource*>(polygon);
}

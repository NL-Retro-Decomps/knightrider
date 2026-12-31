// Taking a shadow map: the first free one of the row, else a new one that is added to it. The names are ours.

#include "davi_memory.h"

inline void* operator new(unsigned int, void* p_where)
{
    return p_where;
}

class CUnkVoice;

// A shadow map of the size given, for an object and a light. LIKELY CDaviNiRealDynamicShadowMap.
class CUnkTakenShadowMap {
public:
    CUnkTakenShadowMap(int p_width, int p_height, void* p_object, void* p_light); // 0x00603cc0

    int m_unk0x00;
    int m_unk0x04;
    int m_inUse; // 0x08
    char m_unk0x0c[0xf0 - 0x0c];
};

// A row that takes its memory from the game's own allocator.
class CUnkShadowMapRow {
public:
    void Add(CUnkTakenShadowMap* const& p_map)
    {
        if (m_count + 1 > m_capacity) {
            Reserve(NextCapacity(m_count + 1));
        }
        new (m_items + m_count) CUnkTakenShadowMap*(p_map);
        m_count++;
    }

    int Count() const { return m_count; }
    CUnkTakenShadowMap* operator[](int p_index) const { return m_items[p_index]; }

private:
    int NextCapacity(int p_needed) const
    {
        int extra = p_needed - m_count;
        int capacity = m_count + (m_count > extra ? m_count : extra);
        if (capacity > 0x1fffffff) {
            capacity = 0x1fffffff;
        }
        return capacity;
    }

    static CUnkTakenShadowMap** Allocate(int& p_capacity)
    {
        int size = p_capacity * sizeof(CUnkTakenShadowMap*);
        int given;
        CUnkTakenShadowMap** items = (CUnkTakenShadowMap**) DaviMemory::Get()->Allocate(size, &given);
        if (items && given != size) {
            p_capacity = (unsigned int) given / sizeof(CUnkTakenShadowMap*);
        }
        return items;
    }

    static void GiveBack(CUnkTakenShadowMap** p_items, int p_capacity)
    {
        DaviMemory::Get()->Free(p_items, p_capacity * sizeof(CUnkTakenShadowMap*));
    }

    static void Copy(CUnkTakenShadowMap** p_from, CUnkTakenShadowMap** p_end, CUnkTakenShadowMap** p_to)
    {
        for (; p_from != p_end; p_from++, p_to++) {
            new (p_to) CUnkTakenShadowMap*(*p_from);
        }
    }

    void Reserve(int p_capacity)
    {
        CUnkTakenShadowMap** items = Allocate(p_capacity);
        Copy(m_items, m_items + m_count, items);
        GiveBack(m_items, m_capacity);
        m_items = items;
        m_capacity = p_capacity;
    }

    CUnkTakenShadowMap** m_items; // 0x00
    int m_count;                  // 0x04
    int m_capacity;               // 0x08
};

// The keeper of the shadows. The name is that of its caller in two_voice_starting.cpp.
class CUnkVoiceMaker {
public:
    CUnkVoice* Unk0x00605c80(void* p_object, void* p_light);

    char m_unk0x00[0x4c];
    CUnkShadowMapRow m_maps; // 0x4c
};

// FUNCTION: KNIGHTRIDER 0x00605c80
CUnkVoice* CUnkVoiceMaker::Unk0x00605c80(void* p_object, void* p_light)
{
    for (int i = 0; i < m_maps.Count(); i++) {
        if (m_maps[i] && !m_maps[i]->m_inUse) {
            return reinterpret_cast<CUnkVoice*>(m_maps[i]);
        }
    }
    CUnkTakenShadowMap* map = new CUnkTakenShadowMap(128, 128, p_object, p_light);
    if (map) {
        m_maps.Add(map);
    }
    return reinterpret_cast<CUnkVoice*>(map);
}

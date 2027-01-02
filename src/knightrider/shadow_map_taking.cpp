// Taking a shadow map: the first free one of the row, else a new one that is added to it. The names are ours,
// except CDaviNiRealDynamicShadowMap and CDaviObjectWithRefProp, which are the game's (from its RTTI).

#include "davi_memory.h"

inline void* operator new(unsigned int, void* p_where)
{
    return p_where;
}

class CUnkVoice;
class CUnkPixelTexture;
class CDaviObjectWithRefProp;

// A shadow map of the size given, drawn with a renderer, for an object.
class CDaviNiRealDynamicShadowMap {
public:
    CDaviNiRealDynamicShadowMap(int p_width, int p_height, CUnkPixelTexture* p_renderer,
        CDaviObjectWithRefProp* p_object); // shadow_map_construction.cpp

    int m_unk0x00;
    int m_unk0x04;
    int m_inUse; // 0x08
    char m_unk0x0c[0xf0 - 0x0c];
};

// A row that takes its memory from the game's own allocator.
class CUnkShadowMapRow {
public:
    void Add(CDaviNiRealDynamicShadowMap* const& p_map)
    {
        if (m_count + 1 > m_capacity) {
            Reserve(NextCapacity(m_count + 1));
        }
        new (m_items + m_count) CDaviNiRealDynamicShadowMap*(p_map);
        m_count++;
    }

    int Count() const { return m_count; }
    CDaviNiRealDynamicShadowMap* operator[](int p_index) const { return m_items[p_index]; }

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

    static CDaviNiRealDynamicShadowMap** Allocate(int& p_capacity)
    {
        int size = p_capacity * sizeof(CDaviNiRealDynamicShadowMap*);
        int given;
        CDaviNiRealDynamicShadowMap** items = (CDaviNiRealDynamicShadowMap**) DaviMemory::Get()->Allocate(size, &given);
        if (items && given != size) {
            p_capacity = (unsigned int) given / sizeof(CDaviNiRealDynamicShadowMap*);
        }
        return items;
    }

    static void GiveBack(CDaviNiRealDynamicShadowMap** p_items, int p_capacity)
    {
        DaviMemory::Get()->Free(p_items, p_capacity * sizeof(CDaviNiRealDynamicShadowMap*));
    }

    static void Copy(CDaviNiRealDynamicShadowMap** p_from, CDaviNiRealDynamicShadowMap** p_end, CDaviNiRealDynamicShadowMap** p_to)
    {
        for (; p_from != p_end; p_from++, p_to++) {
            new (p_to) CDaviNiRealDynamicShadowMap*(*p_from);
        }
    }

    void Reserve(int p_capacity)
    {
        CDaviNiRealDynamicShadowMap** items = Allocate(p_capacity);
        Copy(m_items, m_items + m_count, items);
        GiveBack(m_items, m_capacity);
        m_items = items;
        m_capacity = p_capacity;
    }

    CDaviNiRealDynamicShadowMap** m_items; // 0x00
    int m_count;                  // 0x04
    int m_capacity;               // 0x08
};

// The keeper of the shadows. The name is that of its caller in two_voice_starting.cpp.
class CUnkVoiceMaker {
public:
    CUnkVoice* Unk0x00605c80(void* p_renderer, void* p_object);

    char m_unk0x00[0x4c];
    CUnkShadowMapRow m_maps; // 0x4c
};

// FUNCTION: KNIGHTRIDER 0x00605c80
CUnkVoice* CUnkVoiceMaker::Unk0x00605c80(void* p_renderer, void* p_object)
{
    for (int i = 0; i < m_maps.Count(); i++) {
        if (m_maps[i] && !m_maps[i]->m_inUse) {
            return reinterpret_cast<CUnkVoice*>(m_maps[i]);
        }
    }
    CDaviNiRealDynamicShadowMap* map = new CDaviNiRealDynamicShadowMap(128, 128,
        static_cast<CUnkPixelTexture*>(p_renderer), static_cast<CDaviObjectWithRefProp*>(p_object));
    if (map) {
        m_maps.Add(map);
    }
    return reinterpret_cast<CUnkVoice*>(map);
}

// Puts the colour jitter of an effect back to one pair of colours. All names are ours (effect_color_jitter_settings.cpp).

#include "davi_array.h"

struct CUnkQuad;
CUnkQuad* Unk0x004fb660(const CUnkQuad* p_first, const CUnkQuad* p_last, CUnkQuad* p_to); // small_vectors.cpp: copies

struct CUnkJitterColour {
    CUnkJitterColour(float p_r, float p_g, float p_b, float p_a) : r(p_r), g(p_g), b(p_b), a(p_a) {}

    float r;
    float g;
    float b;
    float a;
};

// As DaviArray, with the making of room in place.
struct CUnkJitterRow : DaviArray<CUnkJitterColour> {
    void Add(const CUnkJitterColour& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (m_count > 1 ? m_count : 1);
            if (capacity > 0x7ffffff) {
                capacity = 0x7ffffff;
            }
            CUnkJitterColour* items = (CUnkJitterColour*) operator new(capacity * sizeof(CUnkJitterColour));
            Unk0x004fb660(reinterpret_cast<const CUnkQuad*>(m_items), reinterpret_cast<const CUnkQuad*>(m_items + m_count),
                reinterpret_cast<CUnkQuad*>(items));
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CUnkJitterColour(p_item);
        m_count++;
    }
};

class CUnk0x004ee8e0 {
public:
    void Unk0x004ee740();

    char m_unk0x00[0x14];
    CUnkJitterRow m_first;  // 0x14
    CUnkJitterRow m_second; // 0x20
};

// FUNCTION: KNIGHTRIDER 0x004ee740
void CUnk0x004ee8e0::Unk0x004ee740()
{
    m_second.Clear(true);
    m_second.Add(CUnkJitterColour(1.0f, 1.0f, 1.0f, 0.0f));
    m_first.Clear(true);
    m_first.Add(CUnkJitterColour(1.0f, 1.0f, 1.0f, 1.0f));
}

// Copying rows of ten bytes. The names are ours.

#include "davi_array.h"

#pragma pack(push, 2)
struct CUnkTenBytes {
    int m_unk0x00;
    int m_unk0x04;
    short m_unk0x08;
};
#pragma pack(pop)

// As the general one, with the growth of the callers that add one.
template <>
inline int DaviArray<CUnkTenBytes>::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (extra < m_count ? m_count : extra);
    if (capacity > 0x0ccccccc) {
        capacity = 0x0ccccccc;
    }
    return capacity;
}

struct CUnkTenSource {
    char m_unk0x00[8];
    CUnkTenBytes* m_items; // 0x08
    int m_count;           // 0x0c
};

struct CUnkTenTarget {
    char m_unk0x00[8];
    DaviArray<CUnkTenBytes> m_rows; // 0x08
};

class CUnkTenCopy {
public:
    void Unk0x004ac250();

    CUnkTenSource* m_from; // 0x00
    CUnkTenTarget* m_to;   // 0x04
};

// FUNCTION: KNIGHTRIDER 0x004ac250
void CUnkTenCopy::Unk0x004ac250()
{
    for (int i = 0; i < m_from->m_count; i++) {
        m_to->m_rows.Add(m_from->m_items[i]);
    }
}

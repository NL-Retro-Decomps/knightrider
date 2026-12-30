// Taking over a row of texts. The names are ours.

#include "davi_array.h"
#include "davi_string.h"

// The growth is written here as the original has it in place.
template <>
inline int DaviArray<DaviString>::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (m_count > extra ? m_count : extra);
    if (capacity > 0x1fffffff) {
        capacity = 0x1fffffff;
    }
    return capacity;
}

class CUnkTextPicker {
public:
    void Unk0x00420f50(const DaviArray<DaviString>& p_texts);

    char m_unk0x00[0x98];
    DaviArray<DaviString> m_texts; // 0x98
    int m_chosen;                  // 0xa4
};

// FUNCTION: KNIGHTRIDER 0x00420f50
void CUnkTextPicker::Unk0x00420f50(const DaviArray<DaviString>& p_texts)
{
    if (p_texts.Count() <= 0) {
        m_chosen = -1;
    }
    m_texts.Clear(true);
    for (int i = 0; i < p_texts.Count(); i++) {
        m_texts.Add(p_texts[i]);
    }
}

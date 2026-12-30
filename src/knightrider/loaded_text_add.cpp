// A text that was loaded is added to the loader's row. The names are ours.

#include "davi_array.h"
#include "loaded_text.h"

template <>
inline int DaviArray<CUnkLoadedText>::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (m_count > extra ? m_count : extra);
    if (capacity > 0xfffffff) {
        capacity = 0xfffffff;
    }
    return capacity;
}

struct CUnkEmptyRow;

class CUnkLazyRow {
public:
    CUnkEmptyRow* Unk0x004d1ef0(); // leaf_methods_three.cpp: the row, made at its first use
};

class CUnkTextLoader {
public:
    void Unk0x004d1f40(CUnkLoadedText* p_text);
};

// The copy of a text, which the growth of the row calls.
// SYNTHETIC: KNIGHTRIDER 0x004d2680
// CUnkLoadedText::CUnkLoadedText

// FUNCTION: KNIGHTRIDER 0x004d1f40
void CUnkTextLoader::Unk0x004d1f40(CUnkLoadedText* p_text)
{
    reinterpret_cast<DaviArray<CUnkLoadedText>*>(reinterpret_cast<CUnkLazyRow*>(this)->Unk0x004d1ef0())->Add(
        *p_text);
}

// Breaking a text into lines that fit a width. The names are ours.

#include "davi_array.h"
#include "davi_string.h"

// Written so that the growth compares the count with one, as the original does.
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

// A DaviArray, with its growth in place.
class CUnkLines : public DaviArray<DaviString> {
public:
    void Append(const DaviString& p_item)
    {
        if (m_count + 1 > m_capacity) {
            Grow(NextCapacity(m_count + 1));
        }
        new (m_items + m_count) DaviString(p_item);
        m_count++;
    }
    void Grow(int p_capacity)
    {
        DaviString* items = (DaviString*) operator new(p_capacity * sizeof(DaviString));
        DaviString* to = items;
        DaviString* end = m_items + m_count;
        for (DaviString* from = m_items; from != end; from++) {
            new (to) DaviString(*from);
            DestroyItem(from);
            to++;
        }
        operator delete(m_items);
        m_items = items;
        m_capacity = p_capacity;
    }
};

struct CUnkTextData;

class CUnkTextMeasurer {
public:
    float Unk0x00401450(CUnkTextData** p_text); // leaf_methods_three.cpp
    float Width(DaviString& p_text) { return Unk0x00401450(reinterpret_cast<CUnkTextData**>(&p_text)); }
    unsigned int Unk0x004014c0(unsigned int p_start);
    bool Unk0x004015a0();

    DaviString m_text; // 0x00
    CUnkLines m_lines; // 0x04
    void* m_font;                  // 0x10
    float m_limit; // 0x14
};

// Where the line that starts at p_start has to be broken to fit the width.
// FUNCTION: KNIGHTRIDER 0x004014c0
unsigned int CUnkTextMeasurer::Unk0x004014c0(unsigned int p_start)
{
    unsigned int fits = 0;
    unsigned int i;
    for (i = p_start; i < m_text.Length(); i++) {
        if (m_text.Text()[i] == ' ') {
            DaviString part = m_text.Mid(p_start, i - p_start);
            if (Width(part) < m_limit) {
                fits = i;
            }
            else {
                if (!fits) {
                    fits = i;
                }
                return fits;
            }
        }
    }
    DaviString rest = m_text.Mid(p_start, i - p_start);
    if (!(Width(rest) < m_limit) && fits) {
        return fits;
    }
    return m_text.Length();
}

// At this depth the end of a moved line stays a call of the deleting destructor, as in the original; found by trying.
#pragma inline_depth(3)

// Divides the text into lines that fit the width. The space at the end of a line is left out.
// FUNCTION: KNIGHTRIDER 0x004015a0
bool CUnkTextMeasurer::Unk0x004015a0()
{
    if (!m_font) {
        return false;
    }
    if (!(m_limit > 0.0f)) {
        return false;
    }
    if (m_text.Length() <= 0) {
        return false;
    }
    m_lines.Clear(true);
    unsigned int start = 0;
    DaviString line;
    do {
        unsigned int end = Unk0x004014c0(start);
        line = m_text.Mid(start, end - start);
        m_lines.Append(line);
        start = end + 1;
    } while (start < m_text.Length());
    return true;
}

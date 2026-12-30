// Saying a line that is due. The names are ours.

#include "davi_array.h"
#include "davi_string.h"

// As the general one, with the growth of the callers that add one.
template <>
inline int DaviArray<DaviString>::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (extra < m_count ? m_count : extra);
    if (capacity > 0x1fffffff) {
        capacity = 0x1fffffff;
    }
    return capacity;
}

struct CUnkDueLine {
    int m_until;       // 0x00
    DaviString m_text; // 0x04
};

class CUnkDueLines {
public:
    void Unk0x004355b0();

    char m_unk0x00[8];
    DaviArray<DaviString> m_said; // 0x08
    char m_unk0x14[0x24 - 0x14];
    int m_now; // 0x24
    char m_unk0x28[4];
    CUnkDueLine* m_lines; // 0x2c
    int m_count;          // 0x30
};

// FUNCTION: KNIGHTRIDER 0x004355b0
void CUnkDueLines::Unk0x004355b0()
{
    int now = ++m_now;
    for (int i = 0; i < m_count; i++) {
        if (m_lines[i].m_until == -1 || now <= m_lines[i].m_until) {
            m_said.Add(m_lines[i].m_text);
            return;
        }
    }
}

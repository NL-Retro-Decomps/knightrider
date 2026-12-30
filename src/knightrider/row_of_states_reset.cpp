// A row of states is emptied and gets its first one again. The class is not known; the names are ours.

#include "davi_array.h"

struct CUnkRowState {
    CUnkRowState()
        : m_unk0x00(0), m_unk0x04(1.0f), m_unk0x08(1.0f), m_unk0x0c(1.0f), m_unk0x10(0), m_unk0x14(0),
          m_unk0x18(1.0f), m_unk0x1c(0)
    {
    }

    int m_unk0x00;
    float m_unk0x04;
    float m_unk0x08;
    float m_unk0x0c;
    float m_unk0x10;
    float m_unk0x14;
    float m_unk0x18;
    int m_unk0x1c;
};

// The growth is written here as the original has it in place.
template <>
inline int DaviArray<CUnkRowState>::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (m_count > extra ? m_count : extra);
    if (capacity > 0x3ffffff) {
        capacity = 0x3ffffff;
    }
    return capacity;
}

class CUnk0x004f99e0 {
public:
    void Unk0x004f98e0();

    char m_unk0x00[0x14];
    DaviArray<CUnkRowState> m_states; // 0x14
};

// FUNCTION: KNIGHTRIDER 0x004f98e0
void CUnk0x004f99e0::Unk0x004f98e0()
{
    m_states.Clear(true);
    m_states.Add(CUnkRowState());
}

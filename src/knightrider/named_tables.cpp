// A name with two rows of numbers, emptied when it is given a new owner. The names are ours.

#include "davi_array.h"
#include "davi_string.h"

#pragma auto_inline(off)

class CUnkNamedTables {
public:
    CUnkNamedTables(int p_owner);

    void Reset(int p_owner)
    {
        m_owner = p_owner;
        m_name = "";
        m_first.Clear(false);
        m_second.Clear(false);
        m_dirty = false;
    }
    void Unk0x004c52e0(int p_owner);

    int m_owner;            // 0x00
    DaviString m_name;      // 0x04
    DaviArray<int> m_first; // 0x08
    DaviArray<int> m_second; // 0x14
    bool m_dirty;           // 0x20
};

// FUNCTION: KNIGHTRIDER 0x004c52e0
void CUnkNamedTables::Unk0x004c52e0(int p_owner)
{
    Reset(p_owner);
}

// FUNCTION: KNIGHTRIDER 0x004c5280
CUnkNamedTables::CUnkNamedTables(int p_owner)
{
    Reset(p_owner);
}

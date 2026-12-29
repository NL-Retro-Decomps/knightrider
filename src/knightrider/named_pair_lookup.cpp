// Finding the entry with two names. The names are ours.

#include "davi_string.h"

struct CUnkFoundValue {
    DaviString First() const { return m_first; }
    DaviString Second() const { return m_second; }

    bool Has(const DaviString& p_first, const DaviString& p_second) const
    {
        return First() == p_first && Second() == p_second;
    }

    char m_unk0x00[8];
    DaviString m_first;  // 0x08
    DaviString m_second; // 0x0c
};

// The class name and the parameter types are those of level_node_and_log_methods.cpp, which calls this.
class CUnkValueTable {
public:
    CUnkFoundValue* Unk0x004c4fd0(int p_first, int p_second);

    int m_unk0x00;
    CUnkFoundValue** m_items; // 0x04
    int m_count;             // 0x08
};

// FUNCTION: KNIGHTRIDER 0x004c4fd0
CUnkFoundValue* CUnkValueTable::Unk0x004c4fd0(int p_first, int p_second)
{
    for (int i = 0; i < m_count; i++) {
        CUnkFoundValue* pair = m_items[i];
        if (pair && pair->Has(*reinterpret_cast<const DaviString*>(p_first), *reinterpret_cast<const DaviString*>(p_second))) {
            return pair;
        }
    }
    return 0;
}

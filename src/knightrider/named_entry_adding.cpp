// A named entry is added to a row, unless the row holds the name already. The names are ours.

#include <string.h>

void* Unk0x004de610(void* p_block, unsigned int p_size); // default_allocator_calls.cpp

inline void* operator new(unsigned int, void* p_where)
{
    return p_where;
}

struct CUnkNamedTriple {

    char* m_name;   // 0x00
    void* m_first;  // 0x04
    void* m_second; // 0x08
};

class CUnkTripleRow {
public:
    bool Unk0x00481820(const char* p_name, void* p_first, void* p_second);

    void Grow(int p_needed)
    {
        if (m_capacity < p_needed) {
            int capacity = p_needed + p_needed / 8 + 5;
            if (capacity != m_capacity) {
                if (capacity < m_count) {
                    m_count = capacity;
                }
                m_items = static_cast<CUnkNamedTriple*>(Unk0x004de610(m_items, capacity * sizeof(CUnkNamedTriple)));
                m_capacity = capacity;
            }
        }
    }

    int m_unk0x00;           // 0x00
    CUnkNamedTriple* m_items; // 0x04
    int m_count;             // 0x08
    int m_capacity;          // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x00481820
bool CUnkTripleRow::Unk0x00481820(const char* p_name, void* p_first, void* p_second)
{
    int count = m_count;
    for (int i = 0; i < count; i++) {
        if (!_strcmpi(m_items[i].m_name, p_name)) {
            return false;
        }
    }
    CUnkNamedTriple entry;
    entry.m_name = static_cast<char*>(operator new(strlen(p_name) + 1));
    strcpy(entry.m_name, p_name);
    entry.m_first = p_first;
    entry.m_second = p_second;
    Grow(m_count + 1);
    new (m_items + m_count) CUnkNamedTriple(entry);
    m_count++;
    return true;
}

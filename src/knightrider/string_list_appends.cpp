// Adding to a list of strings. The names are ours.

#include <new.h>

#include "davi_string.h"

class CUnkStringList {
public:
    void Unk0x0043b160(const DaviString& p_item);

    DaviString* m_items; // 0x00
    int m_count;         // 0x04
    int m_capacity;      // 0x08
};

// FUNCTION: KNIGHTRIDER 0x0043b160
void CUnkStringList::Unk0x0043b160(const DaviString& p_item)
{
    if (m_count + 1 > m_capacity) {
        int extra = 1;
        int capacity = m_count + (m_count > extra ? m_count : extra);
        if (capacity > 0x1fffffff) {
            capacity = 0x1fffffff;
        }
        DaviString* items = (DaviString*) operator new(capacity * sizeof(DaviString));
        DaviString* target = items;
        DaviString* end = m_items + m_count;
        for (DaviString* source = m_items; source != end; source++, target++) {
            new (target) DaviString(*source);
            source->~DaviString();
        }
        operator delete(m_items);
        m_items = items;
        m_capacity = capacity;
    }
    new (m_items + m_count) DaviString(p_item);
    m_count++;
}

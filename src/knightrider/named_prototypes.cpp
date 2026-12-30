// Making a copy of the prototype of a name and keeping it. The names are ours.

#include <string.h>

#include "davi_array.h"
#include "davi_string.h"

class CUnkPrototype {
public:
    virtual void Unk0x00();
    virtual CUnkPrototype* Make(void* p_arguments); // vtable+0x04

    DaviString m_name; // 0x04
};

// Grows like the other lists here: the choice between the count and one is written as one expression.
struct CUnkPrototypeRow {
    __forceinline void Add(CUnkPrototype* const& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CUnkPrototype** items = (CUnkPrototype**) operator new(capacity * sizeof(CUnkPrototype*));
            CopyItems(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CUnkPrototype*(p_item);
        m_count++;
    }

    CUnkPrototype** m_items; // 0x00
    int m_count;             // 0x04
    int m_capacity;          // 0x08
};

class CUnkPrototypeSet {
public:
    CUnkPrototype* Unk0x004cad90(const DaviString& p_name, void* p_arguments);

    CUnkPrototype** m_prototypes; // 0x00
    int m_count;                  // 0x04
    int m_unk0x08;
    CUnkPrototypeRow m_made; // 0x0c
};

// Does not match yet: the original tests the count at the top of every turn.
// FUNCTION: KNIGHTRIDER 0x004cad90
CUnkPrototype* CUnkPrototypeSet::Unk0x004cad90(const DaviString& p_name, void* p_arguments)
{
    int difference = 1;
    int i = 0;
    while (difference && i < m_count) {
        difference = _strcmpi(m_prototypes[i]->m_name.Text(), p_name.Text());
        i++;
    }
    if (difference) {
        return 0;
    }
    CUnkPrototype* made = m_prototypes[i - 1]->Make(p_arguments);
    m_made.Add(made);
    return made;
}

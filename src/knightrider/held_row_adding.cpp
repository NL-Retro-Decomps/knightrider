// Adding to a row of counted objects that each have a row of pairs. The names are ours.

#include "davi_array.h"
#include "davi_rc.h"

struct CUnkTwoWords {
    int m_first;
    int m_second;
};

class CUnkTwoWordRow {
public:
    CUnkTwoWordRow(const CUnkTwoWordRow& p_other) : m_items(0), m_count(0), m_capacity(0)
    {
        int count = p_other.m_count;
        if (count) {
            m_items = (CUnkTwoWords*) operator new(count * sizeof(CUnkTwoWords));
            m_capacity = count;
            CopyItems(p_other.m_items, p_other.m_items + p_other.m_count, m_items);
            m_count = p_other.m_count;
        }
    }
    CUnkTwoWords* m_items;
    int m_count;
    int m_capacity;
};

struct CUnkNothing {};

class CUnkHeldPointer : public CUnkNothing {
public:
    CUnkHeldPointer(const CUnkHeldPointer& p_other) : CUnkNothing(p_other), m_pointer(p_other.m_pointer)
    {
        if (m_pointer) {
            m_pointer->AddRef();
        }
    }
    CDaviRC* m_pointer;
};

class CUnkListWithHandle {
public:
    ~CUnkListWithHandle();
};

class CUnkHeldRow {
public:
    CUnkHeldRow(const CUnkHeldRow& p_other);
    CUnkHeldPointer m_held;
    CUnkTwoWordRow m_row;
};

struct CUnkHeldRowCopy {
    CUnkHeldRowCopy(const CUnkHeldRow& p_other) : m_held(p_other.m_held), m_row(p_other.m_row) {}
    CUnkHeldPointer m_held;
    CUnkTwoWordRow m_row;
};

class CUnkHeldRows {
public:
    void Unk0x004b3c50(const CUnkHeldRow& p_item);
    int NextCapacity() const
    {
        int extra = 1;
        int capacity = m_count + (m_count > extra ? m_count : extra);
        if (capacity > 0x7ffffff) {
            capacity = 0x7ffffff;
        }
        return capacity;
    }
    CUnkHeldRow* m_items;
    int m_count;
    int m_capacity;
};

// FUNCTION: KNIGHTRIDER 0x004b3c50
void CUnkHeldRows::Unk0x004b3c50(const CUnkHeldRow& p_item)
{
    if (m_count + 1 > m_capacity) {
        int capacity = NextCapacity();
        CUnkHeldRow* items = (CUnkHeldRow*) operator new(capacity * sizeof(CUnkHeldRow));
        CUnkHeldRow* end = m_items + m_count;
        CUnkHeldRow* to = items;
        for (CUnkHeldRow* from = m_items; from != end; from++) {
            new (to) CUnkHeldRow(*from);
            reinterpret_cast<CUnkListWithHandle*>(from)->~CUnkListWithHandle();
            to++;
        }
        operator delete(m_items);
        m_items = items;
        m_capacity = capacity;
    }
    new (m_items + m_count) CUnkHeldRowCopy(p_item);
    m_count++;
}

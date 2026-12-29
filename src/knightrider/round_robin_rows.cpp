// Rows that are searched from where the last search ended, and two rows of plain pointers. The names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CUnkNumberedA : public CDaviRC {
public:
    int m_number; // 0x08
};

class CUnkNumberedB : public CDaviRC {
public:
    int m_unk0x08;
    int m_number; // 0x0c
};

template <class T>
class CUnkRoundRobin {
public:
    CDaviRCPtr<T> Find(int p_number)
    {
        for (int i = 0; i < m_count; i++) {
            if (m_position >= m_count) {
                m_position = 0;
            }
            if (m_items[m_position].Get()->m_number == p_number) {
                return m_items[m_position];
            }
            m_position++;
        }
        return CDaviRCPtr<T>();
    }

    CDaviRCPtr<T>* m_items; // 0x00
    int m_count;            // 0x04
    int m_capacity;         // 0x08
    int m_position;         // 0x0c
};

class CUnkRoundRobinOwner {
public:
    CDaviRCPtr<CUnkNumberedA> Unk0x004c68b0(int p_number);

    char m_unk0x00[0x1c];
    CUnkRoundRobin<CUnkNumberedA> m_unk0x1c; // 0x1c
};

// The other two have the same search over another element.
class CUnkRoundRobinOwnerB {
public:
    CDaviRCPtr<CUnkNumberedB> Unk0x004c6f40(int p_number);

    char m_unk0x00[0x1c];
    CUnkRoundRobin<CUnkNumberedB> m_unk0x1c; // 0x1c
};

class CUnkRoundRobinOwnerC {
public:
    CDaviRCPtr<CUnkNumberedB> Unk0x004c6fb0(int p_number);

    char m_unk0x00[0x2c];
    CUnkRoundRobin<CUnkNumberedB> m_unk0x2c; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x004c68b0
CDaviRCPtr<CUnkNumberedA> CUnkRoundRobinOwner::Unk0x004c68b0(int p_number)
{
    return m_unk0x1c.Find(p_number);
}

// FUNCTION: KNIGHTRIDER 0x004c6f40
CDaviRCPtr<CUnkNumberedB> CUnkRoundRobinOwnerB::Unk0x004c6f40(int p_number)
{
    return m_unk0x1c.Find(p_number);
}

// FUNCTION: KNIGHTRIDER 0x004c6fb0
CDaviRCPtr<CUnkNumberedB> CUnkRoundRobinOwnerC::Unk0x004c6fb0(int p_number)
{
    return m_unk0x2c.Find(p_number);
}

// A row of pointers that are not counted.
template <class T>
class CUnkPlainRow {
public:
    int NextCapacity(int p_needed) const
    {
        int extra = p_needed - m_count;
        int capacity = m_count + (m_count > extra ? m_count : extra);
        if (capacity > 0x1fffffff) {
            capacity = 0x1fffffff;
        }
        return capacity;
    }

    __forceinline void Add(T p_item)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = NextCapacity(m_count + 1);
            T* items = (T*) operator new(capacity * sizeof(T));
            CopyItems(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) T(p_item);
        m_count++;
    }

    T* m_items;     // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

class CUnkPlainItemA;
class CUnkPlainItemB;

class CUnkPlainRowOwnerA {
public:
    void Unk0x00439bd0(CUnkPlainItemA* p_item);

    char m_unk0x00[0x8];
    CUnkPlainRow<CUnkPlainItemA*> m_unk0x08; // 0x08
};

class CUnkPlainRowOwnerB {
public:
    void Unk0x00500470(CUnkPlainItemB* p_item);

    char m_unk0x00[0x44];
    CUnkPlainRow<CUnkPlainItemB*> m_unk0x44; // 0x44
};

// FUNCTION: KNIGHTRIDER 0x00439bd0
void CUnkPlainRowOwnerA::Unk0x00439bd0(CUnkPlainItemA* p_item)
{
    m_unk0x08.Add(p_item);
}

// FUNCTION: KNIGHTRIDER 0x00500470
void CUnkPlainRowOwnerB::Unk0x00500470(CUnkPlainItemB* p_item)
{
    m_unk0x44.Add(p_item);
}

class CDaviMenuControlField;

class CDaviMenuWindow {
public:
    void Unk0x004a5bf0(CDaviMenuControlField* p_field);

    char m_unk0x00[0x21c];
    CUnkPlainRow<CDaviMenuControlField*> m_unk0x21c; // 0x21c
};

// FUNCTION: KNIGHTRIDER 0x004a5bf0
void CDaviMenuWindow::Unk0x004a5bf0(CDaviMenuControlField* p_field)
{
    m_unk0x21c.Add(p_field);
}

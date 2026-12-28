// Two ways to take an item into a registry under a name that the registry may change. The names are ours.

#include "davi_array.h"
#include "davi_string.h"

class CUnkRegistry;

class CUnkRegistered {
public:
    char m_unk0x00[0x34];
    CUnkRegistry* m_registry; // 0x34
    bool m_flag;              // 0x38
    DaviString m_name;        // 0x3c
    char m_unk0x40[0x48 - 0x40];
    int m_value; // 0x48
};

// A row whose growing is put in place where it is used.
class CUnkRegisteredRow {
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

    __forceinline void Add(CUnkRegistered* const& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = NextCapacity(m_count + 1);
            CUnkRegistered** items = (CUnkRegistered**) operator new(capacity * sizeof(CUnkRegistered*));
            CopyItems(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CUnkRegistered*(p_item);
        m_count++;
    }

    CUnkRegistered** m_items; // 0x00
    int m_count;              // 0x04
    int m_capacity;           // 0x08
};

class CUnkRegistry {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10(DaviString& p_name);

    void Unk0x0051c130(int p_value, CUnkRegistered* p_item, const DaviString& p_name, bool p_flag);
    void Unk0x0051c210(int p_value, CUnkRegistered* p_item, const DaviString& p_name, bool p_flag);

    char m_unk0x04[0x18 - 0x04];
    CUnkRegisteredRow m_unk0x18; // 0x18
    CUnkRegisteredRow m_unk0x24; // 0x24
};

// FUNCTION: KNIGHTRIDER 0x0051c130
void CUnkRegistry::Unk0x0051c130(int p_value, CUnkRegistered* p_item, const DaviString& p_name, bool p_flag)
{
    DaviString name(p_name);
    Unk0x10(name);
    p_item->m_registry = this;
    p_item->m_name = name;
    p_item->m_flag = p_flag;
    p_item->m_value = p_value;
    m_unk0x18.Add(p_item);
}

// FUNCTION: KNIGHTRIDER 0x0051c210
void CUnkRegistry::Unk0x0051c210(int p_value, CUnkRegistered* p_item, const DaviString& p_name, bool p_flag)
{
    DaviString name(p_name);
    Unk0x10(name);
    p_item->m_registry = this;
    p_item->m_name = name;
    p_item->m_flag = p_flag;
    p_item->m_value = p_value;
    m_unk0x24.Add(p_item);
}

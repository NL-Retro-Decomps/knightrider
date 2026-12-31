// Adding to lists whose growth is put in place where it is used. The names are ours.

#include <new.h>

#include "davi_rc.h"
#include "davi_rc_ptr.h"

// One member, given by its constructor (0x004c5880, table_lookups.cpp).
class CUnk0x004c5880 {
public:
    CUnk0x004c5880(int p_value);

    int m_unk0x00;
};

// As DaviArray, with everything put in place.
template <class T>
struct CUnkGrownRow {
    __forceinline void Add(const T& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > (int) (0x7fffffff / sizeof(T))) {
                capacity = 0x7fffffff / sizeof(T);
            }
            T* items = (T*) operator new(capacity * sizeof(T));
            T* target = items;
            T* end = m_items + m_count;
            for (T* source = m_items; source != end; source++, target++) {
                new (target) T(*source);
            }
            operator delete(m_items);
            m_capacity = capacity;
            m_items = items;
        }
        new (m_items + m_count) T(p_item);
        m_count++;
    }

    T* m_items;     // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

template <class T>
class DaviArray;

class CDaviIniFile;

// The linker kept this copy for all rows of pointers.
template <>
class DaviArray<CDaviIniFile*> {
public:
    void Add(CDaviIniFile* const& p_item);

    CUnkGrownRow<CDaviIniFile*> m_row; // 0x00
};

// FUNCTION: KNIGHTRIDER 0x00517fb0
void DaviArray<CDaviIniFile*>::Add(CDaviIniFile* const& p_item)
{
    m_row.Add(p_item);
}

class CUnkEntryRows {
public:
    bool Unk0x004b71b0(CUnk0x004c5880 p_entry, int p_row);

    char m_unk0x00[0x0c];
    CUnkGrownRow<CUnk0x004c5880> m_rows[1]; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x004b71b0
bool CUnkEntryRows::Unk0x004b71b0(CUnk0x004c5880 p_entry, int p_row)
{
    m_rows[p_row].Add(p_entry);
    return true;
}

struct CUnkKeyValue {
    CUnkKeyValue(short p_key, int p_value) : m_key(p_key), m_value(p_value) {}

    short m_key; // 0x00
    int m_value; // 0x04
};

class CUnkKeyValues {
public:
    void Unk0x004c7210(short p_key, int p_value);

    int m_unk0x00;
    CUnkGrownRow<CUnkKeyValue> m_items; // 0x04
};

// FUNCTION: KNIGHTRIDER 0x004c7210
void CUnkKeyValues::Unk0x004c7210(short p_key, int p_value)
{
    m_items.Add(CUnkKeyValue(p_key, p_value));
}

class CUnkRowOwner;

struct CUnkOwnedEntry {
    int m_unk0x00[2];
    CUnkRowOwner* m_owner; // 0x08
};

class CUnkRowOwner {
public:
    void Unk0x00490d00(CUnkOwnedEntry* p_entry);

    char m_unk0x00[0x1c];
    CUnkGrownRow<CUnkOwnedEntry*> m_entries; // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x00490d00
void CUnkRowOwner::Unk0x00490d00(CUnkOwnedEntry* p_entry)
{
    if (p_entry) {
        p_entry->m_owner = this;
        m_entries.Add(p_entry);
    }
}

// Makes p_count copies of one counting pointer.
// FUNCTION: KNIGHTRIDER 0x004b4400
CDaviRCPtr<CDaviRC>* Unk0x004b4400(
    const CDaviRCPtr<CDaviRC>& p_value, int p_count, CDaviRCPtr<CDaviRC>* p_target)
{
    while (p_count-- > 0) {
        new (p_target) CDaviRCPtr<CDaviRC>(p_value);
        p_target++;
    }
    return p_target;
}

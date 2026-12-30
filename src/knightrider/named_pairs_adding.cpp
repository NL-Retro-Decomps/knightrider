// Adding the name pairs of a section to a named list. The names are ours.

#include <string.h>

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CDaviSettingInfo {
public:
    DaviString Unk0x004dd850(); // setting_value.cpp
};

class CUnkIniLine {
public:
    DaviString Unk0x004dd820() const; // leaf_methods_three.cpp
};

class CUnkRowObject : public CDaviRC {};

// The row with its Add, whose growth rule is inlined here; Reserve stays a call
// (row_growth_and_walks.cpp).
template <>
class DaviArray<CDaviRCPtr<CUnkRowObject> > {
public:
    void Reserve(int p_capacity);
    CDaviRCPtr<CUnkRowObject>& operator[](int p_index) { return m_items[p_index]; }

    CDaviRCPtr<CUnkRowObject>* m_items; // 0x00
    int m_count;                        // 0x04
    int m_capacity;                     // 0x08

    __forceinline void Append(const CDaviRCPtr<CUnkRowObject>& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (m_count > 1 ? m_count : 1);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            Reserve(capacity);
        }
        new (m_items + m_count) CDaviRCPtr<CUnkRowObject>(p_item);
        m_count++;
    }
};

class CUnkNamed0x004efae0 : public CDaviRC {
public:
    CUnkNamed0x004efae0(const DaviString& p_first, const DaviString& p_second); // leaf_methods_four.cpp

    DaviString m_first;  // 0x08
    DaviString m_second; // 0x0c
};

struct CUnkPairSection {
    void* Line(int p_index) const { return m_items[p_index]; }
    int Count() const { return m_count; }

    int m_unk0x00;
    void** m_items; // 0x04
    int m_count;    // 0x08
};

class CUnkNamedList {
public:
    int Unk0x004efb60(const DaviString& p_name); // menu_sound_settings.cpp
    int Unk0x004efbb0(CUnkPairSection* p_section, int p_unk);

    char m_unk0x00[8];
    DaviArray<CDaviRCPtr<CUnkRowObject> > m_entries; // 0x08
};

// Adds the lines whose name is not in the list yet, and gives their number.
// FUNCTION: KNIGHTRIDER 0x004efbb0
int CUnkNamedList::Unk0x004efbb0(CUnkPairSection* p_section, int p_unk)
{
    int added = 0;
    for (int i = 0; i < p_section->Count(); i++) {
        void* line = p_section->Line(i);
        DaviString value = static_cast<CDaviSettingInfo*>(line)->Unk0x004dd850();
        DaviString name = static_cast<CUnkIniLine*>(line)->Unk0x004dd820();
        strcmpi(name.Text(), value.Text());
        int index = Unk0x004efb60(name);
        if (index < 0) {
            CUnkRowObject* row = reinterpret_cast<CUnkRowObject*>(new CUnkNamed0x004efae0(name, value));
            int next;
            {
                CDaviRCPtr<CUnkRowObject> entry(row);
                // counted before the row is added, and stored once the pointer is gone, as in the original
                next = added + 1;
                m_entries.Append(entry);
            }
            added = next;
        }
        else {
            strcmpi(reinterpret_cast<CUnkNamed0x004efae0*>(m_entries[index].Get())->m_second.Text(), value.Text());
        }
    }
    return added;
}

// Reads the numbered names of an ini section into a row. The names are ours.

#include "davi_array.h"
#include "davi_string.h"
#include "ini_file.h"

// GLOBAL: KNIGHTRIDER 0x00631e38
const char* g_activateList = "ActivateList";

// The row of davi_array.h with its Add put in place.
template <class T>
class CUnkRow {
public:
    __forceinline void Add(const T& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            T* items = (T*) operator new(capacity * sizeof(T));
            T* to = items;
            T* end = m_items + m_count;
            for (T* from = m_items; from != end; from++) {
                new (to) T(*from);
                DestroyItem(from);
                to++;
            }
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) T(p_item);
        m_count++;
    }

    T* m_items;
    int m_count;
    int m_capacity;
};

class CUnkActivator {
public:
    void Unk0x00425510(CDaviIniFile* p_file);

    char m_unk0x00[0xe8];
    CUnkRow<DaviString> m_names; // 0xe8
};

// The depth was found by trying: with it the strings that move are destroyed by a call of their deleting destructor.
#pragma inline_depth(2)
// FUNCTION: KNIGHTRIDER 0x00425510
void CUnkActivator::Unk0x00425510(CDaviIniFile* p_file)
{
    int n = 0;
    DaviString name;
    IniSection* section = p_file->FindSection(g_activateList);
    if (!section) {
        return;
    }
    do {
        name = section->ReadString(DaviString::Format("%d", n).Text(), "");
        if (name.Length() > 0) {
            m_names.Add(name);
        }
        n++;
    } while (name.Length() > 0);
}

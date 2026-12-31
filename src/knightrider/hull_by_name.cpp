// Looking up the hull with the same name among the objects of a world. The names are ours, except the class names.

#include <string.h>

#include "davi_string.h"

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
};

class CGOHull : public CDaviGameObject {
public:
    char m_unk0x04[0xc4 - 4];
    DaviString m_name; // 0xc4
};

struct CUnkObjectEntry {
    char m_unk0x00[0x08];
    CDaviGameObject* m_object; // 0x08
};

struct CUnkObjectHandle {
    CDaviGameObject* Object() const
    {
        if (!m_entry) {
            return 0;
        }
        return m_entry->m_object;
    }

    CUnkObjectEntry* m_entry;
};

struct CUnkEntryList {
    const CUnkObjectHandle& At(int p_index) const { return m_entries[p_index]; }

    char m_unk0x00[0x08];
    CUnkObjectHandle* m_entries; // 0x08
    int m_count;                 // 0x0c
};

class CUnkHullUser {
public:
    void Unk0x00433590();

    char m_unk0x00[0x34];
    CUnkEntryList* m_list; // 0x34
    char m_unk0x38[0xc8 - 0x38];
    DaviString m_name; // 0xc8
    CGOHull* m_hull;   // 0xcc
};

// Does not match yet: the empty case of the entry is laid out differently and two registers are swapped.
// FUNCTION: KNIGHTRIDER 0x00433590
void CUnkHullUser::Unk0x00433590()
{
    if (!_stricmp(m_name.Text(), "")) {
        return;
    }
    CUnkEntryList* list = m_list;
    for (int i = 0; i < list->m_count; i++) {
        CGOHull* hull = dynamic_cast<CGOHull*>(list->At(i).Object());
        if (hull) {
            const char* name = hull->m_name.Text();
            if (!_stricmp(m_name.Text(), name)) {
                m_hull = hull;
                return;
            }
        }
    }
}

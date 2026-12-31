// The two global lists that table_lookups.cpp defines. The names are ours.

#ifndef GLOBAL_LISTS_H
#define GLOBAL_LISTS_H

struct CUnkGlobalList {
    CUnkGlobalList() : m_items(0), m_count(0), m_capacity(0) {}
    ~CUnkGlobalList()
    {
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    void* m_items;
    int m_count;
    int m_capacity;
};

struct CUnkSavePart {
    void* m_data;               // 0x00
    class CUnkSaveIndex* m_index; // 0x04
    int m_unk0x08;
};

struct CUnkOwnedEntry {
    ~CUnkOwnedEntry(); // at 0x00481760, in kind_and_state_steps.cpp

    void* m_data;          // 0x00
    CUnkSavePart* m_parts; // 0x04
    int m_count;           // 0x08
    int m_unk0x0c;
};

// The destructor of the items and the release of their memory are two calls.
void DefaultFree(void* p_memory);

struct CUnkOwnedEntries {
    CUnkOwnedEntries() : m_items(0), m_count(0), m_capacity(0) {}
    ~CUnkOwnedEntries()
    {
        if (m_items) {
            for (int i = 0; i < m_count; i++) {
                m_items[i].~CUnkOwnedEntry();
            }
            DefaultFree(m_items);
        }
    }

    CUnkOwnedEntry* m_items;
    int m_count;
    int m_capacity;
};

#endif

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

struct CUnkOwnedEntry {
    ~CUnkOwnedEntry(); // at 0x00481760

    char m_unk0x00[0x10];
};

// The destructor of the items and the release of their memory are two calls.
void Unk0x004de660(void* p_memory);

struct CUnkOwnedEntries {
    CUnkOwnedEntries() : m_items(0), m_count(0), m_capacity(0) {}
    ~CUnkOwnedEntries()
    {
        if (m_items) {
            for (int i = 0; i < m_count; i++) {
                m_items[i].~CUnkOwnedEntry();
            }
            Unk0x004de660(m_items);
        }
    }

    CUnkOwnedEntry* m_items;
    int m_count;
    int m_capacity;
};

#endif

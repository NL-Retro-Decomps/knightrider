// A name is added to the row of a prefix, which is made when there is none yet. All names are ours.

#include "davi_array.h"
#include "global_lists.h"

int Unk0x00480f60(const char* p_name);                  // small_arrays.cpp: the place of a prefix
void* Unk0x004de610(void* p_block, unsigned int p_size); // default_allocator_calls.cpp
void Unk0x004816e0(int p_error, const char* p_message); // save_file_sizes.cpp

class CUnkNamedSlots {
public:
    bool Unk0x00481920(const char* p_name);
};

class CUnkTripleRow {
public:
    bool Unk0x00481820(const char* p_name, void* p_first, void* p_second);
};

class CUnkOwnedText {
public:
    void Unk0x004817d0(const char* p_text);
};

class CUnkSlot16List {
public:
    void Unk0x00481710(int p_index);
};

struct CUnkPrefixRow : public CUnkOwnedEntries {
    void DestroyAt(int p_index) { DestroyItem(&m_items[p_index]); }

    void SetCapacity(int p_capacity)
    {
        if (p_capacity < m_count) {
            for (int i = p_capacity; i < m_count; i++) {
                DestroyAt(i);
            }
            m_count = p_capacity;
        }
        m_items = static_cast<CUnkOwnedEntry*>(Unk0x004de610(m_items, p_capacity * sizeof(CUnkOwnedEntry)));
        m_capacity = p_capacity;
    }

    void SetCount(int p_count)
    {
        if (p_count > m_capacity) {
            SetCapacity(p_count);
        }
        if (p_count > m_count) {
            for (int i = m_count; i < p_count; i++) {
                reinterpret_cast<CUnkSlot16List*>(this)->Unk0x00481710(i);
            }
            m_count = p_count;
        }
        else if (p_count < m_count) {
            for (int i = p_count; i < m_count; i++) {
                DestroyAt(i);
            }
            m_count = p_count;
        }
    }
};

extern CUnkOwnedEntries g_unk0x0065a730;

// SYNTHETIC: KNIGHTRIDER 0x00481730
// CUnkOwnedEntry::`scalar deleting destructor'

// At this depth the end of an item in a template (davi_array.h) stays a call of the deleting destructor.
#pragma inline_depth(3)
// FUNCTION: KNIGHTRIDER 0x00480e10
int Unk0x00480e10(const char* p_prefix, const char* p_name)
{
    CUnkPrefixRow& row = static_cast<CUnkPrefixRow&>(g_unk0x0065a730);
    int index = Unk0x00480f60(p_prefix);
    if (index >= 0) {
        if (reinterpret_cast<CUnkNamedSlots*>(&row.m_items[index])->Unk0x00481920(p_name)) {
            return 0;
        }
        reinterpret_cast<CUnkTripleRow*>(&row.m_items[index])->Unk0x00481820(p_name, 0, 0);
        return 0;
    }
    index = row.m_count;
    row.SetCount(index + 1);
    reinterpret_cast<CUnkOwnedText*>(&row.m_items[index])->Unk0x004817d0(p_prefix);
    reinterpret_cast<CUnkTripleRow*>(&row.m_items[index])->Unk0x00481820(p_name, 0, 0);
    Unk0x004816e0(0, "");
    return row.m_items[index].m_count - 1;
}

// Putting an object into a list and taking one out. The names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CUnkRegistry;

struct CUnkMember {
    int m_unk0x00;
    CUnkRegistry* m_registry; // 0x04
    int m_kind;               // 0x08
};

// Grows like the other lists here: the choice between the count and one is written as one expression.
struct CUnkMemberRow {
    __forceinline void Add(CUnkMember* const& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CUnkMember** items = (CUnkMember**) operator new(capacity * sizeof(CUnkMember*));
            CopyItems(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CUnkMember*(p_item);
        m_count++;
    }

    CUnkMember** m_items; // 0x00
    int m_count;          // 0x04
    int m_capacity;       // 0x08
};

class CUnkRegistry {
public:
    void Unk0x0051c2f0(int p_kind, CUnkMember* p_member);

    char m_unk0x00[0x30];
    CUnkMemberRow m_members; // 0x30
};

// FUNCTION: KNIGHTRIDER 0x0051c2f0
void CUnkRegistry::Unk0x0051c2f0(int p_kind, CUnkMember* p_member)
{
    p_member->m_registry = this;
    p_member->m_kind = p_kind;
    m_members.Add(p_member);
}

class CUnkEntry : public CDaviRC {
public:
    void* m_owner; // 0x08
};

class CUnkEntryRef {
public:
    CUnkEntryRef& operator=(const CUnkEntryRef& p_other); // leaf_methods_thirteen.cpp

    CDaviRCPtr<CUnkEntry> m_entry; // 0x00
};

struct CUnkEntryList {
    int IndexOf(const void* p_owner) const
    {
        for (int i = 0; i < m_entries.Count(); i++) {
            CUnkEntry* entry = m_entries[i].m_entry.Get();
            if (entry && entry->m_owner == p_owner) {
                return i;
            }
        }
        return -1;
    }

    char m_unk0x00[0x34];
    DaviArray<CUnkEntryRef> m_entries; // 0x34
};

struct CUnkEntryGroups {
    char m_unk0x00[0x08];
    CUnkEntryList** m_lists; // 0x08
};

struct CUnkEntryRoot {
    char m_unk0x00[0x14];
    CUnkEntryGroups* m_groups; // 0x14
};

struct CUnkLeaving {
    char m_unk0x00[0x38];
    CUnkEntryRoot* m_root; // 0x38
};

class CUnkMembership {
public:
    void Unk0x004b1140(CUnkLeaving* p_leaving);

    char m_unk0x00[0x08];
    int m_list; // 0x08
    bool m_in;  // 0x0c
};

// Takes the object out of the list it is in.
// Does not match yet: the search loop keeps its values in other registers.
// FUNCTION: KNIGHTRIDER 0x004b1140
void CUnkMembership::Unk0x004b1140(CUnkLeaving* p_leaving)
{
    if (m_list > 0 && m_in) {
        CUnkEntryList* list = p_leaving->m_root->m_groups->m_lists[m_list];
        list->m_entries.Remove(list->IndexOf(p_leaving), 1);
        m_in = false;
        m_list = -1;
    }
}

// Moving an item from the row of one holder to the row of another. The names are ours.

#include "davi_array.h"

class CUnkChild;

// The growth is written here as the original has it in place.
template <>
inline int DaviArray<CUnkChild*>::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (m_count > extra ? m_count : extra);
    if (capacity > 0x1fffffff) {
        capacity = 0x1fffffff;
    }
    return capacity;
}

struct CUnkHolder {
    char m_unk0x00[0xdc];
    DaviArray<CUnkChild*> m_children; // 0xdc

    void Drop(CUnkChild* p_child)
    {
        for (int i = 0; i < m_children.Count(); i++) {
            if (m_children[i] == p_child) {
                m_children.Remove(i, 1);
                break;
            }
        }
    }
};

class CUnkChild {
public:
    void Unk0x004a1700(CUnkHolder* p_holder);

    char m_unk0x00[0x08];
    CUnkHolder* m_holder; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x004a1700
void CUnkChild::Unk0x004a1700(CUnkHolder* p_holder)
{
    CUnkHolder* old = m_holder;
    if (p_holder != old) {
        if (old) {
            old->Drop(this);
        }
        m_holder = p_holder;
        if (p_holder) {
            p_holder->m_children.Add(this);
        }
    }
}

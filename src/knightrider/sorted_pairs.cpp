// Looks a value up in a row of sorted pairs. All names are ours.

struct CUnkSortedPair {
    int m_first;  // 0x00
    int m_second; // 0x04
};

// The row of davi_sorted_array.h with pairs for items. The callers give the address of the key as an int.
class CUnkSortedPairs {
public:
    int Unk0x004904a0(int p_key, bool* p_found) const;

    int Count() const { return m_count; }
    const CUnkSortedPair& operator[](int p_index) const { return m_entries[p_index]; }

    CUnkSortedPair* m_entries;             // 0x00
    int m_count;                           // 0x04
    int m_capacity;                        // 0x08
    int m_descending;                      // 0x0c
    int (*m_compare)(CUnkSortedPair, int); // 0x10
};

// The same as DaviSortedArray::Search: gives the place of the key, or where to put it.
// Does not match yet: at the start the original keeps a zero in a register and uses it for the comparison, for the
// answer and for the first place. Here the zeros are written out, and other registers follow from that.
// FUNCTION: KNIGHTRIDER 0x004904a0
int CUnkSortedPairs::Unk0x004904a0(int p_key, bool* p_found) const
{
    int first = 0;
    int last = Count();
    if (last == first) {
        *p_found = false;
        return first;
    }
    int up = m_descending ? 1 : -1;
    *p_found = false;
    last--;
    int middle;
    int order;
    do {
        middle = (first + last) / 2;
        order = m_compare((*this)[middle], p_key);
        if (order == 0) {
            *p_found = true;
        }
        else {
            order = order < 0 ? -1 : 1;
            if (order == up) {
                first = middle + 1;
            }
            else {
                last = middle - 1;
            }
        }
    } while (!*p_found && first <= last);
    if (!*p_found && order == up) {
        return middle + 1;
    }
    return middle;
}

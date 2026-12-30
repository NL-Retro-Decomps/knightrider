// Copying a list of counted pointers. The names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

// The list starts from an empty base, which its copy copies along.
class CUnkListTag {
};

class CUnkHeldList : public CUnkListTag {
public:
    CUnkHeldList(const CUnkHeldList& p_other);

    CDaviRCPtr<CDaviRC>* m_items; // 0x00
    int m_count;                  // 0x04
    int m_capacity;               // 0x08
};

// FUNCTION: KNIGHTRIDER 0x004c93e0
CUnkHeldList::CUnkHeldList(const CUnkHeldList& p_other)
    : CUnkListTag(p_other), m_items(0), m_count(0), m_capacity(0)
{
    int count = p_other.m_count;
    if (count) {
        m_items = (CDaviRCPtr<CDaviRC>*) operator new(count * sizeof(CDaviRCPtr<CDaviRC>));
        m_capacity = count;
        CopyItems(p_other.m_items, p_other.m_items + p_other.m_count, m_items);
        m_count = p_other.m_count;
    }
}

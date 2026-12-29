#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

// DaviArray::Add for counted pointers. What the pointers point to is not known.

class CUnkAddItemA : public CDaviRC {};

// With the choice written as below, the inlined growth compares the count with one, as the original does.
template <>
inline int DaviArray<CDaviRCPtr<CUnkAddItemA> >::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (extra < m_count ? m_count : extra);
    if (capacity > 0x1fffffff) {
        capacity = 0x1fffffff;
    }
    return capacity;
}

// TEMPLATE: KNIGHTRIDER 0x0048fdc0
// DaviArray<CDaviRCPtr<CUnkAddItemA> >::Add

// TEMPLATE: KNIGHTRIDER 0x0048ff90
// DaviArray<CDaviRCPtr<CUnkAddItemA> >::Remove

template class DaviArray<CDaviRCPtr<CUnkAddItemA> >;

class CUnkAddItemB : public CDaviRC {};

// With the choice written as below, the inlined growth compares the count with one, as the original does.
template <>
inline int DaviArray<CDaviRCPtr<CUnkAddItemB> >::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (extra < m_count ? m_count : extra);
    if (capacity > 0x1fffffff) {
        capacity = 0x1fffffff;
    }
    return capacity;
}

// TEMPLATE: KNIGHTRIDER 0x004c5cb0
// DaviArray<CDaviRCPtr<CUnkAddItemB> >::Add

template class DaviArray<CDaviRCPtr<CUnkAddItemB> >;

// This one counts its references itself and is not a CDaviRC: its release does not mark the count.
class CUnkAddItemC {
public:
    virtual ~CUnkAddItemC();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// With the choice written as below, the inlined growth compares the count with one, as the original does.
template <>
inline int DaviArray<CDaviRCPtr<CUnkAddItemC> >::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (extra < m_count ? m_count : extra);
    if (capacity > 0x1fffffff) {
        capacity = 0x1fffffff;
    }
    return capacity;
}

// SYNTHETIC: KNIGHTRIDER 0x0043c360
// CDaviRCPtr<CUnkAddItemC>::`scalar deleting destructor'

// TEMPLATE: KNIGHTRIDER 0x004fb000
// DaviArray<CDaviRCPtr<CUnkAddItemC> >::Add

// TEMPLATE: KNIGHTRIDER 0x004c59e0
// DaviArray<CDaviRCPtr<CUnkAddItemC> >::Remove

template class DaviArray<CDaviRCPtr<CUnkAddItemC> >;

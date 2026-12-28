#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

// DaviArray::Add for counted pointers. What the pointers point to is not known.

class CUnkAddItemA : public CDaviRC {};

// TEMPLATE: KNIGHTRIDER 0x0048fdc0
// DaviArray<CDaviRCPtr<CUnkAddItemA> >::Add

template class DaviArray<CDaviRCPtr<CUnkAddItemA> >;

class CUnkAddItemB : public CDaviRC {};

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

// SYNTHETIC: KNIGHTRIDER 0x0043c360
// CDaviRCPtr<CUnkAddItemC>::`scalar deleting destructor'

// TEMPLATE: KNIGHTRIDER 0x004fb000
// DaviArray<CDaviRCPtr<CUnkAddItemC> >::Add

template class DaviArray<CDaviRCPtr<CUnkAddItemC> >;

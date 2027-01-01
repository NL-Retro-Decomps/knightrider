// Takes an item out of a list of which the first link is the list itself. All names are ours.

#include "davi_memory.h"
#include "davi_rc_ptr.h"

class CUnkPlainCounted {
public:
    virtual ~CUnkPlainCounted();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: lets go of it
};

struct CUnkCarriedLink {
    ~CUnkCarriedLink()
    {
        if (m_item) {
            reinterpret_cast<CUnkOwnCounted*>(m_item)->Unk0x00403d90();
        }
    }

    void operator delete(void* p_link) { DaviMemory::Get()->Free(p_link, sizeof(CUnkCarriedLink)); }

    CUnkPlainCounted* m_item; // 0x00
    CUnkCarriedLink* m_next;  // 0x04
};

class CUnkCarriedSet {
public:
    void Unk0x0048fc80(CDaviRCPtr<CUnkPlainCounted> p_value);

    bool IsEmpty() const
    {
        if (m_next) {
            return false;
        }
        return m_item.Get() == 0;
    }

    CDaviRCPtr<CUnkPlainCounted> m_item; // 0x00
    CUnkCarriedLink* m_next;             // 0x04
};

// FUNCTION: KNIGHTRIDER 0x0048fc80
void CUnkCarriedSet::Unk0x0048fc80(CDaviRCPtr<CUnkPlainCounted> p_value)
{
    if (!p_value.Get() || IsEmpty()) {
        return;
    }
    CUnkCarriedLink* first = reinterpret_cast<CUnkCarriedLink*>(this);
    CUnkCarriedLink* link = first;
    CUnkCarriedLink* previous = first;
    while (link) {
        if (link->m_item == p_value.Get()) {
            break;
        }
        previous = link;
        link = link->m_next;
    }
    if (link) {
        if (link == first) {
            if (m_next) {
                CUnkCarriedLink* next = m_next;
                m_next = next->m_next;
                m_item = reinterpret_cast<CDaviRCPtr<CUnkPlainCounted>&>(next->m_item);
                delete next;
            }
            else {
                m_item = 0;
            }
        }
        else {
            previous->m_next = link->m_next;
            delete link;
        }
    }
}

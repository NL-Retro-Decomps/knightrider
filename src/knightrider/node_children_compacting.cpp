// Closes the gaps in the row of children of a group of the engine, and gives the memory behind them back. All names are
// ours.

#include "davi_memory.h"

inline void* operator new(unsigned int, void* p_where)
{
    return p_where;
}

class CUnkNiObject {
public:
    virtual void Delete(int p_flags);

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            Destroy();
        }
    }
    void Destroy()
    {
        if (this) {
            Delete(1);
        }
    }

    int m_refs; // 0x04
};

struct CUnkChildPtr {
    CUnkChildPtr() : m_object(0) {}
    ~CUnkChildPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }
    void operator=(const CUnkChildPtr& p_other)
    {
        if (p_other.m_object) {
            p_other.m_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_other.m_object;
    }
    bool operator!=(const CUnkChildPtr& p_other) const { return m_object != p_other.m_object; }
    CUnkChildPtr(CUnkNiObject* p_object) : m_object(p_object) {}

    CUnkNiObject* m_object; // 0x00
};

inline CUnkChildPtr* MakeChildren(CUnkChildPtr* p_items, int p_count)
{
    for (int i = 0; i < p_count; i++) {
        new (&p_items[i]) CUnkChildPtr;
    }
    return p_items;
}

inline CUnkChildPtr* NewChildren(int p_count)
{
    CUnkChildPtr* items = static_cast<CUnkChildPtr*>(DaviMemory::Get()->Allocate(p_count * sizeof(CUnkChildPtr)));
    return items ? MakeChildren(items, p_count) : 0;
}

inline void DropChildren(CUnkChildPtr* p_items, int p_count)
{
    if (p_items) {
        for (int i = 0; i < p_count; i++) {
            p_items[i].~CUnkChildPtr();
        }
        DaviMemory::Get()->Free(p_items, p_count * sizeof(CUnkChildPtr));
    }
}

class CUnkChildRow {
public:
    void Unk0x004b36e0();

    int m_unk0x00;
    CUnkChildPtr* m_items; // 0x04
    unsigned int m_max;    // 0x08
    unsigned int m_size;   // 0x0c
    unsigned int m_filled; // 0x10
};

// FUNCTION: KNIGHTRIDER 0x004b36e0
void CUnkChildRow::Unk0x004b36e0()
{
    if (m_filled == m_size) {
        return;
    }
    if (m_filled) {
        unsigned int to = 0;
        for (unsigned int i = 0; i < m_size; i++) {
            // Compared with an empty pointer: this form was found by trying, the original LIKELY has an operator for it.
            if (m_items[i] != CUnkChildPtr(0)) {
                if (m_items[to].m_object != m_items[i].m_object) {
                    m_items[to] = m_items[i];
                }
                to++;
            }
        }
    }
    CUnkChildPtr* items = m_items;
    int max = m_max;
    m_size = m_filled;
    m_max = m_filled;
    m_items = NewChildren(m_max);
    for (unsigned int i = 0; i < m_size; i++) {
        m_items[i] = items[i];
    }
    DropChildren(items, max);
}

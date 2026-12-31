// Lists of the menus and of the particles, as far as their clean-up shows them. All names are ours.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_rc.h"

#include "davi_array.h"
#include "davi_rc_ptr.h"

class CUnkListed : public CDaviRC {};

// The steps are LIKELY, as in node_iterators.cpp.
template <class T>
struct CUnkDroppedRow {
    ~CUnkDroppedRow() { DropAll(); }

    void DropAll()
    {
        Free();
        Forget();
    }
    void Free()
    {
        DestroyItems(m_items, m_items + m_count);
        operator delete(m_items);
    }
    void Forget()
    {
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    T* m_items;     // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

typedef CUnkDroppedRow<CDaviRCPtr<CUnkListed> > CUnkListedRow;

struct CUnkListedTable {
    CUnkDroppedRow<CUnkListedRow> m_rows; // 0x00
};

// Only so that the compiler writes the function below: this deep, it calls the clean-up of a row.
inline void DropRows(CUnkListedTable* p_table)
{
    p_table->m_rows.DropAll();
}

inline void DropRowsB(CUnkListedTable* p_table)
{
    DropRows(p_table);
}

inline void DropRowsC(CUnkListedTable* p_table)
{
    DropRowsB(p_table);
}

inline void DropRowsD(CUnkListedTable* p_table)
{
    DropRowsC(p_table);
}

inline void DropRowsE(CUnkListedTable* p_table)
{
    DropRowsD(p_table);
}

void DropTable(CUnkListedTable* p_table)
{
    DropRowsE(p_table);
}

// SYNTHETIC: KNIGHTRIDER 0x0043c2f0
// CUnkDroppedRow<CDaviRCPtr<CUnkListed> >::`scalar deleting destructor'

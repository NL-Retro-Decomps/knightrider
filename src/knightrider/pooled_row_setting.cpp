// Puts a pointer in a row that grows when the place is beyond its end. Its memory comes from the pools of the game. The
// names are ours.

#include "davi_memory.h"

class CUnkPooledRow {
public:
    virtual ~CUnkPooledRow();

    unsigned int Unk0x00517e50(unsigned int p_index, void* const& p_item);

    void Resize(unsigned int p_size)
    {
        if (p_size == m_size) {
            return;
        }
        if (p_size < m_end) {
            for (unsigned int i = p_size; i < m_end; i++) {
                if (m_items[i]) {
                    m_items[i] = 0;
                    m_used--;
                }
            }
            m_end = p_size;
        }
        void** old = m_items;
        unsigned int size = m_size;
        m_size = p_size;
        m_items = static_cast<void**>(DaviMemory::Get()->Allocate(p_size * sizeof(void*)));
        for (unsigned int j = 0; j < m_end; j++) {
            m_items[j] = old[j];
        }
        if (old) {
            DaviMemory::Get()->Free(old, size * sizeof(void*));
        }
    }

    void** m_items;      // 0x04
    unsigned int m_size; // 0x08
    unsigned int m_end;  // 0x0c: one after the last that is set
    unsigned int m_used; // 0x10: how many are not zero
    unsigned int m_grow; // 0x14
};

// Does not match yet: the original uses other registers.
// FUNCTION: KNIGHTRIDER 0x00517e50
unsigned int CUnkPooledRow::Unk0x00517e50(unsigned int p_index, void* const& p_item)
{
    if (p_index >= m_size) {
        Resize(p_index + m_grow);
    }
    if (p_index < m_size) {
        if (p_index >= m_end) {
            m_end = p_index + 1;
            if (p_item) {
                m_used++;
            }
        }
        else {
            void* old = m_items[p_index];
            if (p_item) {
                if (!old) {
                    m_used++;
                }
            }
            else if (old) {
                m_used--;
            }
        }
        m_items[p_index] = p_item;
    }
    return p_index;
}

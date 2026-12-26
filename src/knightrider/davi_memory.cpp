#include "davi_memory.h"

// GLOBAL: KNIGHTRIDER 0x0065b618
DaviMemory* DaviMemory::s_instance;

// FUNCTION: KNIGHTRIDER 0x004ddd80
DaviMemory* DaviMemory::Create()
{
    return s_instance = new DaviMemory;
}

// FUNCTION: KNIGHTRIDER 0x004dddf0
void* DaviMemory::Allocate(int p_size, int* p_given)
{
    if (p_size <= 24) {
        return m_small->Allocate(p_size, p_given);
    }
    return m_large->Allocate(p_size, p_given);
}

// FUNCTION: KNIGHTRIDER 0x004dde20
void* DaviMemory::Allocate(int p_size)
{
    if (p_size <= 24) {
        return m_small->Allocate(p_size);
    }
    return m_large->Allocate(p_size);
}

// FUNCTION: KNIGHTRIDER 0x004dde40
void DaviMemory::Free(void* p_block, int p_size)
{
    if (p_size <= 24) {
        m_small->Free(p_block, p_size);
    }
    else {
        m_large->Free(p_block, p_size);
    }
}

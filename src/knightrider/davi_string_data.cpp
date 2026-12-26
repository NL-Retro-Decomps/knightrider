#include "davi_memory.h"
#include "davi_string.h"

#include <string.h>

// FUNCTION: KNIGHTRIDER 0x004d9590
DaviStringData* DaviStringData::Create(const char* p_text, unsigned int p_capacity, unsigned int p_length)
{
    unsigned int size = p_capacity + sizeof(DaviStringData) + 1;
    if (size & 15) {
        size += 16 - (size & 15);
    }
    DaviStringData* data = (DaviStringData*) DaviMemory::Get()->Allocate(size, (int*) &p_capacity);
    if (data && p_capacity != size) {
        size = p_capacity;
    }
    data->m_capacity = size - sizeof(DaviStringData);
    data->m_refs = 1;
    data->m_length = p_length;
    if (p_length > 0) {
        memcpy(data->Text(), p_text, p_length);
    }
    data->Text()[p_length] = 0;
    return data;
}

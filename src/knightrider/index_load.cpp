// Reads a counted row of numbers. The names are ours.

#include "davi_array_insert.h"

// The original takes the larger of the two as a ternary here, unlike davi_array.h.
template <>
inline int DaviArray<int>::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (extra < m_count ? m_count : extra);
    if (capacity > 0x1fffffff) {
        capacity = 0x1fffffff;
    }
    return capacity;
}

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0051ba20
template <>
void DaviArray<int>::Insert(int* p_where, int p_count, const int& p_item)
{
    static_cast<CUnkInsertRow<int>*>(this)->InsertHere(p_where, p_count, p_item);
}
#pragma auto_inline(on)

class CUnkReader {
public:
    virtual ~CUnkReader();
    virtual void Unk0x04();
    virtual void Unk0x08(void* p_to, int p_size);
};

struct CUnkLoadContext {
    char m_unk0x00[0x48];
    CUnkReader* m_reader; // 0x48
};

class CUnkIndexRow : public DaviArray<int> {
public:
    void Resize(const int& p_count)
    {
        if (p_count > m_capacity) {
            Reserve(p_count);
        }
        int zero = 0;
        Insert(m_items, p_count, zero);
    }

    void Read(CUnkReader* p_reader, int p_count) { p_reader->Unk0x08(m_items, p_count * sizeof(int)); }
};

class CUnkIndexed {
public:
    void Unk0x004b3140(CUnkLoadContext* p_context, int p_unk, int p_unk2);

    char m_unk0x00[0x08];
    CUnkIndexRow m_indices; // 0x08
};


// FUNCTION: KNIGHTRIDER 0x004b3140
void CUnkIndexed::Unk0x004b3140(CUnkLoadContext* p_context, int p_unk, int p_unk2)
{
    unsigned int count;
    p_context->m_reader->Unk0x08(&count, sizeof(count));
    m_indices.Clear(true);
    if (count > 0) {
        m_indices.Resize(reinterpret_cast<int&>(count));
        m_indices.Read(p_context->m_reader, count);
    }
}

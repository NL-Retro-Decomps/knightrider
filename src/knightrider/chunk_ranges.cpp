// Reading which chunks of a race something is for. All names are ours, except those in the ini file.

#include "davi_array.h"
#include "ini_file.h"

struct CUnkEight;
CUnkEight* Unk0x004b42c0(const CUnkEight* p_first, const CUnkEight* p_last, CUnkEight* p_to); // tiny_methods.cpp

// A run of chunks.
struct CUnkChunkRange {
    CUnkChunkRange(unsigned int p_from, unsigned int p_to) : m_from(p_from), m_to(p_to) {}

    unsigned int m_from;
    unsigned int m_to;
};

class CUnkChunkRangeRow {
public:
    __forceinline int NextCapacity() const
    {
        int extra = m_count > 1 ? m_count : 1;
        int capacity = m_count + extra;
        if (capacity > 0xfffffff) {
            capacity = 0xfffffff;
        }
        return capacity;
    }

    __forceinline void Reserve(int p_capacity)
    {
        CUnkChunkRange* items = (CUnkChunkRange*) operator new(p_capacity * sizeof(CUnkChunkRange));
        Unk0x004b42c0(reinterpret_cast<CUnkEight*>(m_items), reinterpret_cast<CUnkEight*>(m_items + m_count),
            reinterpret_cast<CUnkEight*>(items));
        operator delete(m_items);
        m_items = items;
        m_capacity = p_capacity;
    }

    __forceinline void Add(const CUnkChunkRange& p_item)
    {
        if (m_count + 1 > m_capacity) {
            Reserve(NextCapacity());
        }
        new (m_items + m_count) CUnkChunkRange(p_item);
        m_count++;
    }

    CUnkChunkRange* m_items; // 0x00
    int m_count;             // 0x04
    int m_capacity;          // 0x08
};

class CUnkChunkRanges {
public:
    void Unk0x004abcd0(IniSection* p_section);

    int m_unk0x00;
    CUnkChunkRangeRow m_ranges; // 0x04
};

// When the last chunk does not come after the first, the run goes on past the end of the track: it becomes one from the
// first chunk to the end, and one from the start to the last chunk.
// FUNCTION: KNIGHTRIDER 0x004abcd0
void CUnkChunkRanges::Unk0x004abcd0(IniSection* p_section)
{
    unsigned int from = p_section->GetInt("FromChunk", 0);
    unsigned int to = p_section->GetInt("ToChunk", 0);
    if (to > from) {
        m_ranges.Add(CUnkChunkRange(from, to));
    }
    else {
        m_ranges.Add(CUnkChunkRange(from, 0x7fffffff));
        m_ranges.Add(CUnkChunkRange(0, to));
    }
}

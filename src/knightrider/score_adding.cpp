// A copy of a score is kept in a table that stays in order. CScore is the game's name; the other names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_sorted_array.h"
#include "davi_string.h"

class CScore : public CDaviRC {
public:
    CScore(const CScore& p_other); // counted_constructors_two.cpp
    virtual ~CScore();

    DaviString m_name; // 0x08
    int m_value;       // 0x0c
};

// The row of the table is the same code as that of the texts of an ini file, so it goes by that name.
class CDaviIniRawTextEntry : public CDaviRC {};

// The row with its insert in ini_file_system.cpp: only the whole class keeps the compiler from making one here.
template <>
class DaviArray<CDaviRCPtr<CDaviIniRawTextEntry> > {
public:
    void Insert(CDaviRCPtr<CDaviIniRawTextEntry>* p_where, int p_count, const CDaviRCPtr<CDaviIniRawTextEntry>& p_item);
    void InsertAt(int p_index, const CDaviRCPtr<CDaviIniRawTextEntry>& p_item) { Insert(m_items + p_index, 1, p_item); }
    const CDaviRCPtr<CDaviIniRawTextEntry>& operator[](int p_index) const { return m_items[p_index]; }
    int Count() const { return m_count; }

protected:
    CDaviRCPtr<CDaviIniRawTextEntry>* m_items; // 0x00
    int m_count;                               // 0x04
    int m_capacity;                            // 0x08
};

class CUnkScoreTable {
public:
    void Unk0x00531890(const CScore& p_score);

    char m_unk0x00[8];
    DaviSortedArray<CDaviRCPtr<CDaviIniRawTextEntry>, int> m_scores; // 0x08: of CScore, by value
};

// FUNCTION: KNIGHTRIDER 0x00531890
void CUnkScoreTable::Unk0x00531890(const CScore& p_score)
{
    CDaviRCPtr<CScore> score(new CScore(p_score));
    m_scores.Add(reinterpret_cast<const CDaviRCPtr<CDaviIniRawTextEntry>&>(score), score->m_value);
}

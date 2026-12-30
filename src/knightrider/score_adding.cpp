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

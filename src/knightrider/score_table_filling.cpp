// A table of scores of a fixed length takes a new one. CScore is the game's name; the other names are ours.

#define DAVI_RC_CALLS_DELETE_THIS

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// A score as the table keeps it, of counted_constructors_two.cpp.
class CScore : public CDaviRC {
public:
    CScore(const DaviString& p_name, int p_value);

    DaviString m_name; // 0x08
    int m_value;       // 0x0c
};

class CUnkScoreTable {
public:
    void Unk0x00531890(const CScore& p_score); // score_adding.cpp
};

class CUnkTimeList {
public:
    void Unk0x005319f0(int p_key, int p_time, int* p_found);
    bool Unk0x005319b0(unsigned int p_time, int* p_index); // key_feedback_and_index.cpp

    char m_unk0x00[8];
    DaviArray<CDaviRCPtr<CScore> > m_scores; // 0x08
};

// The last score makes room when the new one ranks above it.
// FUNCTION: KNIGHTRIDER 0x005319f0
void CUnkTimeList::Unk0x005319f0(int p_key, int p_time, int* p_found)
{
    int last = m_scores.Count() - 1;
    if (Unk0x005319b0(p_time, p_found)) {
        CScore score(*reinterpret_cast<const DaviString*>(p_key), p_time);
        m_scores.Remove(last, 1);
        reinterpret_cast<CUnkScoreTable*>(this)->Unk0x00531890(score);
    }
}

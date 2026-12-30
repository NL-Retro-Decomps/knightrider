// Chooses the entries of a list that are offered first. All names are ours.

#include "davi_array.h"

struct CUnkChoiceData {
    char m_unk0x00[0x08];
    bool m_first;  // 0x08
    bool m_second; // 0x09
    bool m_used;   // 0x0a
    int m_link;    // 0x0c
    char m_unk0x10[0x14 - 0x10];
    unsigned int m_flags; // 0x14
};

struct CUnkChoice {
    char m_unk0x00[0x08];
    CUnkChoiceData* m_data; // 0x08
};

class CUnkChoiceList {
public:
    void Unk0x004861e0();

    char m_unk0x00[0x0c];
    DaviArray<CUnkChoice*> m_items; // 0x0c
    CUnkChoice* m_best;       // 0x18
    CUnkChoice* m_bestSecond; // 0x1c
    CUnkChoice* m_bestFirst;  // 0x20
};

// FUNCTION: KNIGHTRIDER 0x004861e0
void CUnkChoiceList::Unk0x004861e0()
{
    int rank = 0;
    int firstRank = 0;
    int secondRank = 0;
    for (int i = 0; i < m_items.Count(); i++) {
        CUnkChoice* item = m_items[i];
        if (!item->m_data->m_used && rank < 1) {
            m_best = item;
            rank = 1;
        }
        if (item->m_data->m_first) {
            if (!item->m_data->m_used && firstRank < 1) {
                m_bestFirst = item;
                firstRank = 1;
            }
            if (item->m_data->m_used && firstRank < 2) {
                m_bestFirst = item;
                firstRank = 2;
            }
            if ((item->m_data->m_flags & 1) && firstRank < 4) {
                m_bestFirst = item;
                firstRank = 4;
            }
        }
        if (item->m_data->m_second) {
            if (!item->m_data->m_used && secondRank < 1) {
                m_bestSecond = item;
                secondRank = 1;
            }
            if (item->m_data->m_used && secondRank < 2) {
                m_bestSecond = item;
                secondRank = 2;
            }
            if (!item->m_data->m_first && item->m_data->m_link && secondRank < 3) {
                m_bestSecond = item;
                secondRank = 3;
            }
            if ((item->m_data->m_flags & 1) && secondRank < 4) {
                m_bestSecond = item;
                secondRank = 4;
            }
        }
    }
}

// A new branch is put under the last one of the tree of a race menu. The names are ours, except the class name the
// program holds.

#include "davi_array.h"

class CRaceMenuWindowTree {
public:
    CRaceMenuWindowTree(int p_unk0, int p_unk1, int p_unk2, CRaceMenuWindowTree* p_parent); // row_growth_and_walks.cpp

    char m_unk0x00[0x20];
};

template <>
inline int DaviArray<CRaceMenuWindowTree*>::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (m_count > extra ? m_count : extra);
    if (capacity > 0x1fffffff) {
        capacity = 0x1fffffff;
    }
    return capacity;
}

class CUnkBranchList {
public:
    void Unk0x0051c4b0(int p_first, int p_second, int p_third);

    char m_unk0x00[0x0c];
    DaviArray<CRaceMenuWindowTree*> m_branches; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x0051c4b0
void CUnkBranchList::Unk0x0051c4b0(int p_first, int p_second, int p_third)
{
    CRaceMenuWindowTree* branch =
        new CRaceMenuWindowTree(p_second, p_third, p_first, m_branches[m_branches.Count() - 1]);
    m_branches.Add(branch);
}

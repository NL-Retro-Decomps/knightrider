#include "ini_statistics.h"

int CompareRead(IniUse* p_use, const int& p_read);

// Sorts the files by how often they were read. Nothing uses the sorted list: LIKELY the rest of a report that
// was taken out of the game.
inline void CDaviIniStatistics::Report() const
{
    DaviSortedArray<IniUse*, int> sorted(CompareRead, false);
    for (int i = 0; i < m_uses.Count(); i++) {
        IniUse* use = m_uses[i];
        sorted.Add(use, use->m_read);
    }
}

inline CDaviIniStatistics::~CDaviIniStatistics()
{
    Report();
    for (int i = 0; i < m_uses.Count(); i++) {
        delete m_uses[i];
    }
    m_uses.Clear(false);
}

// FUNCTION: KNIGHTRIDER 0x004e0310
CDaviIniStatistics::CDaviIniStatistics() : m_uses(CompareIniUse)
{
}

inline int CompareNumbers(const int& p_a, const int& p_b)
{
    return p_a < p_b ? -1 : p_b < p_a;
}

// FUNCTION: KNIGHTRIDER 0x004e0410
int CompareRead(IniUse* p_use, const int& p_read)
{
    return -CompareNumbers(p_use->m_read, p_read);
}

// SYNTHETIC: KNIGHTRIDER 0x004e0340
// CDaviIniStatistics::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x004e0440
IniUse* CDaviIniStatistics::Find(const DaviString& p_name) const
{
    int index = m_uses.IndexOf(p_name);
    if (index < 0) {
        return 0;
    }
    return m_uses[index];
}

// Does not match yet.
// FUNCTION: KNIGHTRIDER 0x004e04d0
IniUse* CDaviIniStatistics::FindOrAdd(const DaviString& p_name)
{
    IniUse* use = Find(p_name);
    if (!use) {
        IniUse* added = new IniUse(p_name);
        m_uses.Add(added, p_name);
        use = added;
    }
    return use;
}

// TEMPLATE: KNIGHTRIDER 0x004a8570
// DaviArray<IniUse *>::DaviArray<IniUse *>

// Does not match yet.
// TEMPLATE: KNIGHTRIDER 0x004e06c0
// DaviSortedArray<IniUse *,int>::Add

#include "ini_statistics.h"

// FUNCTION: KNIGHTRIDER 0x004e0310
CDaviIniStatistics::CDaviIniStatistics() : m_uses(CompareIniUse)
{
}

// FUNCTION: KNIGHTRIDER 0x004e0440
IniUse* CDaviIniStatistics::Find(const DaviString& p_name) const
{
    int index = m_uses.IndexOf(p_name);
    if (index < 0) {
        return 0;
    }
    return m_uses[index];
}

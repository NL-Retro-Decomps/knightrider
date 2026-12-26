#ifndef INI_STATISTICS_H
#define INI_STATISTICS_H

#include "davi_rc.h"
#include "davi_sorted_array.h"
#include "davi_string.h"

// How often each ini file was read and asked for. The class name CDaviIniStatistics is the game's (from its
// RTTI), the other names are ours.

struct IniUse {
    IniUse(const DaviString& p_name) : m_read(0), m_asked(0), m_name(p_name) {}

    int m_read;        // 0x00
    int m_asked;       // 0x04
    DaviString m_name; // 0x08
};

int CompareIniUse(IniUse* p_use, const DaviString& p_name);

// SIZE 0x20
// VTABLE: KNIGHTRIDER 0x00613b90
class CDaviIniStatistics : public CDaviRC {
public:
    CDaviIniStatistics();
    ~CDaviIniStatistics();

    IniUse* Find(const DaviString& p_name) const;
    IniUse* FindOrAdd(const DaviString& p_name);

private:
    void Report() const;

    DaviSortedArray<IniUse*, DaviString> m_uses; // 0x08
};

#endif

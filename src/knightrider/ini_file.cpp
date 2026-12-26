#include "ini_file.h"

#include <string.h>

// FUNCTION: KNIGHTRIDER 0x004dae90
CDaviIniFile::CDaviIniFile(const DaviString& p_name) : m_system(0), m_name(p_name)
{
}

// FUNCTION: KNIGHTRIDER 0x004db110
CDaviIniFile::~CDaviIniFile()
{
    for (int i = 0; i < m_sections.Count(); i++) {
        delete m_sections[i];
    }
    m_sections.Clear(false);
}

// FUNCTION: KNIGHTRIDER 0x004db2e0
IniSection* CDaviIniFile::Section(int p_index) const
{
    return m_sections[p_index];
}

// FUNCTION: KNIGHTRIDER 0x004db2f0
int CDaviIniFile::SectionCount() const
{
    return m_sections.Count();
}

// FUNCTION: KNIGHTRIDER 0x004dbc80
IniSection* CDaviIniFile::FindSection(const char* p_name) const
{
    for (int i = 0; i < m_sections.Count(); i++) {
        if (strcmpi(m_sections[i]->m_name.Text(), p_name) == 0) {
            return m_sections[i];
        }
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x004dc360
IniSection::~IniSection()
{
    for (int i = 0; i < m_entries.Count(); i++) {
        delete m_entries[i];
    }
    m_entries.Clear(false);
}

// SYNTHETIC: KNIGHTRIDER 0x004dbc50
// IniEntry::`scalar deleting destructor'

// SYNTHETIC: KNIGHTRIDER 0x004daed0
// CDaviIniFile::`scalar deleting destructor'

// The linker kept one copy of equal functions, so these also serve other classes.

// SYNTHETIC: KNIGHTRIDER 0x0043c2d0
// DaviString::`scalar deleting destructor'

// TEMPLATE: KNIGHTRIDER 0x004b3c10
// DaviArray<IniEntry *>::Clear

// TEMPLATE: KNIGHTRIDER 0x0043b220
// DaviArray<DaviString>::Clear

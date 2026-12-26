#include "ini_file.h"

#include <string.h>

// FUNCTION: KNIGHTRIDER 0x004da9f0
void CDaviIniFileSystem::RemoveUnused()
{
    int i = 0;
    while (i < m_files.Count()) {
        if (m_files[i]->Refs() > 0) {
            i++;
        }
        else {
            m_files[i]->SetSystem(0);
            delete m_files[i];
            m_files.Remove(i, 1);
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x004daca0
CDaviIniFile* CDaviIniFileSystem::Open(const DaviString& p_name)
{
    return Open(p_name, true);
}

// FUNCTION: KNIGHTRIDER 0x004dacd0
bool CDaviIniFileSystem::FindFile(const DaviString& p_name, int& p_index) const
{
    for (int i = 0; i < m_files.Count(); i++) {
        if (strcmpi(m_files[i]->Name().Text(), p_name.Text()) == 0) {
            p_index = i;
            return true;
        }
    }
    p_index = -1;
    return false;
}

// The linker kept one copy of equal functions, so this also serves other classes.
// TEMPLATE: KNIGHTRIDER 0x004a88d0
// DaviArray<CDaviIniFile *>::Remove

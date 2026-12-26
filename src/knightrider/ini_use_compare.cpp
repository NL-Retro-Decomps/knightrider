#include "ini_statistics.h"

#include <string.h>

// Far from the rest of the statistics. The linker can have kept an equal function of another class.
// FUNCTION: KNIGHTRIDER 0x004b4770
int CompareIniUse(IniUse* p_use, const DaviString& p_name)
{
    return strcmpi(p_use->m_name.Text(), p_name.Text());
}

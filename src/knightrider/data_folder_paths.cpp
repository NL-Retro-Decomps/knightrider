// Where on the disk a data file is looked for, by the kind of file. The names are ours.

#include "davi_string.h"

#include <string.h>

// FUNCTION: KNIGHTRIDER 0x004843a0
DaviString __stdcall Unk0x004843a0(const DaviString& p_name, const DaviString& p_kind)
{
    if (stricmp(p_kind.Text(), "root") == 0) {
        return p_name;
    }
    if (stricmp(p_kind.Text(), "bitmaps") == 0) {
        return "data/bitmaps/" + p_name;
    }
    if (stricmp(p_kind.Text(), "nif") == 0) {
        return "data/nif/" + p_name;
    }
    if (stricmp(p_kind.Text(), "ini") == 0) {
        return "data/ini/" + p_name;
    }
    return "data/" + p_kind + "/" + p_name;
}

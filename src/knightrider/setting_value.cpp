// The value of a setting: what follows the '=' of its line. The names are ours.

#include "davi_setting.h"

#include <string.h>

// FUNCTION: KNIGHTRIDER 0x004dd850
DaviString CDaviSettingInfo::Unk0x004dd850()
{
    return strchr(reinterpret_cast<DaviString*>(this)->Text(), '=') + 1;
}

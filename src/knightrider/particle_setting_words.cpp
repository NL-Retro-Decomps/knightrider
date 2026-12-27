// Three settings of particle systems that are one of three words. The words are the game's; the names of the
// functions are ours.

#include "davi_string.h"

#include <string.h>

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x004f5a70
DaviString Unk0x004f5a70(int p_value)
{
    switch (p_value) {
    case 2:
        return "ATTACH";
    case 1:
        return "CREATE";
    case 0:
        return "NONE";
    default:
        return "NONE";
    }
}

// FUNCTION: KNIGHTRIDER 0x004f5ac0
int Unk0x004f5ac0(const DaviString& p_text)
{
    for (int i = 0; i < 3; i++) {
        int order = _strcmpi(p_text.Text(), Unk0x004f5a70(i).Text());
        if (order == 0) {
            return i;
        }
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x004f5b10
DaviString Unk0x004f5b10(int p_value)
{
    switch (p_value) {
    case 2:
        return "DESTROY";
    case 1:
        return "CREATE";
    case 0:
        return "NONE";
    default:
        return "NONE";
    }
}

// FUNCTION: KNIGHTRIDER 0x004f5b60
int Unk0x004f5b60(const DaviString& p_text)
{
    for (int i = 0; i < 3; i++) {
        int order = _strcmpi(p_text.Text(), Unk0x004f5b10(i).Text());
        if (order == 0) {
            return i;
        }
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x004f63f0
DaviString Unk0x004f63f0(int p_value)
{
    switch (p_value) {
    case 2:
        return "COLORS";
    case 1:
        return "INDEX";
    case 0:
        return "NONE";
    default:
        return "NONE";
    }
}

// FUNCTION: KNIGHTRIDER 0x004f6490
int Unk0x004f6490(const DaviString& p_text)
{
    for (int i = 0; i < 3; i++) {
        int order = _strcmpi(p_text.Text(), Unk0x004f63f0(i).Text());
        if (order == 0) {
            return i;
        }
    }
    return 0;
}

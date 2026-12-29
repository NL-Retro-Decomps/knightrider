// Takes one field of a text with separators, and opens a file by a numbered mode. The names are ours.

#include "davi_string.h"

#include <stdio.h>
#include <string.h>

// The field with this number, counted from 0; empty when the text has fewer.
// Does not match yet: the empty result is not merged with the other one.
// FUNCTION: KNIGHTRIDER 0x004dec70
DaviString Unk0x004dec70(const char* p_text, char p_separator, int p_index)
{
    const char* start = p_text;
    for (int i = 0; i != p_index; i++) {
        start = strchr(start, p_separator);
        if (!start) {
            return DaviString(p_text + strlen(p_text), 0, 0);
        }
        start++;
    }
    const char* end = start;
    while (*end && *end != p_separator) {
        end++;
    }
    return DaviString(start, 0, end - start);
}

// Gives -1 when the file cannot be opened.
// Does not match yet: the branch for an unknown mode is placed differently.
// FUNCTION: KNIGHTRIDER 0x00481fd0
int Unk0x00481fd0(const char* p_path, int p_mode)
{
    int result = p_mode;
    switch (p_mode) {
    case 0:
        result = reinterpret_cast<int>(fopen(p_path, "rb"));
        break;
    case 1:
        result = reinterpret_cast<int>(fopen(p_path, "wb"));
        break;
    case 2:
        result = reinterpret_cast<int>(fopen(p_path, "r+b"));
        break;
    case 3:
        result = reinterpret_cast<int>(fopen(p_path, "w+b"));
        break;
    case 4:
        result = reinterpret_cast<int>(fopen(p_path, "ab"));
        break;
    }
    if (!result) {
        result = -1;
    }
    return result;
}

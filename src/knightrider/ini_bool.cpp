// Between CDaviInterpolatedFormula and CDaviIniStatistics. The name is ours.

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

// 0: false, 1: true, 2: neither, 3: another number
// FUNCTION: KNIGHTRIDER 0x004e0240
int ParseBool(const char* p_text)
{
    if (p_text[0] == '0' && !p_text[1]) {
        return 0;
    }
    if (p_text[0] == '1' && !p_text[1]) {
        return 1;
    }
    while (isspace(*p_text)) {
        p_text++;
    }
    if (isdigit(*p_text) || *p_text == '-' || *p_text == '+') {
        switch (atoi(p_text)) {
        case 0:
            return 0;
        case 1:
            return 1;
        default:
            return 3;
        }
    }
    if (*p_text == 'f' || *p_text == 'F') {
        return strcmpi(p_text, "false") == 0 ? 0 : 2;
    }
    if (*p_text == 't' || *p_text == 'T') {
        return strcmpi(p_text, "true") == 0 ? 1 : 3;
    }
    return 2;
}

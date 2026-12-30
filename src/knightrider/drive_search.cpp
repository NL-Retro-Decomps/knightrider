// The letters of the drives that hold a file. The names are ours.

#include "davi_string.h"

#include <io.h>

// The letters of the drives from C on that hold the file, looked for once. The listing differs only in the
// addresses of the statics, which are not paired.
// FUNCTION: KNIGHTRIDER 0x00419b60
const DaviString& Unk0x00419b60(const char* p_file)
{
    static DaviString s_drives;
    static bool s_search = true;

    if (s_search) {
        s_search = false;
        for (char drive = 'C'; drive <= 'Z'; drive++) {
            DaviString path = DaviString::Format("%c:\\%s", drive, p_file);
            if (_access(path.Text(), 0) != -1) {
                s_drives += drive;
            }
        }
    }
    return s_drives;
}

// The letters of the drives that hold a file. The names are ours.

#include "davi_string.h"

#include <io.h>

// An inline function, so that its static has a symbol reccmp can pair.
inline DaviString& Drives()
{
    static DaviString drives;
    return drives;
}

// GLOBAL: KNIGHTRIDER 0x006591d4
// ?drives@?1??Drives@@YAAAVDaviString@@XZ@4V2@A

// GLOBAL: KNIGHTRIDER 0x00659150
// ??_B?1??Drives@@YAAAVDaviString@@XZ@51

// SYNTHETIC: KNIGHTRIDER 0x00419c10
// ?drives@?1??Drives@@YAAAVDaviString@@XZ@$AV1@A

// GLOBAL: KNIGHTRIDER 0x00631d70
bool g_searchDrives = true;

// The letters of the drives from C on that hold the file, looked for once.
// FUNCTION: KNIGHTRIDER 0x00419b60
const DaviString& Unk0x00419b60(const char* p_file)
{
    DaviString& drives = Drives();
    if (g_searchDrives) {
        g_searchDrives = false;
        for (char drive = 'C'; drive <= 'Z'; drive++) {
            DaviString path = DaviString::Format("%c:\\%s", drive, p_file);
            if (_access(path.Text(), 0) != -1) {
                drives += drive;
            }
        }
    }
    return drives;
}

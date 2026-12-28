// A text of the memory card messages with its tags filled in. The tags are the game's; the names of the class, the
// function and the members are ours.

#include "davi_language.h"
#include "davi_string.h"

#include <string.h>

// GLOBAL: KNIGHTRIDER 0x00643a98
const char* g_unk0x00643a98 = "#NAME_OF_GAME#";
// GLOBAL: KNIGHTRIDER 0x00643a9c
const char* g_unk0x00643a9c = "#SIZE_OF_SAVEGAME#";
// GLOBAL: KNIGHTRIDER 0x00643aa0
const char* g_unk0x00643aa0 = "#NUMBER_OF_SLOT#";

class CUnk0x00532860 {
public:
    DaviString Unk0x00532860(int p_id);

    char m_unk0x00[0x30];
    DaviString m_nameOfGame; // 0x30
    char m_unk0x34[0x48 - 0x34];
    CUnk0x004ddfc0 m_language; // 0x48
    int m_sizeOfSavegame; // 0x64: in bytes
};

// FUNCTION: KNIGHTRIDER 0x00532860
DaviString CUnk0x00532860::Unk0x00532860(int p_id)
{
    DaviString text;
    text = m_language.Unk0x004de250(p_id);
    int pos = text.FindNoCase(g_unk0x00643a98, 0);
    while (pos >= 0) {
        text = text.Mid(0, pos) + m_nameOfGame + text.Mid(pos + strlen(g_unk0x00643a98), -1);
        pos = text.FindNoCase(g_unk0x00643a98, 0);
    }
    pos = text.FindNoCase(g_unk0x00643a9c, 0);
    while (pos >= 0) {
        text = text.Mid(0, pos) + DaviString::Format("%d", m_sizeOfSavegame / 1024 + 1)
             + text.Mid(pos + strlen(g_unk0x00643a9c), -1);
        pos = text.FindNoCase(g_unk0x00643a9c, 0);
    }
    pos = text.FindNoCase(g_unk0x00643aa0, 0);
    while (pos >= 0) {
        text = text.Mid(0, pos) + DaviString::Format("%d", 1) + text.Mid(pos + strlen(g_unk0x00643aa0), -1);
        pos = text.FindNoCase(g_unk0x00643aa0, 0);
    }
    return text;
}

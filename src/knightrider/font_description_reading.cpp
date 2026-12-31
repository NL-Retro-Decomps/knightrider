// Reads the description of a font. CDaviNiFont is the game's name (from its RTTI); the other names are ours.

#include "davi_rc.h"
#include "davi_string.h"
#include "davi_setting.h"
#include "ini_file.h"

extern float g_unk0x00610d7c; // the spacing when the file names none (leaf_methods_four.cpp)

// GLOBAL: KNIGHTRIDER 0x00610d70
const char* g_unk0x00610d70 = "GENERAL";

class CDaviNiFont : public CDaviRC {
public:
    bool Unk0x00486a80(CDaviIniFile* p_file, int p_unk);
    void Unk0x00486460(DaviString p_path, int p_unk);

    DaviString m_unk0x08;                  // 0x08: the name
    char m_unk0x0c[0x1410 - 0x0c];
    DaviString m_unk0x1410;                // 0x1410: the texture
    float m_unk0x1414;                     // 0x1414: the width of the texture
    float m_unk0x1418;                     // 0x1418: its height
    char m_unk0x141c[0x142c - 0x141c];
    float m_unk0x142c; // 0x142c: the space between the glyphs
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x00486460
void CDaviNiFont::Unk0x00486460(DaviString p_path, int p_unk)
{
}
#pragma auto_inline(on)

static inline DaviString ValueOf(IniEntry* p_entry)
{
    return reinterpret_cast<CDaviSettingInfo*>(p_entry)->Unk0x004dd850();
}

// FUNCTION: KNIGHTRIDER 0x00486a80
bool CDaviNiFont::Unk0x00486a80(CDaviIniFile* p_file, int p_unk)
{
    IniSection* section = p_file->FindSection(g_unk0x00610d70);
    if (!section) {
        return false;
    }
    IniEntry* entry = section->FindEntry("TEXTURE");
    if (!entry) {
        return false;
    }
    m_unk0x1410 = reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850();
    entry = section->FindEntry("NAME");
    if (!entry) {
        return false;
    }
    m_unk0x08 = reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850();
    entry = section->FindEntry("XSpacing");
    if (!entry) {
        m_unk0x142c = g_unk0x00610d7c;
    }
    else {
        m_unk0x142c = reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850().ToFloat();
    }
    entry = section->FindEntry("TexXSize");
    if (!entry) {
        return false;
    }
    m_unk0x1414 = static_cast<float>(reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850().ToInt());
    entry = section->FindEntry("TexYSize");
    if (!entry) {
        return false;
    }
    m_unk0x1418 = static_cast<float>(reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850().ToInt());
    Unk0x00486460(m_unk0x1410, p_unk);
    return true;
}

// Reads where the letters are in the picture of a font. CDaviNiFont is the game's name (from its RTTI); the other names
// are ours.

#include "davi_setting.h"
#include "ini_file.h"
#include "menu_text_generator.h"
#include "separated_text.h"

// GLOBAL: KNIGHTRIDER 0x00610d74
const char* g_unk0x00610d74 = "TEXCOORDS";

int __cdecl Unk0x004dead0(const char* p_text, char p_separator, int p_unk); // small_families.cpp: one number of a text

class CUnkGlyphReader : public CDaviNiFont {
public:
    bool Unk0x004868b0(CDaviIniFile* p_file);
};

static inline int Number(const CUnkSeparatedText& p_values, int p_index)
{
    return Unk0x004dead0(p_values.m_text.Text(), p_values.m_separator, p_index);
}

// Every line of the section has the code of a letter and its left, top, right and bottom in pixels. The places are taken
// from the middle of the pixels. The last line of the section is not read: LIKELY it is the one with "COUNT", whose
// value is not used.
// Does not match yet: the original copies both corners after the last division, here the left side is copied before it.
// That the glyph has a constructor with values is LIKELY: the one that clears it (put in place in 0x00486310) is not
// used here. With the letter set after the corners the function is further off.
// FUNCTION: KNIGHTRIDER 0x004868b0
bool CUnkGlyphReader::Unk0x004868b0(CDaviIniFile* p_file)
{
    IniSection* section = p_file->FindSection(g_unk0x00610d74);
    if (!section) {
        return false;
    }
    if (!section->FindEntry("COUNT")) {
        return false;
    }
    int count = section->m_entries.Count();
    CUnkSeparatedText values;
    values.m_separator = ',';
    for (int i = 0; i < count - 1; i++) {
        IniEntry* entry = section->m_entries[i];
        values.m_text = reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850();
        unsigned char letter = Number(values, 0);
        int left = Number(values, 1);
        int top = Number(values, 2);
        int right = Number(values, 3);
        int bottom = Number(values, 4);
        m_glyphs[letter] =
            CUnkGlyph(CUnkPoint2((left + 0.5f) / m_textureWidth, (top + 0.5f) / m_textureHeight),
                CUnkPoint2((right + 0.5f) / m_textureWidth, (bottom + 0.5f) / m_textureHeight), letter);
        m_glyphs[letter].m_known = true;
    }
    return true;
}

// Where the lines of a menu text end. CDaviMenuTextGenerator is the game's name (from its RTTI); members, functions and
// the other names are ours.

#include "menu_text_generator.h"

// The size of a glyph on the screen: 0x004a3830, put in place.
static __forceinline CUnkPoint2 GlyphSize(CDaviMenuTextGenerator* p_generator, CUnkGlyph* p_glyph)
{
    if (p_glyph->Height() > 0.0f) {
        float width = p_glyph->Width();
        float part = width / p_glyph->Height();
        float x = p_generator->m_font->m_textureWidth / p_generator->m_font->m_textureHeight * part;
        return CUnkPoint2(x * p_generator->m_lineHeight, p_generator->m_lineHeight);
    }
    return CUnkPoint2(0.0f, p_generator->m_lineHeight);
}

static __forceinline CUnkGlyph* Glyph(CDaviMenuTextGenerator* p_generator, unsigned char p_char)
{
    return &p_generator->m_font->m_glyphs[p_char];
}

static __forceinline float Width(CDaviMenuTextGenerator* p_generator, const DaviString& p_text)
{
    float width = 0.0f;
    for (unsigned int i = 0; i < p_text.Length(); i++) {
        width += p_generator->m_charSpacing.m_x * p_generator->m_lineHeight
                 + GlyphSize(p_generator, Glyph(p_generator, p_text.At(i))).m_x;
    }
    return width;
}

// The same, where the original calls 0x004a3830.
static __forceinline float WidthByCall(CDaviMenuTextGenerator* p_generator, const DaviString& p_text)
{
    float width = 0.0f;
    for (unsigned int i = 0; i < p_text.Length(); i++) {
        width += p_generator->m_charSpacing.m_x * p_generator->m_lineHeight
                 + p_generator->Unk0x004a3830(Glyph(p_generator, p_text.At(i))).m_x;
    }
    return width;
}

// Gives where the line that begins at p_start ends: at the character that ends a line, at the last space before the
// line gets too long, or at the end of the text. A first word that is too long by itself is not broken.
// Does not match yet. The differences:
// - the original has p_start in eax and loads it from the stack again after calls, here it is in edi;
// - the places on the stack of the width (original 0x40) and of the string (0x3c) are exchanged in the last part and in
//   the part for the character that ends a line. Why is not known;
// - the loop of that part (0x004a3b12 to 0x004a3b31) loads the font before the glyph is worked out, here after it.
// FUNCTION: KNIGHTRIDER 0x004a38d0
int CDaviMenuTextGenerator::Unk0x004a38d0(const DaviString& p_text, int p_start)
{
    int last = 0;
    int i;
    for (i = p_start; i < p_text.Length(); i++) {
        char c = p_text.At(i);
        if (c == m_crlf) {
            if (i <= p_start) {
                return i;
            }
            DaviString line = p_text.Mid(p_start, i - p_start);
            if (WidthByCall(this, line) < m_width) {
                return i;
            }
            if (!last) {
                last = i;
            }
            return last;
        }
        if (m_wordWrap && c == ' ') {
            DaviString line = p_text.Mid(p_start, i - p_start);
            if (Width(this, line) < m_width) {
                last = i;
            }
            else {
                if (!last) {
                    last = i;
                }
                return last;
            }
        }
    }
    if (m_wordWrap) {
        DaviString line = p_text.Mid(p_start, i - p_start);
        if (!(Width(this, line) < m_width) && last) {
            return last;
        }
    }
    return p_text.Length();
}

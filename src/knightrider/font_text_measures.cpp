// The size of a text in the letters of a font, where it begins and where its lines end. CDaviNiFontText and CDaviNiFont
// are the game's names (from its RTTI); members, functions and the other names are ours.

#include "font_text.h"

// The font under the name that leaf_methods_three.cpp has for it, where it has no base and only the members used there.
class CUnkFontMetrics : public CDaviNiFont {
public:
    CUnkPair2 Unk0x00486e00(const DaviString& p_text, float p_scale) const;
};

// Width and height of a text. This and the next are LIKELY both 0x00486e00 put in place: the loop is the same, and only
// 0x00486d80, which gives the size of one letter, is in place in one and called in the other.
static __forceinline CUnkPair2 Measure(const CDaviNiFont* p_font, const DaviString& p_text, float p_scale)
{
    CUnkPair2 size = {0.0f, 0.0f};
    int length = p_text.Length();
    for (int i = 0; i < length; i++) {
        CUnkPair2 glyph = GlyphSize(p_font, p_text.At(i), p_scale);
        if (glyph.m_y > size.m_y) {
            size.m_y = glyph.m_y;
        }
        size.m_x += glyph.m_x;
        size.m_x += p_font->m_spacing;
    }
    return size;
}

// The same, where the original calls 0x00486d80. That the old width is read first was found by trying forms.
static __forceinline CUnkPair2 MeasureByCall(const CDaviNiFont* p_font, const DaviString& p_text, float p_scale)
{
    CUnkPair2 size = {0.0f, 0.0f};
    int length = p_text.Length();
    for (int i = 0; i < length; i++) {
        CUnkPair2 glyph = reinterpret_cast<const CUnkGauges*>(p_font)->Unk0x00486d80(p_text.At(i), p_scale);
        if (glyph.m_y > size.m_y) {
            size.m_y = glyph.m_y;
        }
        float across = size.m_x;
        size.m_x = across + glyph.m_x;
        size.m_x += p_font->m_spacing;
    }
    return size;
}

// The size with the space that the text itself adds to the width.
static __forceinline CUnkPair2 Spaced(
    const DaviString& p_text, CUnkPair2 p_size, float p_fixedWidth, const CUnkPoint2& p_tracking)
{
    if (p_fixedWidth != 0.0f) {
        p_size.m_x = p_text.Length() * p_fixedWidth;
    }
    else if (p_tracking.m_x != 0.0f) {
        int gaps = p_text.Length() - 1;
        if (gaps >= 0) {
            p_size.m_x += gaps * p_tracking.m_x;
        }
    }
    return p_size;
}

// The width of all letters with the space of the font after each, and the height of the highest one.
// FUNCTION: KNIGHTRIDER 0x00486e00
CUnkPair2 CUnkFontMetrics::Unk0x00486e00(const DaviString& p_text, float p_scale) const
{
    return Measure(this, p_text, p_scale);
}

// Gives where the text begins. Alignment 0 puts its left side at the place, 1 its right side and 2 its middle. Any other
// number gives a place without a value.
// A quirk of the original: alignment 2 also adds half the height to y. 0x00487ee0 draws a letter from its y up to y plus
// the height, and 0x00488630 goes down by subtracting, so a line is then from half a height to one and a half above the
// place and not around it.
// Does not match yet: one operand. With alignment 2 and tracking, the original adds the width from the copy of the size
// ([esp+0x14]), here it comes from the measured size ([esp+0x48]); the value is the same. The form was found by searching.
// FUNCTION: KNIGHTRIDER 0x00487350
CUnkPoint2 CDaviNiFontText::Unk0x00487350(const DaviString& p_text, const CDaviRCPtr<CDaviNiFont>& p_font,
    const CUnkPoint2& p_place, int p_alignment, float p_scale, float p_fixedWidth, const CUnkPoint2& p_tracking,
    CUnkTextArea p_area)
{
    CUnkPair2 place;
    place.m_x = p_area.m_left + p_place.m_x;
    place.m_y = p_area.m_bottom + p_place.m_y;
    CUnkPair2 result;
    switch (p_alignment) {
    case 0:
        result = place;
        break;
    case 1: {
        CUnkPair2 size = MeasureByCall(p_font.Get(), p_text, p_scale);
        CUnkPair2 spaced = Spaced(p_text, size, p_fixedWidth, p_tracking);
        result.m_x = place.m_x - spaced.m_x;
        result.m_y = place.m_y;
        break;
    }
    case 2: {
        CUnkPair2 size = Measure(p_font.Get(), p_text, p_scale);
        CUnkPair2 half;
        half.m_y = size.m_y * 0.5f;
        CUnkPair2 spaced = Spaced(p_text, size, p_fixedWidth, p_tracking);
        half.m_x = spaced.m_x * 0.5f;
        result.m_x = place.m_x - half.m_x;
        result.m_y = half.m_y + place.m_y;
        break;
    }
    }
    return reinterpret_cast<const CUnkPoint2&>(result);
}

// Gives the last character of the line that begins at p_start: the last space up to which the text fits between p_left
// and p_right, or the end of the text. Only clipping 2 breaks lines.
// Quirks of the original: when not even the first word fits, it gives the last character of the whole text, so that the
// rest is one line. Without a fixed width the space of the font is counted twice, since it is already in the measured
// width; the second time it is read from m_font, while the text is measured with p_font.
// Does not match yet: the order of two loads at the end of the loop (0x00487839), which reccmp calls an effective match.
// The form was found by searching.
// FUNCTION: KNIGHTRIDER 0x004876d0
int CDaviNiFontText::Unk0x004876d0(const DaviString& p_text, int p_start, const CDaviRCPtr<CDaviNiFont>& p_font,
    float p_left, float p_right)
{
    DaviString line;
    int last;
    switch (m_clipping) {
    case 2: {
        int length = p_text.Length();
        float room = p_right - p_left;
        last = length - 1;
        for (int i = p_start; i < length; i++) {
            if (p_text.At(i) == ' ' || i == length - 1) {
                line = p_text.Mid(p_start, i - p_start + 1);
                int count = line.Length();
                CUnkPair2 size = MeasureByCall(p_font.Get(), line, m_scale);
                float width;
                if (m_fixedWidth != 0.0f) {
                    width = count * m_fixedWidth;
                }
                else {
                    float spacing = m_font->m_spacing;
                    width = count * m_tracking.m_x + size.m_x;
                    width += spacing * count;
                }
                if (!(width < room)) {
                    break;
                }
                last = i;
            }
        }
        break;
    }
    default:
        last = p_text.Length() - 1;
        break;
    }
    return last;
}

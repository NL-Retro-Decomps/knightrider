#ifndef FONT_TEXT_H
#define FONT_TEXT_H

// A text in the letters of a font, as the program draws it over the picture. CDaviNiFontText and CDaviNiFont are the
// game's names (from its RTTI, tables 0x00610ed8 and 0x00610ed0); members, functions and the other names are ours.
// The class has other names in other files: CUnkFontLine in font_text_destructors.cpp (the constructor and the
// destructor), CUnkQuadSet in quad_setting.cpp, CUnkCallee0x00488630 in string_holders.cpp and CDaviGameState in
// screen_bitmap_form.cpp. Those describe some members in another way than this file:
// - 0x0c: CUnkFontLine calls it m_font; the font is at 0x20 (0x00488630 reads the space between letters from there);
// - 0x24 and 0x28: a pair of floats in CUnkFontLine; 0x00488630 passes 0x24 as the alignment and compares 0x28 as a float;
// - 0x34: a colour in CUnkCallee0x00488630; 0x00487ee0 compares the four numbers with the place of a letter;
// - 0x44: a float in CUnkFontLine; 0x004876d0 and 0x00487ee0 compare it as a whole number.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "menu_text_generator.h"

// A size, or a place without the constructor of CUnkPoint2, which is the same pair.
struct CUnkPair2 {
    float m_x;
    float m_y;
};

// The font under the name that the function for the size of one glyph has in leaf_methods_three.cpp.
class CUnkGauges {
public:
    CUnkPair2 Unk0x00486d80(unsigned char p_index, float p_amount) const;
};

struct CUnkQuadPoint {
    float x;
    float y;
    float z;
};

struct CUnkQuadUV {
    CUnkQuadUV() {}
    CUnkQuadUV(float p_u, float p_v) : u(p_u), v(p_v) {}

    float u;
    float v;
};

struct CUnkQuadColor {
    float r;
    float g;
    float b;
    float a;
};

class CUnkQuadSet {
public:
    void Unk0x00487870(const CUnkQuadPoint* p_points, const CUnkQuadUV* p_uvs, CUnkQuadColor p_color, int p_index,
        bool p_shown); // quad_setting.cpp
};

struct CUnkTextArea {
    float m_left;
    float m_right;
    float m_top;
    float m_bottom;
};

// One letter on the screen: a polygon of the screen or a strip of triangles, whichever m_kind of the text says.
// font_text_quads.cpp and text_pair_row_removing.cpp describe it as CUnkCountedPairAndFlag.
struct CUnkTextQuad {
    void* m_polygon; // 0x00: counted
    void* m_strip;   // 0x04: counted
    bool m_shown;    // 0x08
};

class CDaviNiFontText : public CDaviRC {
public:
    virtual ~CDaviNiFontText();

    CUnkPoint2 Unk0x00487350(const DaviString& p_text, const CDaviRCPtr<CDaviNiFont>& p_font,
        const CUnkPoint2& p_place, int p_alignment, float p_scale, float p_fixedWidth, const CUnkPoint2& p_tracking,
        CUnkTextArea p_area);
    int Unk0x004876d0(const DaviString& p_text, int p_start, const CDaviRCPtr<CDaviNiFont>& p_font, float p_left,
        float p_right);
    void Unk0x00487ae0(const CUnkQuadPoint* p_points, const CUnkQuadUV* p_uvs, const CUnkQuadColor* p_colors,
        const CDaviRCPtr<CDaviNiFont>& p_font, bool p_shown);
    CUnkPair2 Unk0x00487ee0(unsigned char p_char, const CUnkPoint2& p_place, const CDaviRCPtr<CDaviNiFont>& p_font,
        float p_scale, CUnkQuadColor p_color, int p_unused, int p_index);

    void* m_unk0x08;        // 0x08: counted
    void* m_unk0x0c;        // 0x0c: counted
    CUnkPoint2 m_place;     // 0x10
    float m_scale;          // 0x18
    DaviString m_text;      // 0x1c
    CDaviNiFont* m_font;    // 0x20: counted
    int m_alignment;        // 0x24: see 0x00487350
    float m_fixedWidth;     // 0x28: of every letter, or 0
    CUnkPoint2 m_tracking;  // 0x2c: more space between the letters
    CUnkTextArea m_area;    // 0x34: what the text has to stay in
    int m_clipping;         // 0x44: 0 is no clipping; 2 also breaks the lines (0x004876d0)
    float m_lineHeight;     // 0x48: 0x00488630 works it out and goes down by it for each line
    CUnkQuadColor m_colour; // 0x4c
    CUnkTextQuad* m_quads;  // 0x5c
    int m_quadCount;        // 0x60
    int m_quadCapacity;     // 0x64
    bool m_unk0x68;         // 0x68
    bool m_unk0x69;         // 0x69
    int m_unk0x6c;          // 0x6c
    int m_kind;             // 0x70: 0 for polygons of the screen, 1 for strips
};

extern const float g_unk0x00610d80; // screen_bitmap_finding.cpp: 0.0333, the height of a line at scale 1

// 0x00486d80, put in place.
inline CUnkPair2 GlyphSize(const CDaviNiFont* p_font, unsigned char p_char, float p_scale)
{
    CUnkPair2 result = {0.0f, 0.0f};
    const CUnkGlyph& glyph = p_font->m_glyphs[p_char];
    if (glyph.m_known) {
        result.m_y = g_unk0x00610d80 * p_scale;
        result.m_x = (glyph.m_right - glyph.m_left) / (glyph.m_bottom - glyph.m_top)
                     * (p_font->m_textureWidth / p_font->m_textureHeight) * p_font->m_unk0x1430 * result.m_y;
    }
    return result;
}

#endif

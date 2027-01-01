#ifndef MENU_TEXT_GENERATOR_H
#define MENU_TEXT_GENERATOR_H

// What makes the picture of a menu text, and the font it does that with. CDaviMenuTextGenerator, CDaviMenuObject,
// CDaviNiFont and NiTriStrips are the game's names (from its RTTI); members, functions and the other names are ours.
// The files that include this construct points and glyphs only: the constructors of the other classes, and the one that
// clears a glyph, are in menu_text_generator_constructor.cpp and leaf_methods_four.cpp, which have declarations of their own.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CUnkPictureProperty;
class CUnkPlainCounted;
class NiProperty;
class NiTriStrips;

class CUnk0x004862f0 {
public:
    float Unk0x004862f0(); // leaf_getters.cpp: the height of a glyph
};

class CUnk0x00486300 {
public:
    float Unk0x00486300(); // leaf_getters.cpp: its width
};

struct CUnkPoint2 {
    CUnkPoint2(float p_x, float p_y) : m_x(p_x), m_y(p_y) {}

    float m_x;
    float m_y;
};

struct CUnkTextVector {
    float m_x;
    float m_y;
    float m_z;
};

struct CUnkTextColour {
    float m_r;
    float m_g;
    float m_b;
    float m_a;
};

// The place of a character in the picture of the font, as in leaf_methods_four.cpp.
struct CUnkGlyph {
    // 0x004868b0 copies the corners as two points, after the letter.
    CUnkGlyph(const CUnkPoint2& p_start, const CUnkPoint2& p_end, unsigned char p_letter)
    {
        m_letter = p_letter;
        m_known = true;
        reinterpret_cast<CUnkPoint2&>(m_left) = p_start;
        reinterpret_cast<CUnkPoint2&>(m_right) = p_end;
    }

    float Width() { return reinterpret_cast<CUnk0x00486300*>(this)->Unk0x00486300(); }
    float Height() { return reinterpret_cast<CUnk0x004862f0*>(this)->Unk0x004862f0(); }

    float m_left;           // 0x00
    float m_top;            // 0x04
    float m_right;          // 0x08
    float m_bottom;         // 0x0c
    unsigned char m_letter; // 0x10: the code of the character (0x004868b0)
    bool m_known;           // 0x11: whether the font has it (set by 0x004868b0, tested by 0x00486d80)
};

// The font (table 0x00610ed0). The names of the settings that fill it are in font_description_reading.cpp.
class CDaviNiFont : public CDaviRC {
public:
    virtual ~CDaviNiFont();

    DaviString m_name;              // 0x08
    CUnkGlyph m_glyphs[256];        // 0x0c
    DaviString m_unk0x140c;         // 0x140c
    DaviString m_texture;           // 0x1410
    float m_textureWidth;           // 0x1414
    float m_textureHeight;          // 0x1418
    CUnkPictureProperty* m_picture; // 0x141c: counted
    void* m_unk0x1420[3];           // 0x1420: counted
    float m_spacing;                // 0x142c
    float m_unk0x1430;              // 0x1430
};

class CDaviMenuObject : public CDaviRC {
public:
    virtual void* Unk0x00490a70(); // vtable+0x04: the type; the text generator has 0x004a36c0 here
};

// 0x004a4190 (menu_settings.cpp) reads the members with the name of a setting behind them from that setting.
// 0x004a4630 makes the picture. The names of the members that it uses rest on it: what the numbers do there is STRONGLY
// SUPPORTED, by the sums that they are in.
class CDaviMenuTextGenerator : public CDaviMenuObject {
public:
    virtual ~CDaviMenuTextGenerator();

    CUnkPoint2 Unk0x004a3830(CUnkGlyph* p_glyph);              // row_measures_and_search.cpp
    int Unk0x004a38d0(const DaviString& p_text, int p_start); // menu_text_line_breaks.cpp
    void Unk0x004a3c50();                                     // menu_text_shape_properties.cpp

    int m_alignment;                         // 0x08: "Alignment"
    bool m_bilerp;                           // 0x0c: "Bilerp"
    CUnkPoint2 m_charSpacing;                // 0x10: "CharSpacing", as a part of the height of a line
    bool m_clip;                             // 0x18: "Clip"
    CUnkTextColour m_color;                  // 0x1c: "Color"
    char m_crlf;                             // 0x2c: "CRLF", the character that ends a line
    CUnkPoint2 m_displacement;               // 0x30: "Displacement"
    bool m_fixedBlending;                    // 0x38: "FixedBlending"
    bool m_fixedColor;                       // 0x39: "FixedColor"
    CDaviNiFont* m_font;                     // 0x3c: "Font", counted
    int m_lines;                             // 0x40: "Lines"
    float m_scale;                           // 0x44: "Scale"
    DaviString m_text;                       // 0x48: "Text"
    int m_textId;                            // 0x4c: "TextID"
    bool m_wordWrap;                         // 0x50: "WordWrap"
    bool m_unk0x51;                          // 0x51: LIKELY that the picture has to be made again (0x004a4630)
    bool m_unk0x52;                          // 0x52: LIKELY that the properties have to be made again (0x004a4630)
    bool m_unk0x53;                          // 0x53
    CUnkTextVector m_right;                  // 0x54: the direction of a line
    CUnkTextVector m_down;                   // 0x60: the direction from a line to the next
    NiTriStrips* m_shape;                    // 0x6c: counted
    float m_height;                          // 0x70: of all lines together
    float m_width;                           // 0x74: what a line is aligned in and clipped to
    float m_lineHeight;                      // 0x78: m_scale * m_height / m_lines
    CUnkTextVector m_place;                  // 0x7c
    DaviString m_unk0x88;                    // 0x88
    DaviString m_name;                       // 0x8c
    CDaviRCPtr<CUnkPlainCounted> m_blending; // 0x90
    NiProperty* m_unk0x94;                   // 0x94: counted
};

#endif

// The deleting destructor of a text of a font. The names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#pragma auto_inline(off)

// A counted object without the -1 on its release.
class CUnkPlainShared {
public:
    virtual ~CUnkPlainShared();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkTextNode {
    char m_unk0x00[0x17c];
    CDaviRCPtr<CUnkPlainShared> m_shape; // 0x17c
};

struct CUnkGlyph {
    CDaviRCPtr<CUnkPlainShared> m_first;
    CDaviRCPtr<CUnkPlainShared> m_second;
    int m_unk0x08;
};

struct CUnkTextPlace {
    CUnkTextPlace(float p_x, float p_y) : m_x(p_x), m_y(p_y) {}

    float m_x;
    float m_y;
};

struct CUnkTextArea {
    CUnkTextArea() {}
    CUnkTextArea(float p_left, float p_right, float p_top, float p_bottom)
        : m_left(p_left), m_right(p_right), m_top(p_top), m_bottom(p_bottom)
    {
    }

    float m_left;
    float m_right;
    float m_top;
    float m_bottom;
};

struct CUnkTextColour {
    CUnkTextColour() : m_red(1.0f), m_green(1.0f), m_blue(1.0f), m_alpha(1.0f) {}

    float m_red;
    float m_green;
    float m_blue;
    float m_alpha;
};

// VTABLE: KNIGHTRIDER 0x00610ed8
class CUnkFontLine : public CDaviRC {
public:
    CUnkFontLine(int p_unk);
    virtual ~CUnkFontLine();

    CDaviRCPtr<CUnkPlainShared> m_node;   // 0x08
    CDaviRCPtr<CUnkPlainShared> m_font;   // 0x0c
    float m_unk0x10;                      // 0x10
    float m_unk0x14;                      // 0x14
    float m_unk0x18;                      // 0x18
    DaviString m_text;                    // 0x1c
    CDaviRCPtr<CDaviRC> m_owner;          // 0x20
    CUnkTextPlace m_unk0x24;              // 0x24
    CUnkTextPlace m_unk0x2c;              // 0x2c
    CUnkTextArea m_area;                  // 0x34
    float m_unk0x44;                      // 0x44
    float m_unk0x48;                      // 0x48
    CUnkTextColour m_colour;              // 0x4c
    DaviArray<CUnkGlyph> m_glyphs;        // 0x5c
    bool m_unk0x68;                       // 0x68
    bool m_unk0x69;                       // 0x69
    int m_unk0x6c;                        // 0x6c
    int m_unk0x70;                        // 0x70
};

#pragma auto_inline(on)
// FUNCTION: KNIGHTRIDER 0x00487270
CUnkFontLine::~CUnkFontLine()
{
    CUnkTextNode* node = reinterpret_cast<CUnkTextNode*>(m_node.Get());
    if (node) {
        node->m_shape = 0;
    }
}
#pragma auto_inline(off)

// SYNTHETIC: KNIGHTRIDER 0x00487180
// CUnkFontLine::`scalar deleting destructor'

// Does not match yet: one address is worked out two instructions too early.
// FUNCTION: KNIGHTRIDER 0x004870d0
CUnkFontLine::CUnkFontLine(int p_unk)
    : m_node(0), m_font(0), m_unk0x10(0), m_unk0x14(0), m_unk0x18(1.0f), m_owner(0), m_unk0x24(0.0f, 0.0f),
      m_unk0x2c(0.0f, 0.0f), m_area(CUnkTextArea(0.0f, 1.0f, 1.0f, 0.0f)), m_unk0x44(0.0f), m_unk0x48(20.0f),
      m_unk0x68(true), m_unk0x69(true), m_unk0x70(p_unk)
{
}

// SYNTHETIC: KNIGHTRIDER 0x00490550
// CUnkGlyph::`scalar deleting destructor'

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

// VTABLE: KNIGHTRIDER 0x00610ed8
class CUnkFontLine : public CDaviObjectVirtual {
public:
    CUnkFontLine();
    virtual ~CUnkFontLine();

    int m_unk0x04;
    CDaviRCPtr<CUnkPlainShared> m_node;   // 0x08
    CDaviRCPtr<CUnkPlainShared> m_font;   // 0x0c
    int m_unk0x10[3];                     // 0x10
    DaviString m_text;                    // 0x1c
    CDaviRCPtr<CDaviRC> m_owner;          // 0x20
    int m_unk0x24[14];                    // 0x24
    DaviArray<CUnkGlyph> m_glyphs;        // 0x5c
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

// Only here so that the compiler writes the table and the deleting destructor.
CUnkFontLine::CUnkFontLine()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00490550
// CUnkGlyph::`scalar deleting destructor'

// The destructor of the menu text generator. The class name is the game's (from its RTTI); the member and
// helper names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "davi_menu_node.h"

#pragma auto_inline(off)

// A counted object without the -1 on its release.
class CUnkPlainText {
public:
    virtual ~CUnkPlainText();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// VTABLE: KNIGHTRIDER 0x0061251c
class CDaviMenuTextGenerator : public CDaviObjectVirtual {
public:
    virtual ~CDaviMenuTextGenerator();

    char m_unk0x04[0x38];
    CDaviRCPtr<CDaviRC> m_unk0x3c;
    int m_unk0x40[2];
    DaviString m_unk0x48;
    char m_unk0x4c[0x6c - 0x48 - sizeof(DaviString)];
    CDaviRCPtr<CUnkPlainText> m_unk0x6c;
    char m_unk0x70[0x18];
    DaviString m_unk0x88;
    DaviString m_unk0x8c;
    CDaviRCPtr<CUnkPlainText> m_unk0x90;
    CDaviRCPtr<CUnkPlainText> m_unk0x94;
};

// FUNCTION: KNIGHTRIDER 0x004a36f0
CDaviMenuTextGenerator::~CDaviMenuTextGenerator()
{
    m_unk0x3c = 0;
    m_unk0x6c = 0;
    m_unk0x90 = 0;
    m_unk0x94 = 0;
}

// VTABLE: KNIGHTRIDER 0x006124d4
class CDaviMenuText : public CDaviMenuNode {
public:
    CDaviMenuText();

    CDaviMenuTextGenerator m_generator; // 0xc8
};

// Only here so that the compiler writes the table and the deleting destructor.
CDaviMenuText::CDaviMenuText() : CDaviMenuNode(0, 0)
{
}

// SYNTHETIC: KNIGHTRIDER 0x004a34d0
// CDaviMenuText::`scalar deleting destructor'

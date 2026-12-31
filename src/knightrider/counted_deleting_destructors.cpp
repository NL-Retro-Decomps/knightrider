// Deleting destructors of counted objects with one member that needs destroying. The class names are the game's
// (from its RTTI) unless they start with CUnk; the members and their places are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CDaviMenuControl {
public:
    virtual ~CDaviMenuControl();
};

class CDaviMenuControlEdit : public CDaviMenuControl {
};

struct CUnkMenuPropertyEdit {
    char m_unk0x00[8];
    CDaviMenuControl* m_control; // 0x08
};

// As in carousel_items.cpp.
class CUnkEditRefBase : public CDaviRC {
public:
    CUnkEditRefBase(bool p_unk0x0c, bool p_unk0x0d, bool p_unk0x0e)
        : m_animation(0), m_unk0x0c(p_unk0x0c), m_unk0x0d(p_unk0x0d), m_unk0x0e(p_unk0x0e)
    {
    }

    void* m_animation; // 0x08
    bool m_unk0x0c;
    bool m_unk0x0d;
    bool m_unk0x0e;
};

// VTABLE: KNIGHTRIDER 0x006118b0
class CDaviMenuAnimationEditRef : public CUnkEditRefBase {
public:
    CDaviMenuAnimationEditRef(CUnkMenuPropertyEdit* p_property, char p_from, char p_to, bool p_unk0x0c, bool p_unk0x0d,
                              bool p_unk0x0e);

    CUnkMenuPropertyEdit* m_property; // 0x10
    char m_value;                     // 0x14
    char m_unk0x15[3];
    char m_from;                      // 0x18
    char m_to;                        // 0x19
    CDaviRCPtr<CDaviRC> m_unk0x1c;
    CDaviMenuControlEdit* m_edit; // 0x20
};

// GLOBAL: KNIGHTRIDER 0x006395c8
// ??_R0?AVCDaviMenuControlEdit@@@8

// FUNCTION: KNIGHTRIDER 0x004965c0
CDaviMenuAnimationEditRef::CDaviMenuAnimationEditRef(CUnkMenuPropertyEdit* p_property, char p_from, char p_to,
                                                     bool p_unk0x0c, bool p_unk0x0d, bool p_unk0x0e)
    : CUnkEditRefBase(p_unk0x0c, p_unk0x0d, p_unk0x0e), m_property(p_property), m_value(p_to), m_from(p_from),
      m_to(p_to), m_edit(0)
{
    m_edit = dynamic_cast<CDaviMenuControlEdit*>(p_property->m_control);
}

// SYNTHETIC: KNIGHTRIDER 0x00496630
// CDaviMenuAnimationEditRef::`scalar deleting destructor'

class CDaviMenuAnimationSliderRef : public CDaviRC {
public:
    CDaviMenuAnimationSliderRef();

    char m_unk0x08[0x18];
    CDaviRCPtr<CDaviRC> m_unk0x20;
};

// Only so that the compiler writes the table.
CDaviMenuAnimationSliderRef::CDaviMenuAnimationSliderRef()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0049cd90
// CDaviMenuAnimationSliderRef::`scalar deleting destructor'

class CUnkFontRef0x004a8f30 : public CDaviRC {
public:
    CUnkFontRef0x004a8f30();

    char m_unk0x08[0xc];
    CDaviRCPtr<CDaviRC> m_unk0x14;
};

// Only so that the compiler writes the table.
CUnkFontRef0x004a8f30::CUnkFontRef0x004a8f30()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004a8f30
// CUnkFontRef0x004a8f30::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x006130ac
class CDaviSoundProperty : public CDaviRC {
public:
    CDaviSoundProperty();

    bool m_unk0x08;
    bool m_unk0x09;
    bool m_unk0x0a;
    bool m_unk0x0b;
    DaviString m_unk0x0c;
    int m_unk0x10;
};

// FUNCTION: KNIGHTRIDER 0x004c0300
CDaviSoundProperty::CDaviSoundProperty()
    : m_unk0x08(false), m_unk0x09(false), m_unk0x0a(true), m_unk0x0b(true), m_unk0x0c(""), m_unk0x10(-1)
{
}

// SYNTHETIC: KNIGHTRIDER 0x00413bc0
// CDaviSoundProperty::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x006166b4
class CCampaign : public CDaviRC {
public:
    CCampaign();
    CCampaign(void* p_unk);

    void Unk0x00530ac0();

    void* m_unk0x08;
    bool m_unk0x0c;
    DaviString m_unk0x10;
    char m_unk0x14[0x28 - 0x10 - sizeof(DaviString)];
    int m_unk0x28;
    int m_unk0x2c;
};

class CLeaf0x00530aa0 {
public:
    void Unk0x00530aa0();
};

// Only so that the compiler writes the table.
CCampaign::CCampaign()
{
}

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x00530ac0
void CCampaign::Unk0x00530ac0()
{
    m_unk0x0c = true;
    m_unk0x10 = "";
    m_unk0x28 = 1;
    m_unk0x2c = 0;
    reinterpret_cast<CLeaf0x00530aa0*>(this)->Unk0x00530aa0();
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x005308c0
CCampaign::CCampaign(void* p_unk) : m_unk0x08(p_unk)
{
    Unk0x00530ac0();
}

// SYNTHETIC: KNIGHTRIDER 0x004911a0
// CCampaign::`scalar deleting destructor'

class CUnkStringRef0x004a8f00 : public CDaviRC {
public:
    CUnkStringRef0x004a8f00();

    char m_unk0x08[0xc];
    DaviString m_unk0x14;
};

// Only so that the compiler writes the table.
CUnkStringRef0x004a8f00::CUnkStringRef0x004a8f00()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004a8f00
// CUnkStringRef0x004a8f00::`scalar deleting destructor'

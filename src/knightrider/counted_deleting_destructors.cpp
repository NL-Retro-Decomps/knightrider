// Deleting destructors of counted objects with one member that needs destroying. The class names are the game's
// (from its RTTI) unless they start with CUnk; the members and their places are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CDaviMenuAnimationEditRef : public CDaviRC {
public:
    CDaviMenuAnimationEditRef();

    char m_unk0x08[0x14];
    CDaviRCPtr<CDaviRC> m_unk0x1c;
};

// Only so that the compiler writes the table.
CDaviMenuAnimationEditRef::CDaviMenuAnimationEditRef()
{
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

class CDaviSoundProperty : public CDaviRC {
public:
    CDaviSoundProperty();

    char m_unk0x08[0x4];
    DaviString m_unk0x0c;
};

// Only so that the compiler writes the table.
CDaviSoundProperty::CDaviSoundProperty()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00413bc0
// CDaviSoundProperty::`scalar deleting destructor'

class CCampaign : public CDaviRC {
public:
    CCampaign();

    char m_unk0x08[0x8];
    DaviString m_unk0x10;
};

// Only so that the compiler writes the table.
CCampaign::CCampaign()
{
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

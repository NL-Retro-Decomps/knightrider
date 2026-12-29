// The constructor of the font property of the menu. CDaviMenuPropertyFont is the name reccmp has from the table;
// the name of the base and the parameters are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CUnkHeldFont : public CDaviRC {
};

// The base of the property; its constructor is not written yet.
class CUnkValue0x004a7fb0 {
public:
    CUnkValue0x004a7fb0(const DaviString& p_name, CDaviRCPtr<CUnkHeldFont> p_value, bool p_flag);
    virtual ~CUnkValue0x004a7fb0();
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004a7fb0
CUnkValue0x004a7fb0::CUnkValue0x004a7fb0(const DaviString& p_name, CDaviRCPtr<CUnkHeldFont> p_value, bool p_flag)
{
}
#pragma auto_inline(on)

// VTABLE: KNIGHTRIDER 0x00611750
class CDaviMenuPropertyFont : public CUnkValue0x004a7fb0 {
public:
    CDaviMenuPropertyFont(const DaviString& p_name, CDaviRCPtr<CUnkHeldFont> p_value, bool p_flag);
};

// FUNCTION: KNIGHTRIDER 0x004950a0
CDaviMenuPropertyFont::CDaviMenuPropertyFont(const DaviString& p_name, CDaviRCPtr<CUnkHeldFont> p_value, bool p_flag)
    : CUnkValue0x004a7fb0(p_name, p_value, p_flag)
{
}

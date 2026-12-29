// The constructor of the string property of the menu. CDaviMenuPropertyString is the game's name (from its RTTI);
// the name of the base and the members are ours.

#include "davi_string.h"

// The constructor is in menu_value_objects.cpp.
class CUnkValue0x004a7bf0 {
public:
    CUnkValue0x004a7bf0(const DaviString& p_name, DaviString p_value, bool p_flag);
    virtual ~CUnkValue0x004a7bf0();
};

class CDaviMenuPropertyString : public CUnkValue0x004a7bf0 {
public:
    CDaviMenuPropertyString(const DaviString& p_name, DaviString p_value, bool p_flag);
};

// FUNCTION: KNIGHTRIDER 0x00491b00
CDaviMenuPropertyString::CDaviMenuPropertyString(const DaviString& p_name, DaviString p_value, bool p_flag)
    : CUnkValue0x004a7bf0(p_name, p_value, p_flag)
{
}

// The constructor of the font property of the menu. CDaviMenuPropertyFont is the name reccmp has from the table;
// the name of the base and the parameters are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#define NODE_POINTER_IS_PASSED_ON
#include "node_pointer.h"

class CUnkHeldFont : public CDaviRC {
};

// The pointer to the font comes in as the pointer to a node: the linker kept one constructor for both.
inline CDaviRCPtr<NiNode>::~CDaviRCPtr()
{
    if (m_object) {
        reinterpret_cast<CDaviRC*>(m_object)->Release();
    }
}

// The base of the property; its constructor is in menu_value_objects.cpp.
class CUnkValue0x004a7fb0 {
public:
    CUnkValue0x004a7fb0(const DaviString& p_name, CDaviRCPtr<CUnkHeldFont> p_value, bool p_flag);
    virtual ~CUnkValue0x004a7fb0();
};

// VTABLE: KNIGHTRIDER 0x00611750
class CDaviMenuPropertyFont : public CUnkValue0x004a7fb0 {
public:
    CDaviMenuPropertyFont(const DaviString& p_name, CDaviRCPtr<NiNode> p_value, bool p_flag);
};

// FUNCTION: KNIGHTRIDER 0x004950a0
CDaviMenuPropertyFont::CDaviMenuPropertyFont(const DaviString& p_name, CDaviRCPtr<NiNode> p_value, bool p_flag)
    : CUnkValue0x004a7fb0(p_name, reinterpret_cast<CDaviRCPtr<CUnkHeldFont>&>(p_value), p_flag)
{
}

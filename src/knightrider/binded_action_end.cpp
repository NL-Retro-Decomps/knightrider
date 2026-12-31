// An action with the keys that are bound to it. The class names are the game's (from its RTTI). It is apart from
// deleting_destructors.cpp for the inline depth there.

#include "menu_properties.h"
#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CDaviIOAction : public CDaviRC {
public:
    CDaviIOAction();
    virtual ~CDaviIOAction();

    DaviString m_name; // 0x08
    int m_id;          // 0x0c
};

// Its clearing is a call in the original (menu_properties.cpp).
template <>
void DaviArray<CUnkMenuValue>::Clear(bool p_free);

// One binding of an action: a row of its own.
struct CUnkBindingRow {
    DaviArray<CUnkMenuValue> m_values;
};

// VTABLE: KNIGHTRIDER 0x00613434
class CDaviBindedAction : public CDaviIOAction {
public:
    CDaviBindedAction();

    DaviArray<CUnkBindingRow> m_bindings; // 0x10
};

// SYNTHETIC: KNIGHTRIDER 0x004c5e70
// CDaviBindedAction::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x004c5e50
CDaviBindedAction::CDaviBindedAction()
{
}

// The reference to a game object. CDaviObjectWithRefProp and CDaviObjectRefProp are the game's names (from its
// RTTI); the other names are ours. A file of its own: here the original calls CDaviRC::DeleteThis.

#define DAVI_RC_CALLS_DELETE_THIS

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CDaviObjectWithRefProp;

// VTABLE: KNIGHTRIDER 0x00613b30
class CDaviObjectRefProp : public CDaviRC {
public:
    CDaviObjectRefProp(CDaviObjectWithRefProp* p_object) : m_object(p_object) {}

    CDaviObjectWithRefProp* m_object; // 0x08
};

class CDaviObjectWithRefProp {
public:
    CDaviRCPtr<CDaviObjectRefProp> Unk0x004da710();

    int m_unk0x00;
    CDaviRCPtr<CDaviObjectRefProp> m_prop; // 0x04
};

// The reference to this object, made the first time it is asked for.
// FUNCTION: KNIGHTRIDER 0x004da710
CDaviRCPtr<CDaviObjectRefProp> CDaviObjectWithRefProp::Unk0x004da710()
{
    if (!m_prop.Get()) {
        m_prop = new CDaviObjectRefProp(this);
    }
    return m_prop;
}

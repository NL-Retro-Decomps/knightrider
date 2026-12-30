// Making the reference to a game object. CDaviObjectWithRefProp and CDaviObjectRefProp are the game's names
// (from its RTTI); the other names are ours. As object_ref_prop.cpp, but here the release is put in place.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CDaviObjectWithRefProp;

class CDaviObjectRefProp : public CDaviRC {
public:
    CDaviObjectRefProp(CDaviObjectWithRefProp* p_object) : m_object(p_object) {}

    CDaviObjectWithRefProp* m_object; // 0x08
};

class CDaviObjectWithRefProp {
public:
    void Unk0x004da6b0();

    int m_unk0x00;
    CDaviRCPtr<CDaviObjectRefProp> m_prop; // 0x04
};

// FUNCTION: KNIGHTRIDER 0x004da6b0
void CDaviObjectWithRefProp::Unk0x004da6b0()
{
    if (!m_prop.Get()) {
        m_prop = new CDaviObjectRefProp(this);
    }
}

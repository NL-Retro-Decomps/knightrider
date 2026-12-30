// The deleting destructor of an effect that holds two rows of counted items, three shared objects and a name. It is
// likely the animated light; the names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#pragma auto_inline(off)

// The same items as in davi_array_adds.cpp.
class CUnkAddItemC {
public:
    virtual ~CUnkAddItemC();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CDaviGameObject {
public:
    virtual ~CDaviGameObject(); // game_object_forward.cpp

    char m_unk0x04[0xc4];
};

class CUnkRowedEffect : public CDaviGameObject {
public:
    CUnkRowedEffect();

    DaviString m_name;                                // 0xc8
    int m_unk0xcc;                                    // 0xcc
    CDaviRCPtr<CDaviRC> m_first;                      // 0xd0
    CDaviRCPtr<CDaviRC> m_second;                     // 0xd4
    CDaviRCPtr<CDaviRC> m_third;                      // 0xd8
    DaviArray<CDaviRCPtr<CUnkAddItemC> > m_sources;   // 0xdc
    DaviArray<CDaviRCPtr<CUnkAddItemC> > m_targets;   // 0xe8
};

// SYNTHETIC: KNIGHTRIDER 0x004eb250
// CUnkRowedEffect::`scalar deleting destructor'

// Only here so that the compiler writes the table and the deleting destructor.
CUnkRowedEffect::CUnkRowedEffect()
{
}

// The destructor of the settings of a particle trail. The class name is the game's (from its RTTI). It is apart from
// deleting_destructors.cpp for the inline depth there.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "object_types.h"

#pragma auto_inline(off)

struct CUnkTrailRef {
    ~CUnkTrailRef()
    {
        if (m_object) {
            m_object->Unk0x00403d90();
        }
    }

    CUnkOwnCounted* m_object;
};

// VTABLE: KNIGHTRIDER 0x006146a8
class CEffectParticleTrailSettings : public CDaviObjectVirtual {
public:
    virtual ~CEffectParticleTrailSettings();

    char m_unk0x04[0x34];
    DaviArray<CUnkTrailRef> m_unk0x38;
    CDaviRCPtr<CDaviRC> m_unk0x44;
    CDaviRCPtr<CDaviRC> m_unk0x48;
};

// FUNCTION: KNIGHTRIDER 0x004f7910
CEffectParticleTrailSettings::~CEffectParticleTrailSettings()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004f78f0
// CEffectParticleTrailSettings::`scalar deleting destructor'

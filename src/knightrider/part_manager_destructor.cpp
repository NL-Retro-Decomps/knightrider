// The destructor of the animatable vehicle part manager. The class name is the game's (from its RTTI); the
// member and helper names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#pragma auto_inline(off)
// The strings of the second row are destroyed through their deleting destructor, as in the original.
#pragma inline_depth(3)

// A counted object without the -1 on its release.
class CUnkPlainPart {
public:
    virtual ~CUnkPlainPart();

    void AddRef() { m_refs++; }

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnk0x00517370 {
public:
    ~CUnk0x00517370();
};

// VTABLE: KNIGHTRIDER 0x006153ac
class CAnimatableVehiclePartManager : public CDaviObjectVirtual {
public:
    CAnimatableVehiclePartManager();
    virtual ~CAnimatableVehiclePartManager();

    int m_unk0x04;
    CDaviRCPtr<CUnkPlainPart> m_unk0x08;
    DaviArray<CUnk0x00517370*> m_parts; // 0x0c
    DaviArray<DaviString> m_names;      // 0x18
    int m_unk0x24;                      // 0x24
};

// FUNCTION: KNIGHTRIDER 0x005175a0
CAnimatableVehiclePartManager::CAnimatableVehiclePartManager() : m_unk0x04(0)
{
    m_unk0x08 = 0;
    m_unk0x24 = 0;
}

// FUNCTION: KNIGHTRIDER 0x00517610
CAnimatableVehiclePartManager::~CAnimatableVehiclePartManager()
{
    for (int i = 0; i < m_parts.Count(); i++) {
        if (m_parts[i]) {
            delete m_parts[i];
        }
    }
    m_parts.Clear(false);
}

// SYNTHETIC: KNIGHTRIDER 0x005175f0
// CAnimatableVehiclePartManager::`scalar deleting destructor'

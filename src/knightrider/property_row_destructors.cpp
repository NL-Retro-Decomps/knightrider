// The input device, which keeps three rows of counted properties. The class names are the game's (from its
// RTTI and the names of its templates).

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

#pragma auto_inline(off)

class CFixedProperty;
// The release of one property is a call in the original: the destructor of this pointer is only declared.
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr();

    CFixedProperty* m_object;
};

class CFixedProperty : public CDaviRC {
};

// VTABLE: KNIGHTRIDER 0x00613458
class CDaviInputDevice : public CDaviObjectVirtual {
public:
    virtual ~CDaviInputDevice();

    char m_unk0x04[0x18];
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x1c;
    int m_unk0x28;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x2c;
    int m_unk0x38;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x3c;
};

// FUNCTION: KNIGHTRIDER 0x004c6490
CDaviInputDevice::~CDaviInputDevice()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004c6470
// CDaviInputDevice::`scalar deleting destructor'

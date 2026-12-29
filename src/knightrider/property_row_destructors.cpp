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
    CDaviInputDevice();
    virtual ~CDaviInputDevice();

    int m_unk0x04;
    int m_unk0x08;
    bool m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    int m_unk0x18;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x1c;
    int m_unk0x28;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x2c;
    int m_unk0x38;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x3c;
};

class CDaviDirectInputDevice : public CDaviInputDevice {
public:
    CDaviDirectInputDevice();
    virtual ~CDaviDirectInputDevice();

    int m_unk0x48;
    int m_unk0x4c;
};

// FUNCTION: KNIGHTRIDER 0x004c6160
CDaviDirectInputDevice::CDaviDirectInputDevice() : m_unk0x48(0), m_unk0x4c(0)
{
}

// FUNCTION: KNIGHTRIDER 0x004c6430
CDaviInputDevice::CDaviInputDevice() : m_unk0x04(0), m_unk0x0c(true), m_unk0x10(0), m_unk0x14(0), m_unk0x18(0),
    m_unk0x28(0), m_unk0x38(0)
{
}

// FUNCTION: KNIGHTRIDER 0x004c6490
CDaviInputDevice::~CDaviInputDevice()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004c6470
// CDaviInputDevice::`scalar deleting destructor'

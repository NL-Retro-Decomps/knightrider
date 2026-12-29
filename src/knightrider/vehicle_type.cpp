// The destructor of the vehicle type. CVehicleType is the game's name (from its RTTI); unk_bases.h declares it
// without its base and members, which the factories do not need. The member names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "shared_bases.h"

// VTABLE: KNIGHTRIDER 0x0061522c
class CVehicleType : public CVehicleBaseType {
public:
    CVehicleType(void* p_name); // the name, as unk_bases.h declares it
    virtual ~CVehicleType();

    bool m_unk0x34; // 0x34
    DaviArray<void*> m_unk0x38;
    CDaviRCPtr<CDaviRC> m_unk0x44;
};

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x0050ed30
CVehicleType::CVehicleType(void* p_name)
    : CVehicleBaseType(*static_cast<const DaviString*>(p_name)), m_unk0x34(false)
{
}

// FUNCTION: KNIGHTRIDER 0x0050edb0
CVehicleType::~CVehicleType()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0050ed90
// CVehicleType::`scalar deleting destructor'

// The destructor of the vehicle type. CVehicleType is the game's name (from its RTTI); unk_bases.h declares it
// without its base and members, which the factories do not need. The member names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "shared_bases.h"

// VTABLE: KNIGHTRIDER 0x0061522c
class CVehicleType : public CVehicleBaseType {
public:
    virtual ~CVehicleType();

    char m_unk0x04[0x38 - sizeof(CVehicleBaseType)];
    DaviArray<void*> m_unk0x38;
    CDaviRCPtr<CDaviRC> m_unk0x44;
};

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x0050edb0
CVehicleType::~CVehicleType()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0050ed90
// CVehicleType::`scalar deleting destructor'

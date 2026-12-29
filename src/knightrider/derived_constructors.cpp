// Constructors of derived classes that only hand their argument to the base and set the table pointer. The
// class names are the game's (from its RTTI). The parameter's type is ours, and the classes are declared only
// as far as needed here: most of their members and bases are left out.

#include "shared_bases.h"

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x004e7ea0
CRaceGameObjectEntityType::CRaceGameObjectEntityType(const DaviString& p_name) : CDaviGameObjectEntityType(p_name)
{
}

class CGearboxStrategy {
public:
    CGearboxStrategy(void* p_unk);
    virtual ~CGearboxStrategy();
};

// VTABLE: KNIGHTRIDER 0x00614ef8
class CManualGearboxStrategy : public CGearboxStrategy {
public:
    CManualGearboxStrategy(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x00508c00
CManualGearboxStrategy::CManualGearboxStrategy(void* p_unk) : CGearboxStrategy(p_unk)
{
}

// FUNCTION: KNIGHTRIDER 0x0050ad50
CVehicleBaseType::CVehicleBaseType(const DaviString& p_name) : CRaceGameObjectEntityType(p_name)
{
}

// VTABLE: KNIGHTRIDER 0x00616f44
class CFormBaseRequesterType : public CRaceMenuRequesterType {
public:
    CFormBaseRequesterType(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0053ea90
CFormBaseRequesterType::CFormBaseRequesterType(void* p_unk) : CRaceMenuRequesterType(p_unk)
{
}

// VTABLE: KNIGHTRIDER 0x00616d20
class CAppDbFormRequesterBaseType : public CFormBaseRequesterType {
public:
    CAppDbFormRequesterBaseType(const DaviString& p_name, void* p_unk);

    char m_unk0x04[0x48];
    void* m_unk0x4c;
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0053e110
CAppDbFormRequesterBaseType::CAppDbFormRequesterBaseType(const DaviString& p_name, void* p_unk)
    : CFormBaseRequesterType(const_cast<DaviString*>(&p_name)), m_unk0x4c(p_unk)
{
}
#pragma auto_inline(on)

// The two requesters with buttons differ in the form they load.
class CFormButtonRequesterType : public CAppDbFormRequesterBaseType {
public:
    CFormButtonRequesterType(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0053ecb0
CFormButtonRequesterType::CFormButtonRequesterType(void* p_unk)
    : CAppDbFormRequesterBaseType("M_RequesterOneButton", p_unk)
{
}

// VTABLE: KNIGHTRIDER 0x00617224
class CFormTwoButtonRequesterType : public CAppDbFormRequesterBaseType {
public:
    CFormTwoButtonRequesterType(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0053f260
CFormTwoButtonRequesterType::CFormTwoButtonRequesterType(void* p_unk)
    : CAppDbFormRequesterBaseType("M_RequesterTwoButton", p_unk)
{
}

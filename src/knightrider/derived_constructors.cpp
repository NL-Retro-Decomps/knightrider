// Constructors of derived classes that only hand their argument to the base and set the table pointer. The
// class names are the game's (from its RTTI). The parameter's type is ours, and the classes are declared only
// as far as needed here: most of their members and bases are left out.

#pragma auto_inline(off)

class CDaviMenuNodeType {
public:
    CDaviMenuNodeType(void* p_unk);
    virtual ~CDaviMenuNodeType();
};

// VTABLE: KNIGHTRIDER 0x0061100c
class CDaviMenuControlType : public CDaviMenuNodeType {
public:
    CDaviMenuControlType(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x00491330
CDaviMenuControlType::CDaviMenuControlType(void* p_unk) : CDaviMenuNodeType(p_unk)
{
}

class CDaviGameObjectEntityType {
public:
    CDaviGameObjectEntityType(void* p_unk);
    virtual ~CDaviGameObjectEntityType();
};

// VTABLE: KNIGHTRIDER 0x00613f9c
class CRaceGameObjectEntityType : public CDaviGameObjectEntityType {
public:
    CRaceGameObjectEntityType(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x004e7ea0
CRaceGameObjectEntityType::CRaceGameObjectEntityType(void* p_unk) : CDaviGameObjectEntityType(p_unk)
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

// VTABLE: KNIGHTRIDER 0x00615028
class CVehicleBaseType : public CRaceGameObjectEntityType {
public:
    CVehicleBaseType(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0050ad50
CVehicleBaseType::CVehicleBaseType(void* p_unk) : CRaceGameObjectEntityType(p_unk)
{
}

class CRaceMenuRequesterType {
public:
    CRaceMenuRequesterType(void* p_unk);
    virtual ~CRaceMenuRequesterType();
};

// VTABLE: KNIGHTRIDER 0x00616f44
class CFormBaseRequesterType : public CRaceMenuRequesterType {
public:
    CFormBaseRequesterType(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0053ea90
CFormBaseRequesterType::CFormBaseRequesterType(void* p_unk) : CRaceMenuRequesterType(p_unk)
{
}

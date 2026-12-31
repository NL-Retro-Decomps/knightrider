// Constructors that set one member to zero and the table pointer. The class names are the game's (from its
// RTTI). The base classes written here only stand for where the member is set, and their names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CUnk0x004127d0 : public CDaviRC {};

// VTABLE: KNIGHTRIDER 0x0060e86c
class CDaviGameObjectVizInfo : public CUnk0x004127d0 {
public:
    CDaviGameObjectVizInfo();
};

// FUNCTION: KNIGHTRIDER 0x004127d0
CDaviGameObjectVizInfo::CDaviGameObjectVizInfo()
{
}

class CUnkRefProp : public CDaviRC {
public:
    int m_unk0x08; // 0x08
};

// VTABLE: KNIGHTRIDER 0x00613b28
class CDaviObjectWithRefProp : public CDaviObjectVirtual {
public:
    CDaviObjectWithRefProp();
    virtual ~CDaviObjectWithRefProp();

    CDaviRCPtr<CUnkRefProp> m_prop; // 0x04
};

// SYNTHETIC: KNIGHTRIDER 0x004da5c0
// CDaviObjectWithRefProp::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x004da5b0
CDaviObjectWithRefProp::CDaviObjectWithRefProp()
{
}

// FUNCTION: KNIGHTRIDER 0x004da640
CDaviObjectWithRefProp::~CDaviObjectWithRefProp()
{
    if (m_prop.Get()) {
        m_prop->m_unk0x08 = 0;
        m_prop = 0;
    }
}

class CUnk0x00532140 : public CDaviRC {};

// VTABLE: KNIGHTRIDER 0x0061672c
class CMissionSettings : public CUnk0x00532140 {
public:
    CMissionSettings();
};

// FUNCTION: KNIGHTRIDER 0x00532140
CMissionSettings::CMissionSettings()
{
}

class CUnk0x0053a290 : public CDaviRC {};

// VTABLE: KNIGHTRIDER 0x00616a18
class CFixedRecordType : public CUnk0x0053a290 {
public:
    CFixedRecordType();
};

// FUNCTION: KNIGHTRIDER 0x0053a290
CFixedRecordType::CFixedRecordType()
{
}

class CUnk0x0053a590 : public CDaviRC {};

// VTABLE: KNIGHTRIDER 0x00616a24
class CAppGameDataRules : public CUnk0x0053a590 {
public:
    CAppGameDataRules();
};

// FUNCTION: KNIGHTRIDER 0x0053a590
CAppGameDataRules::CAppGameDataRules()
{
}

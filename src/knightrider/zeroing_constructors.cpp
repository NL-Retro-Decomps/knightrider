// Constructors that set one member to zero and the table pointer. The class names are the game's (from its
// RTTI). The base classes written here only stand for where the member is set, and their names are ours.

class CUnk0x004127d0 {
public:
    CUnk0x004127d0() { m_unk0x04 = 0; }
    virtual ~CUnk0x004127d0();

    int m_unk0x04;
};

// VTABLE: KNIGHTRIDER 0x0060e86c
class CDaviGameObjectVizInfo : public CUnk0x004127d0 {
public:
    CDaviGameObjectVizInfo();
};

// FUNCTION: KNIGHTRIDER 0x004127d0
CDaviGameObjectVizInfo::CDaviGameObjectVizInfo()
{
}

class CUnk0x004da5b0 {
public:
    CUnk0x004da5b0() { m_unk0x04 = 0; }
    virtual ~CUnk0x004da5b0();

    int m_unk0x04;
};

// VTABLE: KNIGHTRIDER 0x00613b28
class CDaviObjectWithRefProp : public CUnk0x004da5b0 {
public:
    CDaviObjectWithRefProp();
};

// FUNCTION: KNIGHTRIDER 0x004da5b0
CDaviObjectWithRefProp::CDaviObjectWithRefProp()
{
}

class CUnk0x00532140 {
public:
    CUnk0x00532140() { m_unk0x04 = 0; }
    virtual ~CUnk0x00532140();

    int m_unk0x04;
};

// VTABLE: KNIGHTRIDER 0x0061672c
class CMissionSettings : public CUnk0x00532140 {
public:
    CMissionSettings();
};

// FUNCTION: KNIGHTRIDER 0x00532140
CMissionSettings::CMissionSettings()
{
}

class CUnk0x0053a290 {
public:
    CUnk0x0053a290() { m_unk0x04 = 0; }
    virtual ~CUnk0x0053a290();

    int m_unk0x04;
};

// VTABLE: KNIGHTRIDER 0x00616a18
class CFixedRecordType : public CUnk0x0053a290 {
public:
    CFixedRecordType();
};

// FUNCTION: KNIGHTRIDER 0x0053a290
CFixedRecordType::CFixedRecordType()
{
}

class CUnk0x0053a590 {
public:
    CUnk0x0053a590() { m_unk0x04 = 0; }
    virtual ~CUnk0x0053a590();

    int m_unk0x04;
};

// VTABLE: KNIGHTRIDER 0x00616a24
class CAppGameDataRules : public CUnk0x0053a590 {
public:
    CAppGameDataRules();
};

// FUNCTION: KNIGHTRIDER 0x0053a590
CAppGameDataRules::CAppGameDataRules()
{
}

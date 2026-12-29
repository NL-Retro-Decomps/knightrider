// Constructors that pass their two arguments on to the base, and clear at most one member. The class names are
// the game's (from its RTTI). Members, argument types and padding are ours, and classes between a class and
// the named base are left out.

// The constructors call each other in the program.
#pragma auto_inline(off)

class CBattleVehicleType;
class CGeneralVehicleType;
class CEffectDummyType;
class CEffectRealTimeEnvMapType;

class CDaviMenuWindow {
public:
    CDaviMenuWindow(void* p_unk, void* p_type);
    virtual ~CDaviMenuWindow();

    char m_unk0x04[0x284];
};

// VTABLE: KNIGHTRIDER 0x0061596c
class CRaceMenuWindowBase : public CDaviMenuWindow {
public:
    CRaceMenuWindowBase(void* p_unk, void* p_type);
    virtual ~CRaceMenuWindowBase();
};

// FUNCTION: KNIGHTRIDER 0x0051ded0
CRaceMenuWindowBase::CRaceMenuWindowBase(void* p_unk, void* p_type) : CDaviMenuWindow(p_unk, p_type)
{
}

// As form_bases.h has it; the constructor is here because it takes the one above.
// VTABLE: KNIGHTRIDER 0x00615884
class CRaceMenuWindow : public CRaceMenuWindowBase {
public:
    CRaceMenuWindow(void* p_unk, void* p_type);

    int m_unk0x288;
    int m_unk0x28c;
};

// FUNCTION: KNIGHTRIDER 0x0051dd50
CRaceMenuWindow::CRaceMenuWindow(void* p_unk, void* p_type)
    : CRaceMenuWindowBase(p_unk, p_type), m_unk0x288(0), m_unk0x28c(0)
{
}

// VTABLE: KNIGHTRIDER 0x006155dc
class CRaceMenuRequester : public CRaceMenuWindowBase {
public:
    CRaceMenuRequester(void* p_unk, void* p_type);
    virtual ~CRaceMenuRequester();

    int m_unk0x288;
};

// FUNCTION: KNIGHTRIDER 0x0051c930
CRaceMenuRequester::CRaceMenuRequester(void* p_unk, void* p_type) : CRaceMenuWindowBase(p_unk, p_type), m_unk0x288(0)
{
}

class CGeneralVehicle {
public:
    CGeneralVehicle(void* p_unk, CGeneralVehicleType* p_type);
    virtual ~CGeneralVehicle();
};

// STUB: KNIGHTRIDER 0x00422450
CGeneralVehicle::CGeneralVehicle(void* p_unk, CGeneralVehicleType* p_type)
{
}

// VTABLE: KNIGHTRIDER 0x0060fbe4
class CBattleVehicle : public CGeneralVehicle {
public:
    CBattleVehicle(void* p_unk, CBattleVehicleType* p_type);
    virtual ~CBattleVehicle();
};

// FUNCTION: KNIGHTRIDER 0x0043a030
CBattleVehicle::CBattleVehicle(void* p_unk, CBattleVehicleType* p_type) : CGeneralVehicle(p_unk, reinterpret_cast<CGeneralVehicleType*>(p_type))
{
}

class CEffect {
public:
    CEffect(void* p_unk, void* p_type);
    virtual ~CEffect();

    char m_unk0x04[0xd0];
};

// STUB: KNIGHTRIDER 0x004e9000
CEffect::CEffect(void* p_unk, void* p_type)
{
}

// VTABLE: KNIGHTRIDER 0x00614448
class CEffectDummy : public CEffect {
public:
    CEffectDummy(void* p_unk, CEffectDummyType* p_type);
    virtual ~CEffectDummy();
};

// FUNCTION: KNIGHTRIDER 0x004efa70
CEffectDummy::CEffectDummy(void* p_unk, CEffectDummyType* p_type) : CEffect(p_unk, p_type)
{
}

// VTABLE: KNIGHTRIDER 0x0061480c
class CEffectRealTimeEnvMap : public CEffect {
public:
    CEffectRealTimeEnvMap(void* p_unk, CEffectRealTimeEnvMapType* p_type);
    virtual ~CEffectRealTimeEnvMap();

    int m_unk0xd4;
};

// FUNCTION: KNIGHTRIDER 0x004f9670
CEffectRealTimeEnvMap::CEffectRealTimeEnvMap(void* p_unk, CEffectRealTimeEnvMapType* p_type) : CEffect(p_unk, p_type), m_unk0xd4(0)
{
}

class CDaviGameObjectEntity {
public:
    CDaviGameObjectEntity(void* p_unk, void* p_type);
    virtual ~CDaviGameObjectEntity();

    char m_unk0x04[0xc8];
};

// STUB: KNIGHTRIDER 0x004b9ca0
CDaviGameObjectEntity::CDaviGameObjectEntity(void* p_unk, void* p_type)
{
}

// VTABLE: KNIGHTRIDER 0x00613fd4
class CRaceGameObjectEntity : public CDaviGameObjectEntity {
public:
    CRaceGameObjectEntity(void* p_unk, void* p_type);
    virtual ~CRaceGameObjectEntity();

    int m_unk0xcc;
};

// FUNCTION: KNIGHTRIDER 0x004e7ec0
CRaceGameObjectEntity::CRaceGameObjectEntity(void* p_unk, void* p_type) : CDaviGameObjectEntity(p_unk, p_type), m_unk0xcc(0)
{
}

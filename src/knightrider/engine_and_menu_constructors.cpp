// Small constructors. The class names with a virtual table are the game's (from its RTTI, data/classes.tsv). The
// base classes only stand for where a member is set; their names, and those of all members, are ours.

// The base's constructor is the engine's.
class CUnkSceneBase0x0056aab0 {
public:
    CUnkSceneBase0x0056aab0();
    virtual ~CUnkSceneBase0x0056aab0();

    char m_unk0x04[0xe0 - 0x04];
};

struct CUnkZeroPointer {
    CUnkZeroPointer() : m_object(0) {}

    void* m_object; // 0x00
};

class NiDaviPhysicsStreamable : public CUnkSceneBase0x0056aab0 {
public:
    NiDaviPhysicsStreamable();
    virtual ~NiDaviPhysicsStreamable();

    CUnkZeroPointer m_unk0xe0; // 0xe0
};

// FUNCTION: KNIGHTRIDER 0x004d1e00
NiDaviPhysicsStreamable::NiDaviPhysicsStreamable()
{
}

class CUnkScoresBase {
public:
    CUnkScoresBase(); // 0x0053a700
    virtual ~CUnkScoresBase();

    int m_unk0x04; // 0x04
};

struct CUnkFourZeros {
    CUnkFourZeros() : m_unk0x00(0), m_unk0x04(0), m_unk0x08(0), m_unk0x0c(0) {}

    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
};

// VTABLE: KNIGHTRIDER 0x006166bc
class CCampaigns : public CUnkScoresBase {
public:
    CCampaigns();
    virtual ~CCampaigns();

    CUnkFourZeros m_unk0x08; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x00530c20
CCampaigns::CCampaigns()
{
}

struct CUnkZerosAndFlag {
    CUnkZerosAndFlag() : m_unk0x00(0), m_unk0x04(0), m_unk0x08(0), m_unk0x0c(false) {}

    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
    bool m_unk0x0c;
};

// VTABLE: KNIGHTRIDER 0x00616734
class CSecrets : public CUnkScoresBase {
public:
    CSecrets();
    virtual ~CSecrets();

    CUnkZerosAndFlag m_unk0x08; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x00532150
CSecrets::CSecrets()
{
}

class CUnkNiBase {
public:
    CUnkNiBase(); // 0x0058c0f0
    virtual ~CUnkNiBase();

    char m_unk0x04[0x14 - 0x04];
};

// VTABLE: KNIGHTRIDER 0x0060e518
class NiProperty : public CUnkNiBase {
public:
    NiProperty();
    virtual ~NiProperty();

    unsigned short m_flags; // 0x14
};

// FUNCTION: KNIGHTRIDER 0x00403de0
NiProperty::NiProperty()
{
    m_flags = 0;
}

class IVP_SurfaceManager {
public:
    IVP_SurfaceManager() {}
    virtual ~IVP_SurfaceManager();
};

class IVP_SurfaceManager_Polygon : public IVP_SurfaceManager {
public:
    IVP_SurfaceManager_Polygon(void* p_surface) { m_surface = p_surface; }
    virtual ~IVP_SurfaceManager_Polygon();

    void* m_surface; // 0x04
};

void* Unk0x005ceec0(void* p_data);

class CUnkSurfaceOwner {
public:
    void Unk0x004cb160(void* p_surface);
    IVP_SurfaceManager_Polygon* Unk0x004cb1c0(void* p_data);

    char m_unk0x00[0x0c];
    IVP_SurfaceManager_Polygon* m_manager; // 0x0c
    void* m_surface;                       // 0x10
};

// FUNCTION: KNIGHTRIDER 0x004cb160
void CUnkSurfaceOwner::Unk0x004cb160(void* p_surface)
{
    m_manager = new IVP_SurfaceManager_Polygon(p_surface);
    m_surface = p_surface;
}

// FUNCTION: KNIGHTRIDER 0x004cb1c0
IVP_SurfaceManager_Polygon* CUnkSurfaceOwner::Unk0x004cb1c0(void* p_data)
{
    void* surface = Unk0x005ceec0(p_data);
    IVP_SurfaceManager_Polygon* manager = new IVP_SurfaceManager_Polygon(surface);
    m_surface = surface;
    return manager;
}

struct CUnkMotionTemplate {
    char m_unk0x00[0x20];
    float m_unk0x20; // 0x20
};

struct CUnkSize {
    void Set(float p_x, float p_y, float p_z)
    {
        m_x = p_x;
        m_y = p_y;
        m_z = p_z;
    }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

class IVP_Controller_Motion {
public:
    IVP_Controller_Motion(void* p_object, const CUnkMotionTemplate* p_template); // 0x004412b0
    virtual ~IVP_Controller_Motion();

    char m_unk0x04[0x34 - 0x04];
};

class CPhysicalControllerMotion : public IVP_Controller_Motion {
public:
    CPhysicalControllerMotion(void* p_object, const CUnkMotionTemplate* p_template);
    virtual ~CPhysicalControllerMotion();

    CUnkSize m_size; // 0x34
    char m_unk0x40[0x60 - 0x40];
    int m_unk0x60; // 0x60
};

// FUNCTION: KNIGHTRIDER 0x004cc160
CPhysicalControllerMotion::CPhysicalControllerMotion(void* p_object, const CUnkMotionTemplate* p_template)
    : IVP_Controller_Motion(p_object, p_template)
{
    m_size.Set(0.0f, p_template->m_unk0x20, 0.0f);
    m_unk0x60 = 0;
}

class CUnkTriangleData {
public:
    CUnkTriangleData(); // 0x005ae1c0

    char m_unk0x00[0x50];
};

class CTriStrip {
public:
    CTriStrip(); // 0x005ac900
    virtual ~CTriStrip();
    void Unk0x005a38d0(CUnkTriangleData* p_data);
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x005ae1c0
CUnkTriangleData::CUnkTriangleData()
{
}

// STUB: KNIGHTRIDER 0x005a38d0
void CTriStrip::Unk0x005a38d0(CUnkTriangleData* p_data)
{
}
#pragma auto_inline(on)

class CNiDirectedTriangles : public CTriStrip {
public:
    CNiDirectedTriangles();
    virtual ~CNiDirectedTriangles();
};

// FUNCTION: KNIGHTRIDER 0x004e29f0
CNiDirectedTriangles::CNiDirectedTriangles()
{
    Unk0x005a38d0(new CUnkTriangleData);
}

class CDaviMenuControl {
public:
    CDaviMenuControl(void* p_unk, void* p_type); // 0x00491680
    virtual ~CDaviMenuControl();

    char m_unk0x04[0x21c - 0x04];
};

// VTABLE: KNIGHTRIDER 0x00611b14
class CDaviMenuControlForm : public CDaviMenuControl {
public:
    CDaviMenuControlForm(void* p_unk, void* p_type) : CDaviMenuControl(p_unk, p_type) {}
    virtual ~CDaviMenuControlForm();
};

class CDaviMenuControlFormType {
public:
    CDaviMenuControlForm* Unk0x00499750(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x00499750
CDaviMenuControlForm* CDaviMenuControlFormType::Unk0x00499750(void* p_unk)
{
    return new CDaviMenuControlForm(p_unk, this);
}

class CVehicleControllerStrategy {
public:
    CVehicleControllerStrategy(int p_unk0, int p_unk1, int p_unk2, int p_unk3, int p_unk4); // 0x0050bab0
    virtual ~CVehicleControllerStrategy();

    char m_unk0x04[0x80 - 0x04];
};

struct CUnkDriveState {
    CUnkDriveState()
        : m_unk0x00(false), m_unk0x0c(0.0f), m_unk0x10(0.0f), m_unk0x14(0.0f), m_unk0x18(0.0f)
    {
        m_unk0x04 = 1.0f;
        m_unk0x08 = 1.0f;
        m_unk0x1c = false;
    }

    bool m_unk0x00;  // 0x80
    float m_unk0x04; // 0x84
    float m_unk0x08; // 0x88
    float m_unk0x0c; // 0x8c
    float m_unk0x10; // 0x90
    float m_unk0x14; // 0x94
    float m_unk0x18; // 0x98
    bool m_unk0x1c;  // 0x9c
};

// VTABLE: KNIGHTRIDER 0x00614fcc
class CPlayerVehicleControllerStrategy : public CVehicleControllerStrategy {
public:
    CPlayerVehicleControllerStrategy(int p_unk0, int p_unk1, int p_unk2, int p_unk3, int p_unk4);
    virtual ~CPlayerVehicleControllerStrategy();

    CUnkDriveState m_state; // 0x80
};

// Does not match yet: only the place of one store differs.
// FUNCTION: KNIGHTRIDER 0x00509990
CPlayerVehicleControllerStrategy::CPlayerVehicleControllerStrategy(
    int p_unk0, int p_unk1, int p_unk2, int p_unk3, int p_unk4)
    : CVehicleControllerStrategy(p_unk0, p_unk1, p_unk2, p_unk3, p_unk4)
{
}

class PackedText {
public:
    PackedText(const char* p_text, unsigned int p_size);
    void Unk0x004e1650(const char* p_text, unsigned int p_size);
};

// FUNCTION: KNIGHTRIDER 0x004e1630
PackedText::PackedText(const char* p_text, unsigned int p_size)
{
    Unk0x004e1650(p_text, p_size);
}

struct CUnkPoolEntry16 {
    CUnkPoolEntry16(); // 0x0058eec0, small_vectors.cpp

    int m_unk0x00[4];
};

class CDaviNiPolygon {
public:
    CDaviNiPolygon();
    virtual ~CDaviNiPolygon();

    CUnkZeroPointer m_unk0x04; // 0x04
    char m_unk0x08[0x10 - 0x08];
    CUnkPoolEntry16 m_entry; // 0x10
};

// FUNCTION: KNIGHTRIDER 0x00602d80
CDaviNiPolygon::CDaviNiPolygon()
{
}

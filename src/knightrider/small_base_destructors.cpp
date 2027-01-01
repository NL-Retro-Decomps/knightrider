// The destructor of CPhysicalRayController. The class name is the game's (from its RTTI); the other names are
// ours.

// The first base, named after the destructor that this one ends in.
class CUnkBase0x005f7280 {
public:
    CUnkBase0x005f7280(void* p_unk0, void* p_unk1); // at 0x005f7460
    virtual ~CUnkBase0x005f7280(); // at 0x005f7280
    virtual void V00(int p_unk);
};

class __declspec(novtable) CUnkRayListener {
public:
    virtual void V00(int p_unk);
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual ~CUnkRayListener() {} // vtable+0x18
};

struct CUnkRayRow {
    CUnkRayRow(); // at 0x0056de60

    float m_unk0x00[4];
};

// The CUnkEngineMatrix3 of physvehicle_rays.cpp.
struct CUnkRayMatrix {
    CUnkRayMatrix() {}

    void Unk0x00445360(); // the engine's: makes it the identity

    CUnkRayRow m_rows[3];
};

struct CUnkRayPoint {
    void Set(float p_x, float p_y, float p_z)
    {
        x = p_x;
        y = p_y;
        z = p_z;
    }

    float x;
    float y;
    float z;
    float m_unk0x0c;
};

struct CUnkHitObject;
class CUnkRayWheel;

// physvehicle_rays.cpp has the methods that use the members.
// VTABLE: KNIGHTRIDER 0x006136c8 CUnkBase0x005f7280
// VTABLE: KNIGHTRIDER 0x006136a8 CUnkRayListener
class CPhysicalRayController : public CUnkBase0x005f7280, public CUnkRayListener {
public:
    CPhysicalRayController(void* p_unk0, void* p_unk1, CUnkRayWheel** p_wheels);
    virtual ~CPhysicalRayController();
    virtual void V00(int p_unk);

    char m_unk0x08[0x720 - 0x08];
    void* m_unk0x720[4];
    CUnkHitObject* m_objects[4]; // 0x730
    CUnkRayWheel* m_wheels[4];   // 0x740
    CUnkRayPoint m_ends[4];      // 0x750
    CUnkRayMatrix m_places[4];   // 0x790
    int m_unk0x850;
};

#pragma auto_inline(off)

// LIBRARY: KNIGHTRIDER 0x005f7460
// CUnkBase0x005f7280::CUnkBase0x005f7280

CUnkBase0x005f7280::CUnkBase0x005f7280(void* p_unk0, void* p_unk1)
{
}

// LIBRARY: KNIGHTRIDER 0x0056de60
// CUnkRayRow::CUnkRayRow

CUnkRayRow::CUnkRayRow()
{
}

// LIBRARY: KNIGHTRIDER 0x00445360
// CUnkRayMatrix::Unk0x00445360

void CUnkRayMatrix::Unk0x00445360()
{
}

// FUNCTION: KNIGHTRIDER 0x004cd640
CPhysicalRayController::CPhysicalRayController(void* p_unk0, void* p_unk1, CUnkRayWheel** p_wheels)
    : CUnkBase0x005f7280(p_unk0, p_unk1), m_unk0x850(2)
{
    for (int i = 0; i < 4; i++) {
        m_unk0x720[i] = 0;
        m_objects[i] = 0;
        m_wheels[i] = *p_wheels++;
        m_ends[i].Set(0.0f, 0.0f, 0.0f);
        m_places[i].Unk0x00445360();
    }
}

// STUB: KNIGHTRIDER 0x005f7280
CUnkBase0x005f7280::~CUnkBase0x005f7280()
{
}

// FUNCTION: KNIGHTRIDER 0x004cd5c0
CPhysicalRayController::~CPhysicalRayController()
{
}

// name guessed. Slot 0 of the CUnkRayListener vtable: called through the second base, so
// this points at that subobject, 4 bytes into the object; deletes through the first base.
// FUNCTION: KNIGHTRIDER 0x004cd5e0
void CPhysicalRayController::V00(int p_unk)
{
    delete reinterpret_cast<CUnkBase0x005f7280*>(reinterpret_cast<char*>(this) - 4);
}

// SYNTHETIC: KNIGHTRIDER 0x004cd620
// CPhysicalRayController::`scalar deleting destructor'

// The same, called through the second base: the compiler writes it, and it moves the object back first.
// SYNTHETIC: KNIGHTRIDER 0x004d2710
// ??_ECPhysicalRayController@@W3AEPAXI@Z

// Unclaimed stubs for the V00 declarations above.
void CUnkBase0x005f7280::V00(int p_unk)
{
}

void CUnkRayListener::V00(int p_unk)
{
}

void CUnkRayListener::V04()
{
}

void CUnkRayListener::V08()
{
}

void CUnkRayListener::V0c()
{
}

void CUnkRayListener::V10()
{
}

void CUnkRayListener::V14()
{
}

#pragma auto_inline(on)

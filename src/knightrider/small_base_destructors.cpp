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
};

struct CUnkRayRow {
    CUnkRayRow(); // at 0x0056de60

    float m_unk0x00[4];
};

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

// VTABLE: KNIGHTRIDER 0x006136c8 CUnkBase0x005f7280
// VTABLE: KNIGHTRIDER 0x006136a8 CUnkRayListener
class CPhysicalRayController : public CUnkBase0x005f7280, public CUnkRayListener {
public:
    CPhysicalRayController(void* p_unk0, void* p_unk1, const float* p_lengths);
    virtual ~CPhysicalRayController();
    virtual void V00(int p_unk);

    char m_unk0x08[0x720 - 0x08];
    float m_unk0x720[4];
    float m_unk0x730[4];
    float m_lengths[4];         // 0x740
    CUnkRayPoint m_unk0x750[4];
    CUnkRayMatrix m_unk0x790[4];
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
CPhysicalRayController::CPhysicalRayController(void* p_unk0, void* p_unk1, const float* p_lengths)
    : CUnkBase0x005f7280(p_unk0, p_unk1), m_unk0x850(2)
{
    for (int i = 0; i < 4; i++) {
        m_unk0x720[i] = 0.0f;
        m_unk0x730[i] = 0.0f;
        m_lengths[i] = *p_lengths++;
        m_unk0x750[i].Set(0.0f, 0.0f, 0.0f);
        m_unk0x790[i].Unk0x00445360();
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

// Unclaimed stubs for the V00 declarations above.
void CUnkBase0x005f7280::V00(int p_unk)
{
}

void CUnkRayListener::V00(int p_unk)
{
}

#pragma auto_inline(on)

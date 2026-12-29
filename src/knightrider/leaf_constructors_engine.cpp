// Constructors of the sound engine, the vehicle motion recorder and the toggle presence type, and a destructor of
// two counted members. CSndEngine, CVehicleMotionRecorder and CGOTogglePresenceType are the game's names (from its
// RTTI); the other names and all member names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class MemoryBlock {
public:
    MemoryBlock();

    int m_unk0x00[3];
};

// VTABLE: KNIGHTRIDER 0x00613980
class CSndEngine {
public:
    CSndEngine();
    virtual ~CSndEngine();

    MemoryBlock m_unk0x04;
    MemoryBlock m_unk0x10;
    int m_unk0x1c;
    int m_unk0x20;
    int m_unk0x24;
    int m_unk0x28;
    int m_unk0x2c;
    int m_unk0x30;
    int m_unk0x34;
    bool m_unk0x38;
    char m_unk0x39[0x13];
    bool m_unk0x4c;
};

// FUNCTION: KNIGHTRIDER 0x004d2720
CSndEngine::CSndEngine()
    : m_unk0x1c(0), m_unk0x20(0), m_unk0x24(0), m_unk0x28(0), m_unk0x2c(0), m_unk0x30(0), m_unk0x34(100),
      m_unk0x38(true), m_unk0x4c(false)
{
}

class CLeaf0x00439ae0 {
public:
    CLeaf0x00439ae0* Unk0x00439ae0(int p_unk);
};

extern const int g_unk0x0060e3c8;

struct CUnkRecorderTrack {
    CUnkRecorderTrack(int p_unk) { reinterpret_cast<CLeaf0x00439ae0*>(this)->Unk0x00439ae0(p_unk); }

    int m_unk0x00[7];
};

// VTABLE: KNIGHTRIDER 0x0060fb8c
class CVehicleMotionRecorder {
public:
    CVehicleMotionRecorder();
    virtual ~CVehicleMotionRecorder();

    bool m_unk0x04;
    bool m_unk0x05;
    CUnkRecorderTrack m_unk0x08;
    int m_unk0x24;
    int m_unk0x28;
    int m_unk0x2c;
    int m_unk0x30;
    bool m_unk0x34;
    bool m_unk0x35;
    float m_unk0x38;
};

// FUNCTION: KNIGHTRIDER 0x004393c0
CVehicleMotionRecorder::CVehicleMotionRecorder()
    : m_unk0x04(false), m_unk0x05(false), m_unk0x08(g_unk0x0060e3c8), m_unk0x24(0), m_unk0x28(0), m_unk0x2c(0),
      m_unk0x30(0), m_unk0x34(true), m_unk0x35(true), m_unk0x38(1.0f)
{
}

class CAppGameObjectDedicatedType {
public:
    CAppGameObjectDedicatedType(const DaviString& p_name, CDaviRCPtr<CDaviRC> p_data);
    virtual ~CAppGameObjectDedicatedType();

    char m_unk0x04[0x74];
};

// VTABLE: KNIGHTRIDER 0x0060fa58
class CGOTogglePresenceType : public CAppGameObjectDedicatedType {
public:
    CGOTogglePresenceType(CDaviRC* p_data);
    virtual ~CGOTogglePresenceType();
};

// FUNCTION: KNIGHTRIDER 0x004360d0
CGOTogglePresenceType::CGOTogglePresenceType(CDaviRC* p_data) : CAppGameObjectDedicatedType("TogglePresence", p_data)
{
}

class CUnkPlainCounted {
public:
    virtual ~CUnkPlainCounted();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkCountedPair0x0043d240 {
    ~CUnkCountedPair0x0043d240();

    int m_unk0x00;
    CDaviRCPtr<CDaviRC> m_first;          // 0x04
    CDaviRCPtr<CUnkPlainCounted> m_second; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x0043d240
CUnkCountedPair0x0043d240::~CUnkCountedPair0x0043d240()
{
}

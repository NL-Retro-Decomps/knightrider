// Constructors of the sound engine, the vehicle motion recorder and the toggle presence type, and a destructor of
// two counted members. CSndEngine, CVehicleMotionRecorder and CGOTogglePresenceType are the game's names (from its
// RTTI); the other names and all member names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "davi_array.h"
#include "zeroed.h"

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
    CUnkZeroed<int> m_unk0x1c;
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
    : m_unk0x20(0), m_unk0x24(0), m_unk0x28(0), m_unk0x2c(0), m_unk0x30(0), m_unk0x34(100),
      m_unk0x38(true), m_unk0x4c(false)
{
}

extern const float g_unk0x0060e3c8; // 0.2: the time between two samples

class CVehicleMotionBuffer {
public:
    CVehicleMotionBuffer(float p_interval);

    int m_unk0x00[7];
};

// VTABLE: KNIGHTRIDER 0x0060fb8c
class CVehicleMotionRecorder {
public:
    CVehicleMotionRecorder();
    virtual ~CVehicleMotionRecorder();

    bool m_recording;              // 0x04
    bool m_playing;                // 0x05
    CVehicleMotionBuffer m_buffer; // 0x08
    float m_recordedAt;            // 0x24
    float m_recordTime;            // 0x28
    float m_playedAt;              // 0x2c
    float m_playTime;              // 0x30
    bool m_recordStart;            // 0x34
    bool m_playStart;              // 0x35
    float m_playSpeed;             // 0x38
};

// FUNCTION: KNIGHTRIDER 0x004393c0
CVehicleMotionRecorder::CVehicleMotionRecorder()
    : m_recording(false), m_playing(false), m_buffer(g_unk0x0060e3c8), m_recordedAt(0.0f), m_recordTime(0.0f),
      m_playedAt(0.0f), m_playTime(0.0f), m_recordStart(true), m_playStart(true), m_playSpeed(1.0f)
{
}

// The elements of the type's rows; their destructors are those of other classes.
class CFixedProperty : public CDaviRC {};
class CUnkAddItemC : public CDaviRC {};

struct CUnkHolderCount {
    char m_unk0x00[4];
    int m_refs; // 0x04
};

struct CUnkHolder {
    virtual void Unk0x00(int p_count); // vtable+0x00
    CUnkHolderCount* m_unk0x04;        // 0x04
};

class CUnkAttached {
public:
    virtual ~CUnkAttached();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs;           // 0x04
    CUnkHolder* m_holder; // 0x08
};

struct CUnkAttachedPtr {
    CUnkAttachedPtr(const CUnkAttachedPtr& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkAttachedPtr()
    {
        if (m_object) {
            CUnkHolder* holder = m_object->m_holder;
            if (holder) {
                if (holder->m_unk0x04) {
                    if (holder->m_unk0x04->m_refs - 1 == 1) {
                        holder->Unk0x00(holder->m_unk0x04->m_refs - 1);
                    }
                }
            }
        }
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkAttached* m_object; // 0x00
};

class CDaviGameObjectType {
public:
    virtual ~CDaviGameObjectType(); // game_object_types.cpp

    char m_unk0x04[0x34 - 0x04];
};

// Its destructor is the compiler's own.
class CAppGameObjectDedicatedType : public CDaviGameObjectType {
public:
    CAppGameObjectDedicatedType(const DaviString& p_name, CDaviRCPtr<CDaviRC> p_data);

    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x34; // 0x34
    int m_unk0x40;
    CDaviRCPtr<CDaviRC> m_unk0x44;                    // 0x44
    DaviArray<CUnkAttachedPtr> m_unk0x48;             // 0x48
    DaviArray<CDaviRCPtr<CUnkAddItemC> > m_unk0x54;   // 0x54
    int m_unk0x60[3];
    DaviArray<CDaviRCPtr<CUnkAddItemC> > m_unk0x6c;   // 0x6c
};

// VTABLE: KNIGHTRIDER 0x0060fa58
class CGOTogglePresenceType : public CAppGameObjectDedicatedType {
public:
    CGOTogglePresenceType(CDaviRC* p_data);
};

#pragma inline_depth(5)
// SYNTHETIC: KNIGHTRIDER 0x00436120
// CGOTogglePresenceType::`scalar deleting destructor'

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

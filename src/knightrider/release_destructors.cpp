// Deleting destructors of small classes that release what they hold, written by the compiler. NiRefObject,
// CDaviLZSSState and the classes with a table are the game's names (from its RTTI); the others are ours.

#include "davi_array.h"
#include "davi_lzss_state.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// GLOBAL: KNIGHTRIDER 0x0065d218
int g_unk0x0065d218; // the number of objects

// VTABLE: KNIGHTRIDER 0x006129a8
class NiRefObject {
public:
    NiRefObject()
    {
        m_refs = 0;
        g_unk0x0065d218++;
    }
    virtual ~NiRefObject() { g_unk0x0065d218--; }

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// SYNTHETIC: KNIGHTRIDER 0x004a9a20
// NiRefObject::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x006129a0
class NiDynamicEffectState : public NiRefObject {
public:
    NiDynamicEffectState()
    {
        m_unk0x08 = false;
        m_unk0x0c = 0;
        m_unk0x10 = 0;
        m_unk0x14 = 0;
        m_unk0x18 = 0;
        m_unk0x1c = 0;
        m_unk0x20 = 0;
    }
    virtual ~NiDynamicEffectState();

    void Unk0x00579340(void* p_effect);

    bool m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    int m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20;
};

// The engine's own.
// LIBRARY: KNIGHTRIDER 0x00579340
// NiDynamicEffectState::Unk0x00579340

#pragma auto_inline(off)
void NiDynamicEffectState::Unk0x00579340(void* p_effect)
{
}
#pragma auto_inline(on)

class CUnkEffectStateUser {
public:
    void Unk0x004a9990(void* p_effect);

    char m_unk0x00[0x24];
    CDaviRCPtr<NiDynamicEffectState> m_state; // 0x24
};

// Hands an effect to the state, which is made when the first one comes.
// FUNCTION: KNIGHTRIDER 0x004a9990
void CUnkEffectStateUser::Unk0x004a9990(void* p_effect)
{
    if (!m_state.Get()) {
        m_state = new NiDynamicEffectState;
    }
    m_state->Unk0x00579340(p_effect);
}

// The destructor of CDaviLZSSState, 0x0060a900, is in its header. This makes the compiler write it out.
#pragma inline_depth(0)
void EndLZSSState(CDaviLZSSState* p_state)
{
    p_state->CDaviLZSSState::~CDaviLZSSState();
}
#pragma inline_depth()

struct CUnkNamedPointer {
    char m_unk0x00[0x14];
    CDaviRCPtr<CDaviRC> m_object; // 0x14
};

// SYNTHETIC: KNIGHTRIDER 0x004b4130
// CUnkNamedPointer::`scalar deleting destructor'

// A row that grows destroys its old items through that function.
template class DaviArray<CUnkNamedPointer>;

struct CUnkShareCount {
    int m_unk0x00;
    int m_count; // 0x04
};

class CUnkShared {
public:
    virtual void Unk0x00(int p_flags);

    CUnkShareCount* m_uses; // 0x04
};

class CUnkSharer : public CDaviRC {
public:
    CUnkShared* m_used; // 0x08
};

// Deletes what it refers to when only this and one other still use it.
struct CUnkLastUserRef {
    ~CUnkLastUserRef()
    {
        if (m_user.Get() && m_user->m_used && m_user->m_used->m_uses && m_user->m_used->m_uses->m_count - 1 == 1) {
            m_user->m_used->Unk0x00(1);
        }
    }

    CDaviRCPtr<CUnkSharer> m_user;
};

struct CUnkKeyAndRef {
    int m_key;             // 0x00
    CUnkLastUserRef m_ref; // 0x04
};

// SYNTHETIC: KNIGHTRIDER 0x0043cae0
// CUnkKeyAndRef::`scalar deleting destructor'

// The growth rule as the original has it in this row.
template <>
inline int DaviArray<CUnkKeyAndRef>::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (m_count > extra ? m_count : extra);
    if (capacity > 0x0fffffff) {
        capacity = 0x0fffffff;
    }
    return capacity;
}

// A row that grows destroys its old items through that function.
// TEMPLATE: KNIGHTRIDER 0x0043b850
// DaviArray<CUnkKeyAndRef>::Add
template class DaviArray<CUnkKeyAndRef>;

// The engine's counted pointer, whose object does not mark its count.
class CUnkEngineObject {
public:
    virtual ~CUnkEngineObject();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkEnginePointer {
    ~CUnkEnginePointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkEngineObject* m_object;
};

struct CUnkObjectToCreate {
    CUnkEnginePointer m_object; // 0x00
    int m_unk0x04;
    CUnkLastUserRef m_ref; // 0x08
};

// SYNTHETIC: KNIGHTRIDER 0x004b6290
// CUnkObjectToCreate::`scalar deleting destructor'

// A row that grows destroys its old items through that function.
template class DaviArray<CUnkObjectToCreate>;

class NiClusterAccumulator {
public:
    virtual ~NiClusterAccumulator(); // 0x00572560
};

// VTABLE: KNIGHTRIDER 0x0060ebbc
class NiAlphaAccumulator : public NiClusterAccumulator {
public:
    NiAlphaAccumulator();
    virtual ~NiAlphaAccumulator() {}
};

// SYNTHETIC: KNIGHTRIDER 0x0041a000
// NiAlphaAccumulator::`scalar deleting destructor'

// Only so that the compiler writes the table.
NiAlphaAccumulator::NiAlphaAccumulator()
{
}

class CUnkPhysicsText {
public:
    ~CUnkPhysicsText(); // 0x00464600

    char* m_text; // 0x00
};

class IVP_Template_Object {
public:
    IVP_Template_Object();

    CUnkPhysicsText m_name; // 0x04
};

// The engine's own.
// LIBRARY: KNIGHTRIDER 0x004645b0
// IVP_Template_Object::IVP_Template_Object

#pragma auto_inline(off)
IVP_Template_Object::IVP_Template_Object()
{
}
#pragma auto_inline(on)

struct CUnkTemplatePoint {
    CUnkTemplatePoint() {}
    CUnkTemplatePoint(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x;
    float m_y;
    float m_z;
};

// VTABLE: KNIGHTRIDER 0x00613650
class CPhysicalObjectTemplate : public IVP_Template_Object {
public:
    CPhysicalObjectTemplate();
    virtual ~CPhysicalObjectTemplate() {}

    char m_unk0x08[0x58 - 0x08];
    DaviString m_unk0x58;   // 0x58
    int m_unk0x5c;          // 0x5c
    bool m_unk0x60;         // 0x60
    float m_unk0x64;        // 0x64
    int m_unk0x68;          // 0x68
    CUnkTemplatePoint m_unk0x6c; // 0x6c
    char m_unk0x78[0x9c - 0x78];
    CUnkTemplatePoint m_unk0x9c; // 0x9c
    bool m_unk0xa8;         // 0xa8
    bool m_unk0xa9;         // 0xa9
    int m_unk0xac;          // 0xac
    int m_unk0xb0;          // 0xb0
    int m_unk0xb4;          // 0xb4
    int m_unk0xb8;          // 0xb8
};

// SYNTHETIC: KNIGHTRIDER 0x004cc490
// CPhysicalObjectTemplate::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x004cc400
CPhysicalObjectTemplate::CPhysicalObjectTemplate()
{
    m_unk0x64 = 1.0f;
    m_unk0x68 = 0;
    m_unk0x60 = false;
    m_unk0x6c = CUnkTemplatePoint(0.0f, 0.0f, 0.0f);
    m_unk0x9c = CUnkTemplatePoint(0.0f, 0.0f, 0.0f);
    m_unk0xac = 0;
    m_unk0xb0 = 0;
    m_unk0xa8 = false;
    m_unk0xa9 = false;
    m_unk0xb4 = 0;
    m_unk0xb8 = 0;
}

// VTABLE: KNIGHTRIDER 0x00613738
class CPhysicalVehicleTemplate : public CPhysicalObjectTemplate {
public:
    CPhysicalVehicleTemplate();
    virtual ~CPhysicalVehicleTemplate() {}

    CPhysicalObjectTemplate m_unk0xbc;
    CPhysicalObjectTemplate m_unk0x178;
    CPhysicalObjectTemplate m_unk0x234;
    CPhysicalObjectTemplate m_unk0x2f0;
};

// SYNTHETIC: KNIGHTRIDER 0x004cf100
// CPhysicalVehicleTemplate::`scalar deleting destructor'

// Only so that the compiler writes the table.
CPhysicalVehicleTemplate::CPhysicalVehicleTemplate()
{
}

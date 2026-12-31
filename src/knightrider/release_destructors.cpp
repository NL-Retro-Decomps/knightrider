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
    NiRefObject();
    virtual ~NiRefObject() { g_unk0x0065d218--; }
};

// SYNTHETIC: KNIGHTRIDER 0x004a9a20
// NiRefObject::`scalar deleting destructor'

NiRefObject::NiRefObject()
{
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
    CUnkPhysicsText();  // 0x004645b0
    ~CUnkPhysicsText(); // 0x00464600

    char* m_text; // 0x00
};

class IVP_Template_Object {
public:
    CUnkPhysicsText m_name; // 0x04
};

// Three numbers.
struct CUnkTemplatePoint {
    CUnkTemplatePoint() {}
    CUnkTemplatePoint(float p_x, float p_y, float p_z) : x(p_x), y(p_y), z(p_z) {}
    void operator=(const CUnkTemplatePoint& p_other)
    {
        x = p_other.x;
        y = p_other.y;
        z = p_other.z;
    }

    float x;
    float y;
    float z;
};

// VTABLE: KNIGHTRIDER 0x00613650
class CPhysicalObjectTemplate : public IVP_Template_Object {
public:
    CPhysicalObjectTemplate();
    virtual ~CPhysicalObjectTemplate() {}

    char m_unk0x08[0x58 - 0x08];
    DaviString m_unk0x58; // 0x58
    char m_unk0x5c[0x60 - 0x5c];
    bool m_unk0x60;
    float m_unk0x64;
    int m_unk0x68;
    CUnkTemplatePoint m_unk0x6c;
    char m_unk0x78[0x9c - 0x78];
    CUnkTemplatePoint m_unk0x9c;
    bool m_unk0xa8;
    bool m_unk0xa9;
    int m_unk0xac;
    int m_unk0xb0;
    int m_unk0xb4;
    int m_unk0xb8;
};

// SYNTHETIC: KNIGHTRIDER 0x004cc490
// CPhysicalObjectTemplate::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x004cc400
CPhysicalObjectTemplate::CPhysicalObjectTemplate()
{
    m_unk0x6c = CUnkTemplatePoint(0.0f, 0.0f, 0.0f);
    m_unk0x68 = 0;
    m_unk0x60 = false;
    m_unk0x9c = CUnkTemplatePoint(0.0f, 0.0f, 0.0f);
    m_unk0xac = 0;
    m_unk0xb0 = 0;
    m_unk0xa8 = false;
    m_unk0xa9 = false;
    m_unk0xb4 = 0;
    m_unk0xb8 = 0;
    m_unk0x64 = 1.0f;
}

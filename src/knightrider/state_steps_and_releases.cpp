// One step of a vehicle's update state, a flag that is read from a file and the release of a pooled reference.
// CVehicleUpdateState is the game's name (from its RTTI) and is not declared here; the names below are ours.

#include "davi_memory.h"
#include "davi_string.h"

#pragma auto_inline(off)

class CUnkPooledObject {
public:
    virtual ~CUnkPooledObject();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkPooledReference {
    ~CUnkPooledReference()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkPooledObject* m_object; // 0x00
    int m_value;                // 0x04
};

// FUNCTION: KNIGHTRIDER 0x005182c0
void Unk0x005182c0(CUnkPooledReference* p_reference)
{
    if (p_reference) {
        p_reference->~CUnkPooledReference();
        DaviMemory::Get()->Free(p_reference, sizeof(CUnkPooledReference));
    }
}

DaviString Unk0x0048e3d0(void* p_unk, const char* p_section, const char* p_key, const char* p_default);

// FUNCTION: KNIGHTRIDER 0x00513560
bool Unk0x00513560(void* p_unk)
{
    return Unk0x0048e3d0(p_unk, "General", "Morphable", "0").ToBool();
}

class CUnk0x004ffb60 {
public:
    bool Unk0x004ffb60(); // leaf_methods_searches.cpp
};

class CUnkStepPart {
public:
    void Unk0x005068b0(int p_kind, int p_unk, int p_value);
};

// STUB: KNIGHTRIDER 0x005068b0
void CUnkStepPart::Unk0x005068b0(int p_kind, int p_unk, int p_value)
{
}

struct CUnkStepSource {
    char m_unk0x00[0x40];
    int m_kind; // 0x40
    char m_unk0x44[0x94 - 0x44];
    bool m_has; // 0x94
    char m_unk0x95[3];
    void* m_object; // 0x98
    char m_unk0x9c[0xd0 - 0x9c];
    CUnkStepPart* m_part; // 0xd0

    void* Object() const { return m_has ? m_object : 0; }
};

class CUnkStepped {
public:
    bool Unk0x00515be0(int p_value);
    void Unk0x00515500(void* p_object);
    float Time() const { return m_time; }

    char m_unk0x00[0x24];
    float m_time; // 0x24
    char m_unk0x28[0x38 - 0x28];
    CUnkStepSource* m_source; // 0x38
    char m_unk0x3c[4];
    int m_state; // 0x40
    float m_done; // 0x44
};

// STUB: KNIGHTRIDER 0x00515500
void CUnkStepped::Unk0x00515500(void* p_object)
{
}

// FUNCTION: KNIGHTRIDER 0x00515be0
bool CUnkStepped::Unk0x00515be0(int p_value)
{
    CUnkStepPart* part = m_source->m_part;
    if (!reinterpret_cast<CUnk0x004ffb60*>(part)->Unk0x004ffb60()) {
        if (m_state == -1) {
            return false;
        }
        if (m_state == 1 && m_time != m_done) {
            part->Unk0x005068b0(m_source->m_kind, 1, p_value);
            if (m_done == -1.0f) {
                Unk0x00515500(m_source->Object());
            }
            m_done = Time();
        }
    }
    return true;
}

struct CUnkNothing {};

struct CUnkHeldObject {
    int m_unk0x00;
    int m_refs; // 0x04
};

struct CUnkHold {
    CUnkHold(const CUnkHold& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->m_refs++;
        }
    }

    CUnkHeldObject* m_object; // 0x00
};

struct CUnkKeyed : public CUnkNothing {
    CUnkKeyed(const CUnkKeyed& p_other);

    CUnkHold m_hold; // 0x00
    int m_value;     // 0x04
};

// FUNCTION: KNIGHTRIDER 0x00518050
CUnkKeyed::CUnkKeyed(const CUnkKeyed& p_other) : CUnkNothing(p_other), m_hold(p_other.m_hold), m_value(p_other.m_value)
{
}

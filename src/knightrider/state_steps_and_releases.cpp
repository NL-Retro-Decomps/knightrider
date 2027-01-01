// One step of a vehicle's update state, a flag that is read from a file and the release of a pooled reference.
// CVehicleUpdateState is the game's name (from its RTTI) and is not declared here; the names below are ours.

#include "davi_memory.h"
#include "davi_string.h"

#include <string.h>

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

class CUnk0x00502af0 {
public:
    CUnk0x00502af0(); // leaf_methods_three.cpp

    char m_unk0x00[0x04];
    bool m_unk0x04;
    char m_unk0x05[0x1c - 0x05];
};

extern CUnk0x00502af0* g_unk0x0065bcc8; // twin_copies.cpp

inline CUnk0x00502af0* Options()
{
    if (!g_unk0x0065bcc8) {
        g_unk0x0065bcc8 = new CUnk0x00502af0;
    }
    return g_unk0x0065bcc8;
}

class CUnkTwoSwitches {
public:
    bool Unk0x00506050() const; // tiny_methods2.cpp
};

class CUnkLamps {
public:
    void Unk0x004ba890(bool p_on); // tiny_calls2.cpp
};

class CUnk0x004bcf10 {
public:
    void Unk0x004bcf10(int p_unk); // small_methods.cpp
};

class CUnkStepPart {
public:
    void Unk0x005068b0(int p_kind, bool p_unk, int p_value);

    char m_unk0x00[0xc8];
    int m_mode; // 0xc8
    char m_unk0xcc[0x1ac - 0xcc];
    CUnkLamps** m_lamps; // 0x1ac
    int m_count;         // 0x1b0
};

// Switches the lamps by the state, and steps them.
// Does not match yet: the branches are merged further here.
// FUNCTION: KNIGHTRIDER 0x005068b0
void CUnkStepPart::Unk0x005068b0(int p_kind, bool p_unk, int p_value)
{
    if (Options()->m_unk0x04) {
        for (int i = 0; i < m_count; i++) {
            int mode = reinterpret_cast<CUnkTwoSwitches*>(this)->Unk0x00506050() && p_unk ? 1 : 2;
            if (mode != m_mode) {
                m_mode = mode;
                if (mode == 1) {
                    m_lamps[i]->Unk0x004ba890(true);
                    reinterpret_cast<CUnk0x004bcf10*>(m_lamps[i])->Unk0x004bcf10(p_value);
                }
                else {
                    m_lamps[i]->Unk0x004ba890(false);
                    reinterpret_cast<CUnk0x004bcf10*>(m_lamps[i])->Unk0x004bcf10(p_value);
                }
            }
            else if (mode == 1) {
                reinterpret_cast<CUnk0x004bcf10*>(m_lamps[i])->Unk0x004bcf10(p_value);
            }
        }
    }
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

struct CUnkNodeKind {
    const char* m_name;
    const CUnkNodeKind* m_base;
};

// A node of the engine's tree, as far as the walk shows it.
class CUnkWalkedNode {
public:
    virtual ~CUnkWalkedNode();
    virtual const CUnkNodeKind* GetType() const; // vtable+0x04

    bool IsKindOf(const void* p_type) const
    {
        for (const CUnkNodeKind* type = GetType(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }

    int m_refs; // 0x04
    char m_unk0x08[0xe4 - 0x08];
    CUnkWalkedNode** m_children; // 0xe4: of a group
    int m_unk0xe8;
    unsigned int m_count; // 0xec
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp

static inline CUnkWalkedNode* CastGroup(CUnkWalkedNode* p_node)
{
    return p_node ? (p_node->IsKindOf(&g_unk0x0065cdb0) ? p_node : 0) : 0;
}

class CUnk0x004820c0 {
public:
    int Unk0x004820c0(); // trivial_methods.cpp: the name
};

static inline void ReleaseNode(CUnkWalkedNode* p_node)
{
    if (--p_node->m_refs == 0) {
        delete p_node;
    }
}

// The counted pointer the object keeps its shadow in.
class CUnkShadowQuad {
public:
    void operator=(CUnkWalkedNode* p_node)
    {
        if (p_node) {
            p_node->m_refs++;
        }
        if (m_node) {
            ReleaseNode(m_node);
        }
        m_node = p_node;
    }

    CUnkWalkedNode* m_node;
};

class CUnkStepped {
public:
    bool Unk0x00515be0(int p_value);
    bool Unk0x00515500(void* p_object);
    float Time() const { return m_time; }

    char m_unk0x00[0x24];
    float m_time; // 0x24
    char m_unk0x28[0x38 - 0x28];
    CUnkStepSource* m_source; // 0x38
    char m_unk0x3c[4];
    int m_state; // 0x40
    float m_done; // 0x44
};

// FUNCTION: KNIGHTRIDER 0x00515500
bool CUnkStepped::Unk0x00515500(void* p_object)
{
    CUnkWalkedNode* node = static_cast<CUnkWalkedNode*>(p_object);
    DaviString name(reinterpret_cast<const char*>(static_cast<CUnk0x004820c0*>(p_object)->Unk0x004820c0()));
    if (!_strcmpi(name.Text(), "shadowquad")) {
        *reinterpret_cast<CUnkShadowQuad*>(reinterpret_cast<char*>(this) + 0x64) = node;
        return true;
    }
    CUnkWalkedNode* group = CastGroup(node);
    if (group) {
        for (unsigned int i = 0; i < group->m_count; i++) {
            if (group->m_children[i] && Unk0x00515500(group->m_children[i])) {
                return true;
            }
        }
    }
    return false;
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

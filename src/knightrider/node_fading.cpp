// Sets a value of a property on the children of a node. All names but the Davi ones are ours. LIKELY it is how
// see-through they are.

#include "davi_memory.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// GLOBAL: KNIGHTRIDER 0x0065cc48
int g_unk0x0065cc48; // the type of the property

struct CUnkNiType {
    const char* m_name;
    const CUnkNiType* m_base;
};

class CUnkFadeProperty {
public:
    virtual ~CUnkFadeProperty();
    virtual const CUnkNiType* V04() const;
    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }
    bool IsKindOf(const void* p_type) const
    {
        for (const CUnkNiType* type = V04(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }
    CUnkFadeProperty();
    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }
    void SetValue(float p_value)
    {
        m_value = p_value;
        m_changes++;
    }
    int m_refs;
    char m_unk0x08[0x50 - 8];
    float m_value;
    int m_changes;
    int m_unk0x58;
};

inline CUnkFadeProperty* Cast(const void* p_type, CUnkFadeProperty* p_object)
{
    return p_object ? (p_object->IsKindOf(p_type) ? p_object : 0) : 0;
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
    int m_refs;
};

class CUnkCarriedSet {
public:
    void Unk0x0043b270(CDaviRCPtr<CUnkPlainCounted> p_value);
    void* m_a;
    void* m_b;
};

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b1f0();
};

struct CUnkWalkControl;

class CUnkWalkThing {
public:
    CUnkWalkControl* Unk0x0056ae80(int p_kind);
};

class CUnkFadedNode {
public:
    CUnkFadeProperty* Property(int p_kind)
    {
        return reinterpret_cast<CUnkFadeProperty*>(reinterpret_cast<CUnkWalkThing*>(this)->Unk0x0056ae80(p_kind));
    }
    char m_unk0x00[0xbc];
    CUnkCarriedSet m_set;
    char m_unk0xc4[0xe4 - 0xc4];
    CUnkFadedNode** m_children;
    int m_unk0xe8;
    int m_count;
    int m_used;
};

struct CUnkFadedObject {
    CUnkFadedNode* Node() const { return m_loaded ? m_node : 0; }
    char m_unk0x00[0x94];
    bool m_loaded;
    CUnkFadedNode* m_node;
};

struct CUnkFadedHolder {
    int m_unk0x00[2];
    CUnkFadedObject* m_object;
};

class CUnkFadedUser {
public:
    void Unk0x0041d640(float p_value);
    char m_unk0x00[0x40];
    CUnkFadedHolder* m_holder;
};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x0057fc70
// CUnkFadeProperty::CUnkFadeProperty
CUnkFadeProperty::CUnkFadeProperty() {}

// LIBRARY: KNIGHTRIDER 0x0056ae80
// CUnkWalkThing::Unk0x0056ae80
CUnkWalkControl* CUnkWalkThing::Unk0x0056ae80(int p_kind)
{
    return 0;
}
#pragma auto_inline(on)

// A child without the property gets one.
// FUNCTION: KNIGHTRIDER 0x0041d640
void CUnkFadedUser::Unk0x0041d640(float p_value)
{
    CUnkFadedNode* node = m_holder->m_object->Node();
    int count = node->m_used;
    for (int i = 0; i < count; i++) {
        CUnkFadedNode* child = node->m_children[i];
        CDaviRCPtr<CUnkFadeProperty> alpha;
        alpha = Cast(&g_unk0x0065cc48, child->Property(3));
        if (!alpha.Get()) {
            alpha = new CUnkFadeProperty;
            child->m_set.Unk0x0043b270(reinterpret_cast<CDaviRCPtr<CUnkPlainCounted>&>(alpha));
            reinterpret_cast<CUnkSceneNodeTimer*>(child)->Unk0x0056b1f0();
        }
        alpha->SetValue(p_value);
    }
}

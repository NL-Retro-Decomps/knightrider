// Gives the nodes below a node that ask for it a glow. CGlowableObject and the Davi names are the game's (from its
// RTTI), the others are ours.

#include "davi_array.h"
#include "davi_memory.h"
#include "davi_string.h"
#include "davi_rc_ptr.h"

extern int g_unk0x0065cdb0;
DaviString Unk0x0048e3d0(void* p_unk, const char* p_section, const char* p_key, const char* p_default);

struct CUnkNiType {
    const char* m_name;
    const CUnkNiType* m_base;
};

class CUnkNiNode {
public:
    virtual ~CUnkNiNode();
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
    int m_refs;
    char m_unk0x08[0xe4 - 8];
    CUnkNiNode** m_children;
    int m_unk0xe8;
    unsigned int m_count;
};

inline CUnkNiNode* Cast(const void* p_type, CUnkNiNode* p_object)
{
    return p_object ? (p_object->IsKindOf(p_type) ? p_object : 0) : 0;
}

class CUnkRowObject {
public:
    virtual ~CUnkRowObject();
    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }
    int m_refs;
};

class CGlowableObject : public CUnkRowObject {
public:
    CGlowableObject();
    int m_unk0x08[6];
};

class CUnkGlowHolder {
public:
    void Unk0x00502dc0(void* p_node);
};

class CUnkGlowingRow : public DaviArray<CDaviRCPtr<CUnkRowObject> > {
public:
    void Append(const CDaviRCPtr<CUnkRowObject>& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            void (DaviArray<CDaviRCPtr<CUnkRowObject> >::*reserve)(int) =
                &DaviArray<CDaviRCPtr<CUnkRowObject> >::Reserve;
            (this->*reserve)(capacity);
        }
        new (m_items + m_count) CDaviRCPtr<CUnkRowObject>(p_item);
        m_count++;
    }
};

class CUnkGlowingCar {
public:
    void Unk0x005043d0(CUnkNiNode* p_node);
    char m_unk0x00[0x168];
    CUnkGlowingRow m_glowing;
};

// Adds what glows to the row of the car. The settings of a node say whether it does.
// FUNCTION: KNIGHTRIDER 0x005043d0
void CUnkGlowingCar::Unk0x005043d0(CUnkNiNode* p_node)
{
    if (Unk0x0048e3d0(p_node, "general", "glowable", "0").ToBool()) {
        CDaviRCPtr<CGlowableObject> object = new CGlowableObject;
        reinterpret_cast<CUnkGlowHolder*>(object.Get())->Unk0x00502dc0(p_node);
        m_glowing.Append(reinterpret_cast<CDaviRCPtr<CUnkRowObject>&>(object));
    }
    else {
        for (unsigned int i = 0; i < p_node->m_count; i++) {
            CUnkNiNode* group = Cast(&g_unk0x0065cdb0, p_node->m_children[i]);
            if (group) {
                Unk0x005043d0(group);
            }
        }
    }
}

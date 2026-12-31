// Seven copies of the sun's shape, each larger than the one before. The names are ours.

#include "davi_rc_ptr.h"

class CUnkRtti;
extern CUnkRtti g_unk0x0065ce40;

struct CUnkNiType {
    const char* m_name;
    const CUnkNiType* m_base;
};

class CUnkTextureNode {
public:
    virtual ~CUnkTextureNode();
    virtual const CUnkNiType* V04() const;
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5c();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6c();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7c();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8c();
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual void V9c(CUnkTextureNode* p_child, bool p_first);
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
    void SetSize(float p_size)
    {
        m_size = p_size;
        m_changes++;
    }
    int m_refs;
    char m_unk0x08[0x10];
    CUnkTextureNode* m_parent;
    char m_unk0x1c[0xec - 0x1c];
    int m_changes;
    char m_unk0xf0[0xc];
    float m_size;
};

inline CUnkTextureNode* Cast(const void* p_type, CUnkTextureNode* p_object)
{
    return p_object ? (p_object->IsKindOf(p_type) ? p_object : 0) : 0;
}

class CUnkFreedItem;

class CUnkLoadSource {
public:
    CUnkFreedItem* Unk0x0058be40();
    // leaf_methods_three.cpp
};

class CUnkSceneNode {
public:
    void Unk0x0056af70(float p_time, bool p_now);
};

class CUnkSunLight {
public:
    void Unk0x00605ad0(CUnkTextureNode* p_node, void* p_scene);
    int m_unk0x00[10];
    CDaviRCPtr<CUnkTextureNode> m_first;
    CDaviRCPtr<CUnkTextureNode> m_copies[7];
    void* m_scene;
};

// FUNCTION: KNIGHTRIDER 0x00605ad0
void CUnkSunLight::Unk0x00605ad0(CUnkTextureNode* p_node, void* p_scene)
{
    m_scene = p_scene;
    m_first = p_node;
    m_first->SetSize(0.125f);
    for (int i = 1; i < 8; i++) {
        CDaviRCPtr<CUnkTextureNode> copy =
            reinterpret_cast<CUnkTextureNode*>(reinterpret_cast<CUnkLoadSource*>(p_node)->Unk0x0058be40());
        m_copies[i - 1] = Cast(&g_unk0x0065ce40, copy.Get());
        m_copies[i - 1]->SetSize((i + 1) * 0.125f);
        p_node->m_parent->V9c(m_copies[i - 1].Get(), false);
    }
    reinterpret_cast<CUnkSceneNode*>(p_node->m_parent)->Unk0x0056af70(0.0f, true);
}

// A menu property takes the group that a setting names. The names are ours, except CDaviSettingInfo.

#include "davi_string.h"

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp

struct CUnkTypeLink {
    int m_unk0x00;
    CUnkTypeLink* m_base; // 0x04
};

class CUnkNamedNode {
public:
    virtual ~CUnkNamedNode();
    virtual CUnkTypeLink* Type();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    bool IsKindOf(const void* p_type)
    {
        for (CUnkTypeLink* type = Type(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }

    int m_refs; // 0x04
};

struct CUnkNodePointer {
    CUnkNodePointer(CUnkNamedNode* p_node) : m_node(p_node)
    {
        if (m_node) {
            m_node->AddRef();
        }
    }

    CUnkNodePointer(const CUnkNodePointer& p_other) : m_node(p_other.m_node)
    {
        if (m_node) {
            m_node->AddRef();
        }
    }

    ~CUnkNodePointer()
    {
        if (m_node) {
            m_node->Release();
        }
    }

    void operator=(const CUnkNodePointer& p_other) { Set(p_other.m_node); }

    void Set(CUnkNamedNode* p_node)
    {
        if (p_node) {
            p_node->AddRef();
        }
        if (m_node) {
            m_node->Release();
        }
        m_node = p_node;
    }

    CUnkNamedNode* m_node;
};

class CUnkSceneData {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual CUnkNamedNode* FindByName(const char* p_name);
};

struct CUnkSceneHolder {
    CUnkSceneData* Data() const { return m_unk0x94 ? m_unk0x98 : 0; }

    char m_unk0x00[0x94];
    bool m_unk0x94;
    CUnkSceneData* m_unk0x98;
};

class CDaviSettingInfo {
public:
    DaviString Unk0x004dd850(); // setting_value.cpp
};

static inline CUnkNamedNode* CastGroup(CUnkNamedNode* p_node)
{
    return p_node ? (p_node->IsKindOf(&g_unk0x0065cdb0) ? p_node : 0) : 0;
}

class CDaviMenuPropertyCarousel {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void Unk0x14(CUnkNodePointer p_node);

    void Unk0x004a1fb0(CDaviSettingInfo* p_setting);

    char m_unk0x04[4];
    CUnkSceneHolder* m_scene; // 0x08
    char m_unk0x0c[0x2c - 0x0c];
    CUnkNodePointer m_first;  // 0x2c
    CUnkNodePointer m_second; // 0x30
    CUnkNodePointer m_third;  // 0x34
};

// FUNCTION: KNIGHTRIDER 0x004a1fb0
void CDaviMenuPropertyCarousel::Unk0x004a1fb0(CDaviSettingInfo* p_setting)
{
    CUnkNodePointer group(CastGroup(m_scene->Data()->FindByName(p_setting->Unk0x004dd850().Text())));
    Unk0x14(group);
    m_first = group;
    m_second = group;
    m_third = group;
}

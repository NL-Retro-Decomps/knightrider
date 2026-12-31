// Takes the properties off a node and all nodes below it. DaviMemory is the game's name, the others are ours.

#include "davi_array.h"
#include "davi_memory.h"
#include "davi_rc_ptr.h"

class CUnkAddItemC {
public:
    virtual ~CUnkAddItemC();
    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }
    int m_refs;
};

class CUnkOwnCounted {
public:
    void Unk0x00403d90();
};

struct CUnkPropertyLink {
    CDaviRCPtr<CUnkAddItemC> m_item;
    CUnkPropertyLink* m_next;
};

inline void DeleteLink(CUnkPropertyLink* p_link)
{
    if (p_link) {
        DestroyItem(&p_link->m_item);
        DaviMemory::Get()->Free(p_link, sizeof(CUnkPropertyLink));
    }
}

struct CUnkPropertyList {
    void Clear()
    {
        while (m_head) {
            CUnkPropertyLink* next = m_head->m_next;
            CUnkPropertyLink* link = m_head;
            DeleteLink(link);
            m_head = next;
        }
        if (m_item) {
            m_item->Unk0x00403d90();
        }
        m_item = 0;
    }
    CUnkOwnCounted* m_item;
    CUnkPropertyLink* m_head;
};

extern int g_unk0x0065cdb0;
extern int g_unk0x0065d0b0;

class CUnkShapeNode {
public:
    void Unk0x005ace10(int p_unk);
    void Unk0x005acd30();
};

struct CUnkNiType {
    const char* m_name;
    const CUnkNiType* m_base;
};

class CUnkNiNode {
public:
    virtual ~CUnkNiNode();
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
    virtual void V9c();
    virtual void Va0();
    virtual void Va4();
    virtual void Va8();
    virtual void Vac();
    virtual void Vb0();
    virtual void Vb4();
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
    char m_unk0x08[0xbc - 8];
    CUnkPropertyList m_properties;
    char m_unk0xc4[0xe4 - 0xc4];
    CUnkNiNode** m_children;
    int m_unk0xe8;
    unsigned int m_count;
    unsigned int m_used;
};

inline CUnkNiNode* Cast(const void* p_type, CUnkNiNode* p_object)
{
    return p_object ? (p_object->IsKindOf(p_type) ? p_object : 0) : 0;
}

class CUnkNodeCleaner {
public:
    void Unk0x00436a00(CUnkNiNode* p_node);
};

// Also has the strips of a shape made again.
// FUNCTION: KNIGHTRIDER 0x00436a00
void CUnkNodeCleaner::Unk0x00436a00(CUnkNiNode* p_node)
{
    p_node->m_properties.Clear();
    CUnkNiNode* strips = Cast(&g_unk0x0065d0b0, p_node);
    if (strips) {
        reinterpret_cast<CUnkShapeNode*>(strips)->Unk0x005ace10(0);
        reinterpret_cast<CUnkShapeNode*>(strips)->Unk0x005acd30();
        strips->Vb4();
    }
    CUnkNiNode* group = Cast(&g_unk0x0065cdb0, p_node);
    if (group) {
        for (unsigned int i = 0; i < group->m_used; i++) {
            if (group->m_children[i]) {
                Unk0x00436a00(group->m_children[i]);
            }
        }
    }
}

#pragma inline_depth(2)

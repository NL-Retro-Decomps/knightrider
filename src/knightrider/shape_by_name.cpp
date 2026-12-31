// The last shape below the node with a name. All the names here are ours, except CDaviRCPtr and DaviString.

#include "davi_rc_ptr.h"
#include "davi_array.h"
#include "davi_string.h"

class CUnkRtti {
public:
    const char* m_name;
    const CUnkRtti* m_base; // 0x04
};

extern CUnkRtti g_unk0x0065cd78; // leaf_methods_eleven.cpp

class CUnkNode {
public:
    virtual ~CUnkNode();
    virtual const CUnkRtti* Kind() const; // vtable+0x04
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
    virtual CUnkNode* V50(const char* p_name); // vtable+0x50

    bool IsKindOf(const CUnkRtti* p_kind) const
    {
        for (const CUnkRtti* kind = Kind(); kind; kind = kind->m_base) {
            if (kind == p_kind) {
                return true;
            }
        }
        return false;
    }
    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0xe4 - 0x08];
    CUnkNode** m_children; // 0xe4
    int m_unk0xe8;
    unsigned int m_size; // 0xec
};

class CUnkPairMaker {
public:
    CDaviRCPtr<CUnkNode> Unk0x00512070(CDaviRCPtr<CUnkNode> p_root, const DaviString& p_name);
};

// FUNCTION: KNIGHTRIDER 0x00512070
CDaviRCPtr<CUnkNode> CUnkPairMaker::Unk0x00512070(CDaviRCPtr<CUnkNode> p_root, const DaviString& p_name)
{
    CDaviRCPtr<CUnkNode> group(p_root->V50(p_name.Text()));
    CDaviRCPtr<CUnkNode> found;
    for (unsigned int i = 0; i < group->m_size; i++) {
        CUnkNode* child = group->m_children[i];
        if (child && child->IsKindOf(&g_unk0x0065cd78)) {
            found = group->m_children[i];
        }
    }
    return found;
}

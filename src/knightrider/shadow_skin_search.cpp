// Finds the skin that throws a shadow, and takes it out of the scene. CShadowSkin is the game's name (from its RTTI),
// the others are ours.

#include "davi_rc_ptr.h"

class CUnk0x0051e0a0;
extern int g_unk0x0065cdb0;
extern CUnk0x0051e0a0 g_unk0x0065ab18;

struct CUnkNiType {
    const char* m_name;
    const CUnkNiType* m_base;
};

struct CRefCounted {
    virtual ~CRefCounted();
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
    virtual CDaviRCPtr<CRefCounted> Va0(CRefCounted* p_child);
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
    CRefCounted** m_children;
    int m_unk0xe8;
    unsigned int m_count;
};

inline CRefCounted* Cast(const void* p_type, CRefCounted* p_object)
{
    return p_object ? (p_object->IsKindOf(p_type) ? p_object : 0) : 0;
}

class CShadowSkin {
public:
    bool Unk0x004b26a0(CRefCounted* p_node);
    int m_unk0x00[5];
    CDaviRCPtr<CRefCounted> m_skin;
};

// FUNCTION: KNIGHTRIDER 0x004b26a0
bool CShadowSkin::Unk0x004b26a0(CRefCounted* p_node)
{
    for (unsigned int i = 0; i < p_node->m_count; i++) {
        CRefCounted* skin = Cast(&g_unk0x0065ab18, p_node->m_children[i]);
        if (skin) {
            m_skin = skin;
            p_node->Va0(skin);
            return true;
        }
        CRefCounted* group = Cast(&g_unk0x0065cdb0, p_node->m_children[i]);
        if (group && Unk0x004b26a0(group)) {
            return true;
        }
    }
    return false;
}

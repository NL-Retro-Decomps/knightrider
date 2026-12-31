// An object that goes through a row of items one call at a time, and at the end takes over the object of the first
// item. The names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CUnkStepRtti {
public:
    const char* m_name;           // 0x00
    const CUnkStepRtti* m_parent; // 0x04
};

class CUnk0x0051e0a0;

extern CUnk0x0051e0a0 g_unk0x0065aa18;

class CUnkStepShape {
public:
    virtual void V00();
    virtual void V04();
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
    virtual const CUnkStepRtti* GetRtti() const; // vtable+0x3c
    virtual void V40();
    virtual void V44();
    virtual void Unk0x48(); // vtable+0x48

    bool IsKindOf(const CUnkStepRtti* p_rtti) const
    {
        for (const CUnkStepRtti* rtti = GetRtti(); rtti; rtti = rtti->m_parent) {
            if (rtti == p_rtti) {
                return true;
            }
        }
        return false;
    }
};

struct CUnkStepPart {
    char m_unk0x00[8];
    CUnkStepShape* m_shape; // 0x08
};

class CUnkStepGroup : public CUnkStepShape {
public:
    char m_unk0x04[0x218];
    CUnkStepPart** m_parts; // 0x21c
    int m_count;            // 0x220
};

struct CUnkTextInfo;

class CUnkTextPart {
public:
    void Unk0x004a2680(const CUnkTextInfo* p_info, CDaviRCPtr<CDaviRC> p_unk); // kind_and_state_steps.cpp

    char m_unk0x00[0x14];
    CUnkStepShape* m_shape; // 0x14
};

class CLeaf0x004a6a80 {
public:
    int* Unk0x004a6a80(int p_index); // leaf_getters_50.cpp: the item of a row
};

struct CUnkStepRow {
    CUnkTextPart** m_items; // 0x00
};

class CUnkStepThrough {
public:
    void Unk0x004a2d80(const CUnkTextInfo* p_info);

    char m_unk0x00[0x14];
    bool m_done; // 0x14
    char m_unk0x15[0x13];
    CDaviRCPtr<CDaviRC> m_held;       // 0x28
    CUnkStepRow m_row;               // 0x2c
    int m_count;                     // 0x30
    char m_unk0x34[0x0c];
    CUnkStepGroup* m_group; // 0x40
    char m_unk0x44[4];
    int m_next; // 0x48
};

// FUNCTION: KNIGHTRIDER 0x004a2d80
void CUnkStepThrough::Unk0x004a2d80(const CUnkTextInfo* p_info)
{
    if (m_next < m_count) {
        (*reinterpret_cast<CUnkTextPart**>(reinterpret_cast<CLeaf0x004a6a80*>(&m_row)->Unk0x004a6a80(m_next)))
            ->Unk0x004a2680(p_info, m_held);
        m_next++;
    }
    else {
        CUnkStepShape* shape = m_row.m_items[0]->m_shape;
        CUnkStepGroup* group = static_cast<CUnkStepGroup*>(
            shape ? (shape->IsKindOf(reinterpret_cast<const CUnkStepRtti*>(&g_unk0x0065aa18)) ? shape : 0) : 0);
        m_group = group;
        for (int i = 0; i < group->m_count; i++) {
            CUnkStepShape* part = group->m_parts[i]->m_shape;
            if (part) {
                part->Unk0x48();
            }
        }
        group->Unk0x48();
        m_done = true;
    }
}

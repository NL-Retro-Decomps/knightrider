// Sets a counted member, and a few methods of forms and controllers. The names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

#pragma auto_inline(off)

class CUnkHeldRef : public CDaviRC {};

class CUnkHolder0x004e75b0 {
public:
    void Unk0x004e75b0(CUnkHeldRef* p_value);

    char m_unk0x00[0x2a8];
    CDaviRCPtr<CUnkHeldRef> m_unk0x2a8;
};

// FUNCTION: KNIGHTRIDER 0x004e75b0
void CUnkHolder0x004e75b0::Unk0x004e75b0(CUnkHeldRef* p_value)
{
    m_unk0x2a8 = p_value;
}

// A counted object released without the -1.
class CUnkPlainRef {
public:
    virtual ~CUnkPlainRef();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkHolder0x005ffac0 {
public:
    void Unk0x005ffac0(CUnkPlainRef* p_value, int p_extra);

    int m_unk0x00;
    int m_unk0x04;
    CDaviRCPtr<CUnkPlainRef> m_unk0x08;
    int m_unk0x0c[3];
    int m_unk0x18;
    int m_unk0x1c;
};

// FUNCTION: KNIGHTRIDER 0x005ffac0
void CUnkHolder0x005ffac0::Unk0x005ffac0(CUnkPlainRef* p_value, int p_extra)
{
    m_unk0x08 = p_value;
    m_unk0x04 = p_extra;
    m_unk0x1c = 1;
    m_unk0x18 = 0;
}

struct CUnkShownData {
    char m_unk0x00[0x8c];
    bool m_unk0x8c;
};

class CUnkButtonForm {
public:
    CUnkButtonForm* Unk0x0053e660();
    void Unk0x00540820(int p_unk);
};

class CUnkFormShow {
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
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void Unk0xac();

    void Unk0x0054f750(int p_unused);

    char m_unk0x04[0x34 - 4];
    CUnkShownData* m_unk0x34;
};

// FUNCTION: KNIGHTRIDER 0x0054f750
void CUnkFormShow::Unk0x0054f750(int p_unused)
{
    m_unk0x34->m_unk0x8c = true;
    Unk0xac();
    m_unk0x34->m_unk0x8c = false;
    CUnkButtonForm* form = reinterpret_cast<CUnkButtonForm*>(this);
    if (form->Unk0x0053e660()) {
        CUnkButtonForm* shown = form->Unk0x0053e660();
        shown->Unk0x00540820(1);
    }
}

// Slot 11 tells the object's place in the table.
class CUnkPlacedRef : public CUnkPlainRef {
public:
    virtual void V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28();
    virtual int V2c();
};

class CUnkPlacedTable {
public:
    void Unk0x00409710(CUnkPlacedRef* p_item);

    int m_unk0x00;
    int m_unk0x04;
    CDaviRCPtr<CUnkPlainRef> m_items[1]; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x00409710
void CUnkPlacedTable::Unk0x00409710(CUnkPlacedRef* p_item)
{
    if (p_item) {
        m_items[p_item->V2c()] = p_item;
    }
}

struct CUnkHolderSlot {
    char m_unk0x00[0x1c];
    int m_used; // 0x1c
};

class CUnkHolderPool {
public:
    CUnkHolderSlot* Unk0x00605de0(CUnkPlainRef* p_value, int p_extra);

    char m_unk0x00[0x58];
    CUnkHolderSlot* m_slots[32]; // 0x58
};

// Fills the first free holder and returns it.
// FUNCTION: KNIGHTRIDER 0x00605de0
CUnkHolderSlot* CUnkHolderPool::Unk0x00605de0(CUnkPlainRef* p_value, int p_extra)
{
    for (int i = 0; i < 32; i++) {
        if (!m_slots[i]->m_used) {
            reinterpret_cast<CUnkHolder0x005ffac0*>(m_slots[i])->Unk0x005ffac0(p_value, p_extra);
            return m_slots[i];
        }
    }
    return 0;
}

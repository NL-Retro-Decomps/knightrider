// Rows that grow or are copied, and two walks over lists. All names are ours unless noted.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

struct CUnkPair32 {
    int m_unk0x00;
    int m_unk0x04;
};

struct CUnkTriple32 {
    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
};

// TEMPLATE: KNIGHTRIDER 0x005188e0
// DaviArray<CUnkPair32>::Reserve
template class DaviArray<CUnkPair32>;

// TEMPLATE: KNIGHTRIDER 0x004fb510
// DaviArray<CDaviRCPtr<CUnkRowObject> >::Reserve
class CUnkRowObject : public CDaviRC {};

template class DaviArray<CDaviRCPtr<CUnkRowObject> >;

#pragma auto_inline(off)

// A growing row of which only the taking over of another row is known.
class CUnkTripleRow {
public:
    void Unk0x004b3e20(const CUnkTripleRow& p_other);
    void Drop()
    {
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CUnkTriple32* m_items; // 0x00
    int m_count;           // 0x04
    int m_capacity;        // 0x08
};

class CUnkTripleHolder {
public:
    void Unk0x005130a0(const CUnkTripleRow& p_other);

    char m_unk0x00[0x2c];
    CUnkTripleRow m_unk0x2c; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x004b3e20
void CUnkTripleRow::Unk0x004b3e20(const CUnkTripleRow& p_other)
{
    int count = p_other.m_count;
    if (count) {
        m_items = (CUnkTriple32*) operator new(count * sizeof(CUnkTriple32));
        m_capacity = count;
        CopyItems(p_other.m_items, p_other.m_items + p_other.m_count, m_items);
        m_count = p_other.m_count;
    }
}

// FUNCTION: KNIGHTRIDER 0x005130a0
void CUnkTripleHolder::Unk0x005130a0(const CUnkTripleRow& p_other)
{
    if (&p_other != &m_unk0x2c) {
        m_unk0x2c.Drop();
        int count = p_other.m_count;
        if (count) {
            m_unk0x2c.m_items = (CUnkTriple32*) operator new(count * sizeof(CUnkTriple32));
            m_unk0x2c.m_capacity = count;
            CopyItems(p_other.m_items, p_other.m_items + p_other.m_count, m_unk0x2c.m_items);
            m_unk0x2c.m_count = p_other.m_count;
        }
    }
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

    int m_refs; // 0x04
};

class CUnkCarriedSet {
public:
    void Unk0x0043b270(CDaviRCPtr<CUnkPlainCounted> p_value);
};

struct CUnkCarriedNode {
    CDaviRC* m_item;          // 0x00
    CUnkCarriedNode* m_next;  // 0x04
};

struct CUnkCarriedList {
    char m_unk0x00[0xbc];
    CUnkCarriedNode m_first; // 0xbc
};

struct CUnkCarrier {
    char m_unk0x00[0xbc];
    CUnkCarriedSet m_unk0xbc; // 0xbc
};

// Hands every object of one list to the set of another owner, and counts them.
// FUNCTION: KNIGHTRIDER 0x0048e800
int __stdcall Unk0x0048e800(CUnkCarriedList* p_from, CUnkCarrier* p_to)
{
    int count = 0;
    for (CUnkCarriedNode* node = &p_from->m_first; node; node = node->m_next) {
        CUnkPlainCounted* value = (CUnkPlainCounted*) node->m_item;
        if (value) {
            CDaviRCPtr<CUnkPlainCounted> item(value);
            p_to->m_unk0xbc.Unk0x0043b270(item);
            count++;
        }
    }
    return count;
}

class CEffectTextureJitter : public CDaviRC {
public:
    CEffectTextureJitter();

    char m_unk0x08[0x18];
};

struct IniSection;

class CUnkJitterSettings {
public:
    void Unk0x004f9a00(IniSection* p_section);
};

class CUnk0x004f7a70 {
public:
    void Unk0x004f7a70(IniSection* p_section);

    char m_unk0x00[0x48];
    CDaviRCPtr<CEffectTextureJitter> m_unk0x48; // 0x48
};

// FUNCTION: KNIGHTRIDER 0x004f7a70
void CUnk0x004f7a70::Unk0x004f7a70(IniSection* p_section)
{
    CEffectTextureJitter* jitter = new CEffectTextureJitter;
    m_unk0x48 = jitter;
    ((CUnkJitterSettings*) jitter)->Unk0x004f9a00(p_section);
}

#pragma auto_inline(on)

// The destructor of a trigger. The class names CDaviGameObjectTrigger, CDaviGameObjectPhantom, CTriggerInformant and
// CDaviRC are the game's; the other names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CUnkEntry;
void Unk0x0052ee80(CDaviRCPtr<CUnkEntry>* p_first, CDaviRCPtr<CUnkEntry>* p_last,
                   CDaviRCPtr<CUnkEntry>* p_out); // leaf_methods_nine.cpp

struct CUnkChunkPart;
void Unk0x004b3f10(CUnkChunkPart* p_first, CUnkChunkPart* p_last); // race_chunk_destructor.cpp
void Unk0x0043ba00(DaviString* p_first, DaviString* p_last);        // tiny_calls.cpp

// What an entry holds, counted.
struct CUnkHolderCount {
    char m_unk0x00[4];
    int m_refs; // 0x04
};

struct CUnkHolder {
    virtual void Unk0x00(int p_count); // vtable+0x00
    CUnkHolderCount* m_unk0x04;        // 0x04
};

class CUnkAttached {
public:
    virtual ~CUnkAttached();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs;           // 0x04
    CUnkHolder* m_holder; // 0x08
};

struct CUnkAttachedPtr {
    CUnkAttachedPtr(const CUnkAttachedPtr& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkAttachedPtr()
    {
        if (m_object) {
            CUnkHolder* holder = m_object->m_holder;
            if (holder) {
                if (holder->m_unk0x04) {
                    if (holder->m_unk0x04->m_refs - 1 == 1) {
                        holder->Unk0x00(holder->m_unk0x04->m_refs - 1);
                    }
                }
            }
        }
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkAttached* m_object; // 0x00
};

// The call of the item's destructor lies further in than the compiler puts code in place; these steps stand for
// that.
inline void DestroyDeeper0(CUnkAttachedPtr* p_from, CUnkAttachedPtr* p_end)
{
    for (; p_from != p_end; p_from++) {
        p_from->~CUnkAttachedPtr();
    }
}
inline void DestroyDeeper1(CUnkAttachedPtr* p_from, CUnkAttachedPtr* p_end)
{
    DestroyDeeper0(p_from, p_end);
}
inline void DestroyDeeper2(CUnkAttachedPtr* p_from, CUnkAttachedPtr* p_end)
{
    DestroyDeeper1(p_from, p_end);
}
inline void DestroyDeeper3(CUnkAttachedPtr* p_from, CUnkAttachedPtr* p_end)
{
    DestroyDeeper2(p_from, p_end);
}
template <>
inline void DestroyItems<CUnkAttachedPtr>(CUnkAttachedPtr* p_from, CUnkAttachedPtr* p_end)
{
    DestroyDeeper3(p_from, p_end);
}

struct CUnkTriggerNames : public DaviArray<DaviString> {
    void RemoveAt(int p_index)
    {
        DaviString* to = m_items + p_index;
        DaviString* end = m_items + m_count;
        for (DaviString* from = m_items + p_index + 1; from != end; from++) {
            *to = *from;
            to++;
        }
        Unk0x0043ba00(m_items + m_count - 1, m_items + m_count);
        m_count--;
    }
};

struct CUnkTriggerEntries : public DaviArray<CUnkAttachedPtr> {
    void RemoveAt(int p_index)
    {
        Unk0x0052ee80(reinterpret_cast<CDaviRCPtr<CUnkEntry>*>(m_items + p_index + 1),
                      reinterpret_cast<CDaviRCPtr<CUnkEntry>*>(m_items + m_count),
                      reinterpret_cast<CDaviRCPtr<CUnkEntry>*>(m_items + p_index));
        Unk0x004b3f10(reinterpret_cast<CUnkChunkPart*>(m_items + m_count - 1),
                      reinterpret_cast<CUnkChunkPart*>(m_items + m_count));
        m_count--;
    }
};

class CDaviGameObjectPhantom {
public:
    virtual ~CDaviGameObjectPhantom(); // held_member_destructors.cpp

    char m_unk0x04[0xe4];
};

class CTriggerInformant : public CDaviRC {
public:
    virtual ~CTriggerInformant();
};

class CDaviGameObjectTrigger : public CDaviGameObjectPhantom {
public:
    virtual ~CDaviGameObjectTrigger();

private:
    CUnkTriggerNames m_names;                  // 0xe8
    CDaviRCPtr<CTriggerInformant> m_informant; // 0xf4
    DaviString m_unk0xf8;
    CUnkTriggerEntries m_entries; // 0xfc
    DaviString m_unk0x108;
};

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x0052b8f0
CDaviGameObjectTrigger::~CDaviGameObjectTrigger()
{
    int i;
    for (i = 0; i < m_entries.Count(); i++) {
        m_entries.RemoveAt(i);
    }
    for (i = 0; i < m_names.Count(); i++) {
        m_names.RemoveAt(i);
    }
    m_informant = 0;
}

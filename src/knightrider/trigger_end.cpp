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
struct CUnkAttachedPtr {
    ~CUnkAttachedPtr();

    void* m_object;
};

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

// Does not match yet: the original destroys the entries by their deleting destructor.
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

// Closes the gaps in the row of kept objects. All names are ours.

// The game releases these with a call of DeleteThis.
#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CFixedProperty;

// The counted pointer whose release the linker folded with others.
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    CDaviRCPtr(CDaviRC* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CDaviRCPtr(); // 0x0043b940

    CDaviRC* m_object; // 0x00
};

class CUnkMarked;

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_value); // leaf_methods_assignments.cpp: holds it
};

struct CUnkUseCount {
    int m_unk0x00;
    int m_count; // 0x04
};

class CUnkUsedThing {
public:
    virtual void Unk0x00(int p_flags);

    CUnkUseCount* m_uses; // 0x04
};

class CUnkKeptObject : public CDaviRC {
public:
    CUnkUsedThing* m_thing; // 0x08
};

struct CUnkKeptSlot {
    CUnkKeptObject* Entry() const { return static_cast<CUnkKeptObject*>(m_entry.m_object); }
    CUnkUsedThing* Object() const { return Entry()->m_thing; }
    CUnkUsedThing* Get() const { return !Entry() ? 0 : Object(); }
    void Set(CUnkKeptObject* p_entry)
    {
        if (p_entry) {
            p_entry->AddRef();
        }
        if (m_entry.m_object) {
            m_entry.m_object->Release();
        }
        m_entry.m_object = p_entry;
    }
    void operator=(const CUnkKeptSlot& p_other)
    {
        if (&p_other != this) {
            if (!p_other.Get()) {
                Set(0);
            }
            else {
                Set(p_other.Entry());
            }
        }
    }
    ~CUnkKeptSlot()
    {
        CUnkKeptObject* user = Entry();
        if (user && user->m_thing && user->m_thing->m_uses && user->m_thing->m_uses->m_count - 1 == 1) {
            user->m_thing->Unk0x00(user->m_thing->m_uses->m_count - 1);
        }
    }

    CDaviRCPtr<CFixedProperty> m_entry; // 0x00
};

// The game holds the moved references through the call here.
template <>
inline void DaviArray<CUnkKeptSlot>::Remove(int p_index, int p_count)
{
    if (p_count) {
        CUnkKeptSlot* to = m_items + p_index;
        CUnkKeptSlot* end = m_items + m_count;
        for (CUnkKeptSlot* from = m_items + p_index + p_count; from != end; from++) {
            if (from != to) {
                if (!from->Get()) {
                    reinterpret_cast<CUnk0x004c5b50*>(to)->Unk0x004c5b50(0);
                }
                else {
                    reinterpret_cast<CUnk0x004c5b50*>(to)->Unk0x004c5b50(
                        reinterpret_cast<CUnkMarked*>(from->Entry()));
                }
            }
            to++;
        }
        DestroyItems(End() - p_count, End());
        m_count -= p_count;
    }
}

class CUnkObjectKeeper {
public:
    void Unk0x004b4a30();

    char m_unk0x00[0x08];
    DaviArray<CUnkKeptSlot> m_entries; // 0x08
    int m_removed;                     // 0x14
};

// FUNCTION: KNIGHTRIDER 0x004b4a30
void CUnkObjectKeeper::Unk0x004b4a30()
{
    int gaps = 0;
    for (int i = 0; i < m_entries.Count(); i++) {
        if (!m_entries[i].Get()) {
            gaps++;
        }
        else if (gaps > 0) {
            m_entries[i - gaps] = m_entries[i];
        }
    }
    if (gaps > 0) {
        m_entries.Remove(m_entries.Count() - gaps, gaps);
    }
    m_removed = 0;
}

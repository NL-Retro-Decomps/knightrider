// Drawing the batches of the chunks of a race. CBatch and CBatchMgr are the game's names (from their RTTI),
// the others are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_sorted_array.h"
#include "davi_string.h"

class CUnkBatchTarget {
public:
    virtual void v00(), v04(), v08(), v0c(), v10(), v14(), v18(), v1c(), v20(), v24(), v28(), v2c(), v30(), v34();
    virtual void v38(), v3c(), v40(), v44(), v48(), v4c(), v50(), v54(), v58(), v5c(), v60(), v64(), v68(), v6c();
    virtual void v70(), v74(), v78(), v7c(), v80(), v84(), v88(), v8c(), v90(), v94(), v98(), v9c(), va0(), va4();
    virtual void Unk0x0a8(); // vtable+0xa8
};

struct CUnkPlaneSet;
struct CUnkBatchCounts;

class CBatch {
public:
    int Unk0x004a9a90( // batch_drawing.cpp
        const CUnkPlaneSet* p_view,
        CUnkBatchTarget* p_target,
        bool* p_changed,
        int p_unk,
        CUnkBatchCounts* p_counts
    );

    char m_unk0x00[0x14];
    unsigned int m_key; // 0x14: the batches of a manager are sorted by it
    char m_unk0x18[0x1c - 0x18];
    int m_drawnIn; // 0x1c: the drawing it was last drawn in
};

class CDaviIniRawTextEntry;

// The linker kept one copy of equal searches, the one of ini_file_system.cpp. The row is declared whole, so that
// the search stays a call.
template <>
class DaviSortedArray<CDaviRCPtr<CDaviIniRawTextEntry>, DaviString> {
public:
    int Search(const DaviString& p_key, bool& p_found) const;
};
typedef DaviSortedArray<CDaviRCPtr<CDaviIniRawTextEntry>, DaviString> CUnkSearch;

struct CUnkBatches {
    CBatch* Find(const unsigned int& p_key) const
    {
        bool found;
        int index = reinterpret_cast<const CUnkSearch*>(this)->Search(reinterpret_cast<const DaviString&>(p_key), found);
        if (found && index >= 0) {
            return m_items[index];
        }
        return 0;
    }

    CBatch** m_items; // 0x00
    int m_count;      // 0x04
    char m_unk0x08[0x18 - 0x08];
};

class CBatchMgr : public CDaviRC {
public:
    CUnkBatches m_batches; // 0x08
    int m_drawn;           // 0x20: the number of batches that are drawn
};

struct IniEntry;
struct IniSection;
template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const;
};
template <>
class DaviArray<IniEntry*> {
public:
    void Reserve(int p_capacity);
};

// A row of batch managers; the program shares its two functions with other rows.
class CUnkManagerRow {
public:
    CUnkManagerRow() : m_items(0), m_count(0), m_capacity(0) {}
    ~CUnkManagerRow()
    {
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    void Add(CBatchMgr* p_manager)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<IniEntry*>*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1)
            );
        }
        new (m_items + m_count) CBatchMgr*(p_manager);
        m_count++;
    }

    void RemoveAt(int p_index)
    {
        CBatchMgr** to = m_items + p_index;
        CBatchMgr** end = m_items + m_count;
        for (CBatchMgr** from = m_items + p_index + 1; from != end; from++) {
            *to = *from;
            to++;
        }
        DestroyItems(m_items + m_count - 1, m_items + m_count);
        m_count--;
    }

    void Empty() { m_count = 0; }
    CBatchMgr* operator[](int p_index) const { return m_items[p_index]; }
    int Count() const { return m_count; }

    CBatchMgr** m_items; // 0x00
    int m_count;         // 0x04
    int m_capacity;      // 0x08
};

struct CUnkSystemChunk {
    char m_unk0x00[0x18];
    // 0x18: such a chunk is left out. STRONGLY SUPPORTED: 0x004aeb30 sets it for every chunk (0x004aeb4d), and 0x004ae700
    // clears it for the chunks in its ranges (0x004aea26, 0x004aeae6).
    bool m_hidden;
    char m_unk0x19[0x4c - 0x19];
    CBatchMgr* m_manager; // 0x4c
};

// This is the class that the RTTI calls CDaviRaceChunkSystem (chunk_system_end.cpp).
class CUnkChunkSystem {
public:
    void Unk0x004aae60(const CUnkPlaneSet* p_view, CUnkBatchTarget* p_target, CUnkBatchCounts* p_counts);

    char m_unk0x00[0x08];
    CUnkSystemChunk** m_chunks; // 0x08
    int m_count;                // 0x0c
    char m_unk0x10[0x30 - 0x10];
    int m_mode; // 0x30: the number of this drawing
};

extern int g_unk0x0065aaf8; // leaf_getters_100.cpp

// GLOBAL: KNIGHTRIDER 0x0065ab08
// ?s_managers@?1??Managers@@YAAAVCUnkManagerRow@@XZ@4V2@A

// GLOBAL: KNIGHTRIDER 0x0065aadc
// ??_B?1??Managers@@YAAAVCUnkManagerRow@@XZ@51

// SYNTHETIC: KNIGHTRIDER 0x004ab090
// ?s_managers@?1??Managers@@YAAAVCUnkManagerRow@@XZ@$AV1@A

// The managers that still have something to draw; the row keeps its memory from one drawing to the next.
inline CUnkManagerRow& Managers()
{
    static CUnkManagerRow s_managers;
    return s_managers;
}

// Draws the batches of all managers, those with the same key after one another. Each round takes the key of the first
// batch that is left, and draws the batch with that key of every later manager; the rounds end when one draws nothing.
// FUNCTION: KNIGHTRIDER 0x004aae60
void CUnkChunkSystem::Unk0x004aae60(const CUnkPlaneSet* p_view, CUnkBatchTarget* p_target, CUnkBatchCounts* p_counts)
{
    CUnkManagerRow& managers = Managers();
    managers.Empty();
    CBatchMgr* last = 0;
    for (int i = 0; i < m_count; i++) {
        CUnkSystemChunk* chunk = m_chunks[i];
        if (!chunk->m_hidden && chunk->m_manager != last) {
            last = chunk->m_manager;
            if (last) {
                last->m_drawn = 0;
                managers.Add(last);
            }
        }
    }
    bool changed = false;
    unsigned int key = g_unk0x0065aaf8;
    int state;
    do {
        state = 0;
        int j = 0;
        while (j < managers.Count()) {
            CBatchMgr* manager = managers[j];
            if (manager->m_drawn == manager->m_batches.m_count) {
                managers.RemoveAt(j);
                continue;
            }
            CBatch* batch = 0;
            if (state == 0) {
                for (int k = 0; k < manager->m_batches.m_count; k++) {
                    batch = manager->m_batches.m_items[k];
                    if (batch->m_drawnIn != m_mode) {
                        if (changed) {
                            p_target->Unk0x0a8();
                            changed = false;
                        }
                        key = batch->m_key;
                        state = 1;
                        break;
                    }
                }
            }
            if (state == 1) {
                if (!batch) {
                    batch = manager->m_batches.Find(key);
                }
                if (batch) {
                    batch->Unk0x004a9a90(p_view, p_target, &changed, m_mode, p_counts);
                    batch->m_drawnIn = m_mode;
                    manager->m_drawn++;
                }
            }
            j++;
        }
    } while (state != 0);
    if (changed) {
        p_target->Unk0x0a8();
    }
}

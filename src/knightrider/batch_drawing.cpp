// Handing the batches of a row of entries to a target. CBatch and CBatchMgr are the game's names (from their RTTI); the
// others are ours.

#include "davi_rc_ptr.h"

class CUnkBatchState {
public:
    virtual ~CUnkBatchState();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkBatchStatePtr {
public:
    CUnkBatchStatePtr(const CUnkBatchStatePtr& p_other);
    ~CUnkBatchStatePtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }
    CUnkBatchState* Get() const { return m_object; }

    CUnkBatchState* m_object; // 0x00
};

struct CUnkBatchData {
    char m_unk0x00[0x08];
    unsigned short m_indices; // 0x08
    char m_unk0x0a[0x34 - 0x0a];
    unsigned short m_unk0x34;
};

class CUnkBatchShape {
public:
    // clang-format off
    virtual void S00(); virtual void S01(); virtual void S02(); virtual void S03(); virtual void S04();
    virtual void S05(); virtual void S06(); virtual void S07(); virtual void S08(); virtual void S09();
    virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14();
    virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19();
    virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24();
    virtual void S25(); virtual void S26(); virtual void S27(); virtual void S28(); virtual void S29();
    // clang-format on
    virtual CUnkBatchStatePtr Unk0x78(); // vtable+0x78
    virtual CUnkBatchStatePtr Unk0x7c();

    char m_unk0x04[0x1c - 0x04];
    char m_bound[0x60 - 0x1c];
    char m_place[0xe8 - 0x60];
    CUnkBatchData* m_data; // 0xe8
};

struct CUnkBatch {
    char m_unk0x00[0x08];
    int m_unk0x08;
    CUnkBatchShape* m_shape; // 0x0c
    bool m_strips; // 0x10
};

struct CUnkBatchCounts {
    int m_states; // 0x00
    int m_batches; // 0x04
    int m_triangles; // 0x08
};

struct CUnkPlaneSet;
struct CUnkSphere;
bool Unk0x0048eae0(const CUnkPlaneSet* p_set, const CUnkSphere* p_sphere); // leaf_methods_eleven.cpp: is it outside?

class CUnkBatchTarget {
public:
    // clang-format off
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40();
    // clang-format on
    virtual void Unk0xa4(CUnkBatchState* p_first, CUnkBatchState* p_second); // vtable+0xa4
    virtual void Unk0xa8(); // vtable+0xa8
    virtual void Unk0xac(CUnkBatchData* p_data, int p_unk, void* p_place, void* p_bound); // vtable+0xac
    virtual void Unk0xb0(CUnkBatchData* p_data, int p_unk, void* p_place, void* p_bound); // vtable+0xb0
};

class CBatch {
public:
    int Unk0x004a9a90(const CUnkPlaneSet* p_view, CUnkBatchTarget* p_target, bool* p_changed, int p_unk, CUnkBatchCounts* p_counts);

    int m_unk0x00[2];
    CUnkBatch** m_batches; // 0x08
    int m_count;           // 0x0c
    char m_unk0x10[0x24 - 0x10];
    CUnkBatchState* m_unk0x24;
};

class CBatchMgr {
public:
    int m_unk0x00[2];
    CBatch** m_items; // 0x08
    int m_count;      // 0x0c
};

// Its setter for m_row is in counted_setters.cpp (0x004aad60).
struct CUnkBatchEntry {
    char m_unk0x00[0x18];
    bool m_hidden; // 0x18
    char m_unk0x19[0x4c - 0x19];
    CBatchMgr* m_row; // 0x4c
};

class CUnkBatchEntries {
public:
    void Unk0x004aadc0(const CUnkPlaneSet* p_view, CUnkBatchTarget* p_target, CUnkBatchCounts* p_counts);

    int m_unk0x00[2];
    CUnkBatchEntry** m_entries; // 0x08
    int m_count;                // 0x0c
    char m_unk0x10[0x30 - 0x10];
    int m_unk0x30;
};

#pragma auto_inline(off)
// Draws the batches that are in view and gives their number. The state is set only before the first one.
// FUNCTION: KNIGHTRIDER 0x004a9a90
int CBatch::Unk0x004a9a90(const CUnkPlaneSet* p_view, CUnkBatchTarget* p_target, bool* p_changed, int p_unk, CUnkBatchCounts* p_counts)
{
    int drawn = 0;
    for (int i = 0; i < m_count; i++) {
        CUnkBatch* batch = m_batches[i];
        CUnkBatchShape* shape = batch->m_shape;
        batch->m_unk0x08 = p_unk;
        if (!Unk0x0048eae0(p_view, reinterpret_cast<const CUnkSphere*>(shape->m_bound))) {
            drawn++;
            if (!*p_changed) {
                if (p_counts) {
                    p_counts->m_states++;
                }
                *p_changed = true;
                CUnkBatchState* state = m_unk0x24;
                if (state) {
                    p_target->Unk0xa4(shape->Unk0x78().Get(), state);
                }
                else {
                    p_target->Unk0xa4(shape->Unk0x78().Get(), shape->Unk0x7c().Get());
                }
            }
            CUnkBatchData* data = shape->m_data;
            if (batch->m_strips) {
                if (p_counts) {
                    p_counts->m_batches++;
                    p_counts->m_triangles += data->m_unk0x34;
                }
                p_target->Unk0xb0(data, 0, shape->m_place, shape->m_bound);
            }
            else {
                if (p_counts) {
                    p_counts->m_batches++;
                    p_counts->m_triangles += shape->m_data->m_indices / 3;
                }
                p_target->Unk0xac(data, 0, shape->m_place, shape->m_bound);
            }
        }
    }
    return drawn;
}
#pragma auto_inline(on)

// An entry with the same row as the one before it is passed over.
// FUNCTION: KNIGHTRIDER 0x004aadc0
void CUnkBatchEntries::Unk0x004aadc0(const CUnkPlaneSet* p_view, CUnkBatchTarget* p_target, CUnkBatchCounts* p_counts)
{
    CBatchMgr* row = 0;
    for (int i = 0; i < m_count; i++) {
        CUnkBatchEntry* entry = m_entries[i];
        if (!entry->m_hidden && entry->m_row != row) {
            row = entry->m_row;
            if (row) {
                for (int j = 0; j < row->m_count; j++) {
                    CBatch* batches = row->m_items[j];
                    bool changed = false;
                    batches->Unk0x004a9a90(p_view, p_target, &changed, m_unk0x30, p_counts);
                    if (changed) {
                        p_target->Unk0xa8();
                        changed = false;
                    }
                }
            }
        }
    }
}

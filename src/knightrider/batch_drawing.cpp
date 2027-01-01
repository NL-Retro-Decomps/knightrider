// Handing the batches of a row of entries to a target. CBatchMgr is the game's name (from its RTTI); the others are ours.

#include "davi_rc_ptr.h"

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
    virtual void V40(); virtual void V41();
    // clang-format on
    virtual void Unk0xa8(); // vtable+0xa8
};

class CBatchMgr {
public:
    void Unk0x004a9a90(void* p_first, CUnkBatchTarget* p_target, bool* p_changed, int p_unk, int p_last);
};

struct CUnkBatchRow {
    int m_unk0x00[2];
    CBatchMgr** m_items; // 0x08
    int m_count;         // 0x0c
};

// Its setter for m_row is in counted_setters.cpp (0x004aad60).
struct CUnkBatchEntry {
    char m_unk0x00[0x18];
    bool m_hidden; // 0x18
    char m_unk0x19[0x4c - 0x19];
    CUnkBatchRow* m_row; // 0x4c
};

class CUnkBatchEntries {
public:
    void Unk0x004aadc0(void* p_first, CUnkBatchTarget* p_target, int p_last);

    int m_unk0x00[2];
    CUnkBatchEntry** m_entries; // 0x08
    int m_count;                // 0x0c
    char m_unk0x10[0x30 - 0x10];
    int m_unk0x30;
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004a9a90
void CBatchMgr::Unk0x004a9a90(void* p_first, CUnkBatchTarget* p_target, bool* p_changed, int p_unk, int p_last)
{
}
#pragma auto_inline(on)

// An entry with the same row as the one before it is passed over.
// FUNCTION: KNIGHTRIDER 0x004aadc0
void CUnkBatchEntries::Unk0x004aadc0(void* p_first, CUnkBatchTarget* p_target, int p_last)
{
    CUnkBatchRow* row = 0;
    for (int i = 0; i < m_count; i++) {
        CUnkBatchEntry* entry = m_entries[i];
        if (!entry->m_hidden && entry->m_row != row) {
            row = entry->m_row;
            if (row) {
                for (int j = 0; j < row->m_count; j++) {
                    CBatchMgr* batches = row->m_items[j];
                    bool changed = false;
                    batches->Unk0x004a9a90(p_first, p_target, &changed, m_unk0x30, p_last);
                    if (changed) {
                        p_target->Unk0xa8();
                        changed = false;
                    }
                }
            }
        }
    }
}

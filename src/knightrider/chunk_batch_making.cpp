// Dividing the chunks of a race over batch managers. CBatchMgr is the game's name (from its RTTI), the others are ours.
// CUnkChunkSystem is the class that the RTTI calls CDaviRaceChunkSystem (chunk_system_end.cpp).

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CUnkCounted {
public:
    virtual ~CUnkCounted();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CBatchMgr : public CDaviRC {
public:
    CBatchMgr(int p_unk, void* p_source, CUnkCounted* p_unk0x3c); // array_member_destructors.cpp
    virtual ~CBatchMgr();

    char m_unk0x08[0x40 - 0x08];
};

class CUnk0x004aad60 {
public:
    void Unk0x004aad60(CDaviRCPtr<CDaviRC> p_object); // counted_setters.cpp: sets the batch of a chunk
};

// The program shares this function between rows (leaf_getters_50.cpp).
class CLeaf0x004a6a80 {
public:
    int* Unk0x004a6a80(int p_unk);

    int* m_items; // 0x00
};

struct CUnkBatchSettings {
    char m_unk0x00[0x08];
    int m_chunksPerBatch; // 0x08: "CombineChunks" in the file (0x004aa1c0, settings_loaders.cpp)
};

class CUnkChunkSystem {
public:
    void Unk0x004aa750(); // chunk_system_sun.cpp
    void Unk0x004aac70();

    int m_unk0x00[2];
    CLeaf0x004a6a80 m_chunks; // 0x08
    int m_count;              // 0x0c
    char m_unk0x10[0x2c - 0x10];
    CUnkBatchSettings* m_settings; // 0x2c
    int m_unk0x30;
    CDaviRCPtr<CUnkCounted> m_batchRoot; // 0x34
    char m_unk0x38[0x54 - 0x38];
    CDaviRCPtr<CUnkCounted> m_sunEffect; // 0x54
};

// Neighbouring chunks share a manager.
// FUNCTION: KNIGHTRIDER 0x004aac70
void CUnkChunkSystem::Unk0x004aac70()
{
    Unk0x004aa750();
    int batches = 0;
    CDaviRCPtr<CBatchMgr> batch;
    for (int i = 0; i < m_count; i++) {
        if (!batch.Get() || i % m_settings->m_chunksPerBatch == 0) {
            batch = new CBatchMgr(batches++, m_batchRoot.Get(), m_sunEffect.Get());
        }
        reinterpret_cast<CUnk0x004aad60*>(*m_chunks.Unk0x004a6a80(i))
            ->Unk0x004aad60(reinterpret_cast<const CDaviRCPtr<CDaviRC>&>(batch));
    }
}

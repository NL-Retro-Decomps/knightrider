// Taking an object out of the race chunk that shows it. CDaviRaceChunkVizMgr is the game's name (from its
// RTTI); the other names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

// What the object knows about where it is.
class CUnkMarked : public CDaviRC {
public:
    int m_chunk;   // 0x08
    bool m_shown;  // 0x0c
};

struct CUnkHolding0x004b6de0 {
    char m_unk0x00[0x40];
    CDaviRCPtr<CUnkMarked> m_object; // 0x40
};

void Unk0x004b6de0(CUnkHolding0x004b6de0* p_holder, CUnkMarked* p_value); // leaf_methods_assignments.cpp

class CUnkChunkUser : public CDaviRC {
public:
    CUnkHolding0x004b6de0* m_used; // 0x08
};

class CUnkEntryRef {
public:
    CUnkEntryRef& operator=(const CUnkEntryRef& p_other); // leaf_methods_thirteen.cpp
};

struct CUnkChunkPart {
    CUnkHolding0x004b6de0* Used() const
    {
        CUnkChunkUser* user = m_user.Get();
        return user ? user->m_used : 0;
    }

    CUnkChunkPart& operator=(const CUnkChunkPart& p_other)
    {
        reinterpret_cast<CUnkEntryRef*>(this)->operator=(*reinterpret_cast<const CUnkEntryRef*>(&p_other));
        return *this;
    }

    CDaviRCPtr<CUnkChunkUser> m_user;
};

void Unk0x004b3f10(CUnkChunkPart* p_first, CUnkChunkPart* p_last); // race_chunk_destructor.cpp

struct CUnkPartRow {
    int Find(const CUnkHolding0x004b6de0* p_object) const
    {
        for (int i = 0; i < m_count; i++) {
            if (m_items[i].Used() == p_object) {
                return i;
            }
        }
        return -1;
    }

    void Remove(int p_index)
    {
        CUnkChunkPart* to = m_items + p_index;
        CUnkChunkPart* end = m_items + m_count;
        for (CUnkChunkPart* from = m_items + p_index + 1; from != end; from++) {
            *to = *from;
            to++;
        }
        Unk0x004b3f10(m_items + m_count - 1, m_items + m_count);
        m_count--;
    }

    CUnkChunkPart* m_items; // 0x00
    int m_count;            // 0x04
};

struct CUnkVizChunk {
    char m_unk0x00[0x34];
    CUnkPartRow m_parts; // 0x34
};

struct CUnkVizChunks {
    char m_unk0x00[0x8];
    CUnkVizChunk** m_chunks; // 0x08
};

class CDaviRaceChunkVizMgr {
public:
    void Unk0x004b0b60(CUnkHolding0x004b6de0* p_object);

    char m_unk0x00[0x14];
    CUnkVizChunks* m_track; // 0x14
};

// Does not match yet: the search loop and the end of the function use other registers.
// FUNCTION: KNIGHTRIDER 0x004b0b60
void CDaviRaceChunkVizMgr::Unk0x004b0b60(CUnkHolding0x004b6de0* p_object)
{
    CUnkMarked* mark = p_object->m_object.Get();
    int index = mark->m_chunk;
    if (index >= 0 && mark->m_shown) {
        CUnkVizChunk* chunk = m_track->m_chunks[index];
        chunk->m_parts.Remove(chunk->m_parts.Find(p_object));
        mark->m_shown = false;
        Unk0x004b6de0(p_object, 0);
    }
}

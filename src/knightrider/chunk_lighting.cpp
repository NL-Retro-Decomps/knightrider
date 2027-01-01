// Gives the parts of a chunk a light. NiRefObject and NiDynamicEffectState are the program's names (from its RTTI),
// the others are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

extern int g_unk0x0065d218; // release_destructors.cpp

class NiRefObject {
public:
    NiRefObject()
    {
        m_refs = 0;
        g_unk0x0065d218++;
    }
    virtual ~NiRefObject() { g_unk0x0065d218--; }

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class NiDynamicEffectState : public NiRefObject {
public:
    NiDynamicEffectState()
    {
        m_unk0x08 = false;
        m_unk0x0c = 0;
        m_unk0x10 = 0;
        m_unk0x14 = 0;
        m_unk0x18 = 0;
        m_unk0x1c = 0;
        m_unk0x20 = 0;
    }
    virtual ~NiDynamicEffectState();

    void Unk0x00579340(void* p_effect);

    bool m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    int m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20;
};

struct IniSection;
struct IniEntry;

template <class T>
class DaviArray {
public:
    void Reserve(int p_capacity);
    int NextCapacity(int p_needed) const;
};

inline void* operator new(unsigned int, void* p_where)
{
    return p_where;
}

class CUnkEffectStateUser {
public:
    void Give(void* p_effect)
    {
        if (!m_state.Get()) {
            m_state = new NiDynamicEffectState;
        }
        m_state->Unk0x00579340(p_effect);
    }

    char m_unk0x00[0x24];
    CDaviRCPtr<NiDynamicEffectState> m_state; // 0x24
    bool m_lit; // 0x28
};

struct CUnkLitChunk {
    int m_unk0x00[2];
    CUnkEffectStateUser** m_parts; // 0x08
    int m_count; // 0x0c
};

struct CUnkLitChunks {
    int IndexOf(CUnkLitChunk* p_chunk) const
    {
        int last = m_count - 1;
        for (int i = 0; i <= last; i++) {
            if (m_items[i] == p_chunk) {
                return i;
            }
        }
        return -1;
    }
    void Add(CUnkLitChunk* const& p_chunk)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<IniEntry*>*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        new (m_items + m_count) CUnkLitChunk*(p_chunk);
        m_count++;
    }

    CUnkLitChunk** m_items;
    int m_count;
    int m_capacity;
};

struct CUnkLitPlace {
    char m_unk0x00[0x4c];
    CUnkLitChunk* m_chunk; // 0x4c
};

class CUnkConeLight {
public:
    void Unk0x004b35a0(CUnkLitPlace* p_place);

    int m_unk0x00[2];
    void* m_light; // 0x08
    char m_unk0x0c[0x28 - 0x0c];
    CUnkLitChunks m_chunks; // 0x28
};

// Each chunk gets it once.
// FUNCTION: KNIGHTRIDER 0x004b35a0
void CUnkConeLight::Unk0x004b35a0(CUnkLitPlace* p_place)
{
    CUnkLitChunk* chunk = p_place->m_chunk;
    if (chunk && m_chunks.IndexOf(chunk) < 0) {
        m_chunks.Add(chunk);
        int count = chunk->m_count;
        for (int i = 0; i < count; i++) {
            CUnkEffectStateUser* part = chunk->m_parts[i];
            if (part->m_lit) {
                part->Give(m_light);
            }
        }
    }
}

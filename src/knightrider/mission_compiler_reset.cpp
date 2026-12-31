// Emptying what the mission compiler has gathered. All names are ours, but CDaviRC, the game's.

#include "davi_array.h"

// Only its release, which is a call here (ini_file_system.cpp).
class CDaviRC {
public:
    void Release();
};

// The items of the first row (row_growth_and_walks.cpp).
struct CUnkAttachedPtr {
    CUnkAttachedPtr(const CUnkAttachedPtr& p_other);
    ~CUnkAttachedPtr();

    void* m_object;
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
inline void DestroyDeeper4(CUnkAttachedPtr* p_from, CUnkAttachedPtr* p_end)
{
    DestroyDeeper3(p_from, p_end);
}
inline void DestroyDeeper5(CUnkAttachedPtr* p_from, CUnkAttachedPtr* p_end)
{
    DestroyDeeper4(p_from, p_end);
}
template <>
inline void DestroyItems<CUnkAttachedPtr >(CUnkAttachedPtr* p_from, CUnkAttachedPtr* p_end)
{
    DestroyDeeper5(p_from, p_end);
}

// The row of davi_array.h for them, its clearing being a call here (row_growth_and_walks.cpp).
template <>
class DaviArray<CUnkAttachedPtr> {
public:
    void Clear(bool p_free);

    CUnkAttachedPtr* m_items;
    int m_count;
    int m_capacity;
};

struct CUnkChunkPart;
void Unk0x004b3f10(CUnkChunkPart* p_first, CUnkChunkPart* p_last); // race_chunk_destructor.cpp

struct CUnkChunkPart {
    void* m_user;
};

struct CUnkAttachedRow {
    void Empty()
    {
        CUnkAttachedPtr* end = m_items + m_count;
        DestroyItems(m_items, end);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CUnkAttachedPtr* m_items;
    int m_count;
    int m_capacity;
};

struct CUnkPartRow {
    void Empty()
    {
        Unk0x004b3f10(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CUnkChunkPart* m_items;
    int m_count;
    int m_capacity;
};

inline void UnkDrop(CDaviRC*& p_object)
{
    if (p_object) {
        p_object->Release();
    }
    p_object = 0;
}

class CUnkMissionGathered {
public:
    void Unk0x00437660();

    char m_unk0x00[0x78];
    int m_unk0x78;
    CUnkAttachedRow m_unk0x7c;
    CDaviRC* m_unk0x88;
    CDaviRC* m_unk0x8c;
    CDaviRC* m_unk0x90;
    CUnkPartRow m_unk0x94;
    CUnkPartRow m_unk0xa0;
    DaviArray<CUnkAttachedPtr> m_unk0xac;
};

// FUNCTION: KNIGHTRIDER 0x00437660
void CUnkMissionGathered::Unk0x00437660()
{
    m_unk0x78 = 0;
    UnkDrop(m_unk0x88);
    UnkDrop(m_unk0x8c);
    UnkDrop(m_unk0x90);
    m_unk0x7c.Empty();
    m_unk0x94.Empty();
    m_unk0xa0.Empty();
    m_unk0xac.Clear(true);
}

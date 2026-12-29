// The destructor of a race chunk. The class name is the game's (from its RTTI); the member and helper names
// are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

#pragma auto_inline(off)

// A counted object without the -1 on its release.
class CUnkPlainChunk {
public:
    virtual ~CUnkPlainChunk();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkChunkMesh {
public:
    virtual ~CUnkChunkMesh();
};

struct CUnkChunkCount {
    int m_unk0x00;
    int m_count; // 0x04
};

class CUnkChunkUsed {
public:
    virtual void Unk0x00(int p_flags);

    CUnkChunkCount* m_uses; // 0x04
};

class CUnkChunkUser : public CDaviRC {
public:
    CUnkChunkUsed* m_used; // 0x08
};

// The items of the first row: counted pointers.
typedef CDaviRCPtr<CDaviRC> CUnkChunkHeld;

// The items of the second row: the used object goes when only this user and one other still use it.
struct CUnkChunkPart {
    ~CUnkChunkPart()
    {
        CUnkChunkUser* user = m_user.Get();
        if (user && user->m_used && user->m_used->m_uses && user->m_used->m_uses->m_count - 1 == 1) {
            user->m_used->Unk0x00(user->m_used->m_uses->m_count - 1);
        }
    }

    CDaviRCPtr<CUnkChunkUser> m_user;
};

// FUNCTION: KNIGHTRIDER 0x004a8db0
void Unk0x004a8db0(CUnkChunkHeld* p_first, CUnkChunkHeld* p_last)
{
    for (; p_first != p_last; ++p_first) {
        p_first->~CUnkChunkHeld();
    }
}

// FUNCTION: KNIGHTRIDER 0x004b3f10
void Unk0x004b3f10(CUnkChunkPart* p_first, CUnkChunkPart* p_last)
{
    for (; p_first != p_last; ++p_first) {
        p_first->~CUnkChunkPart();
    }
}

struct CUnkChunkFirstRow {
    ~CUnkChunkFirstRow()
    {
        Unk0x004a8db0(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CUnkChunkHeld* m_items;
    int m_count;
    int m_capacity;
};

struct CUnkChunkSecondRow {
    ~CUnkChunkSecondRow()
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

// VTABLE: KNIGHTRIDER 0x00612a24
class CDaviRaceChunk {
public:
    virtual ~CDaviRaceChunk();

    char m_unk0x04[0x18];
    CUnkChunkMesh* m_mesh; // 0x1c
    CDaviRCPtr<CUnkPlainChunk> m_unk0x20;
    int m_unk0x24;
    CUnkChunkFirstRow m_unk0x28;
    CUnkChunkSecondRow m_unk0x34;
    int m_unk0x40[3];
    CDaviRCPtr<CDaviRC> m_unk0x4c;
    int m_unk0x50[3];
    CDaviRCPtr<CDaviRC> m_unk0x5c;
    CDaviRCPtr<CDaviRC> m_unk0x60;
    CDaviRCPtr<CDaviRC> m_unk0x64;
    DaviArray<int> m_unk0x68;
};

// FUNCTION: KNIGHTRIDER 0x004ad120
CDaviRaceChunk::~CDaviRaceChunk()
{
    delete m_mesh;
}

// SYNTHETIC: KNIGHTRIDER 0x004ad100
// CDaviRaceChunk::`scalar deleting destructor'

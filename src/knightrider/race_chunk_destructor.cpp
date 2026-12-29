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

// Destroy the items of the two rows: functions of the original that are not written here.
void Unk0x004a8db0(void* p_first, void* p_last);
void Unk0x004b3f10(void* p_first, void* p_last);

struct CUnkChunkFirstRow {
    ~CUnkChunkFirstRow()
    {
        Unk0x004a8db0(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    void** m_items;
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

    void** m_items;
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

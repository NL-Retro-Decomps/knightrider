// The deleting destructor of a list of chunks. NiDaviChunkListStreamable is the game's name (from its RTTI); the
// others are ours.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

#pragma auto_inline(off)

struct CUnkChunkRow {
    char m_unk0x00[0x14];
    CDaviRCPtr<CDaviRC> m_object; // 0x14
};

struct CUnkChunkRows {
    ~CUnkChunkRows()
    {
        DestroyItems(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CUnkChunkRow* m_items; // 0x00
    int m_count;           // 0x04
    int m_capacity;        // 0x08
};

// The base is the engine's; only its size and destructor are declared.
class CUnkNiBase0x0056ad60 {
public:
    virtual ~CUnkNiBase0x0056ad60();

    char m_unk0x04[0xdc];
};

// VTABLE: KNIGHTRIDER 0x00612afc
class NiDaviChunkListStreamable : public CUnkNiBase0x0056ad60 {
public:
    NiDaviChunkListStreamable();
    virtual ~NiDaviChunkListStreamable() {}

    CUnkChunkRows m_rows; // 0xe0
};

// SYNTHETIC: KNIGHTRIDER 0x004b1aa0
// NiDaviChunkListStreamable::`scalar deleting destructor'

// Only here so that the compiler writes the table and the deleting destructor.
NiDaviChunkListStreamable::NiDaviChunkListStreamable()
{
}

// The destructor of NiDaviPhysicsStreamable. The class name is the game's (from its RTTI); the other names are
// ours.

void Unk0x0044b2a0(void* p_block); // leaf_methods_three.cpp

class CLeaf0x004d1d50 {
public:
    void Unk0x004d1d50(); // leaf_getters_50d.cpp: the destructor of a row

    char m_unk0x00[8];
};

// The rows, which destroy themselves.
struct CUnkStreamableRows {
    ~CUnkStreamableRows()
    {
        CLeaf0x004d1d50* row = m_items;
        CLeaf0x004d1d50* end = row + m_count;
        for (; row != end; row++) {
            row->Unk0x004d1d50();
        }
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CLeaf0x004d1d50* m_items; // 0x00
    int m_count;              // 0x04
    int m_capacity;           // 0x08
};

struct CUnkStreamableEntry {
    void* m_block; // 0x00
    void* m_name;  // 0x04
};

// The base is the engine's; only its size and destructor are declared.
class CUnkNiBase0x0056ad60 {
public:
    virtual ~CUnkNiBase0x0056ad60();

    char m_unk0x04[0xdc];
};

// VTABLE: KNIGHTRIDER 0x00613890
class NiDaviPhysicsStreamable : public CUnkNiBase0x0056ad60 {
public:
    virtual ~NiDaviPhysicsStreamable();

    CUnkStreamableRows* m_data; // 0xe0
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004d1e50
NiDaviPhysicsStreamable::~NiDaviPhysicsStreamable()
{
    if (m_data) {
        for (int i = 0; i < m_data->m_count; i++) {
            CUnkStreamableEntry* entry = reinterpret_cast<CUnkStreamableEntry*>(m_data->m_items) + i;
            void* block = entry->m_block;
            entry->m_block = 0;
            if (block) {
                Unk0x0044b2a0(block);
            }
        }
        delete m_data;
    }
}

#pragma auto_inline(on)

// SYNTHETIC: KNIGHTRIDER 0x004d1e30
// NiDaviPhysicsStreamable::`scalar deleting destructor'

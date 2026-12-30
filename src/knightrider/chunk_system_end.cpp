// The destructor of CDaviRaceChunkSystem. The class name is the game's (from its RTTI); the other names are ours.
// CDaviRC is declared here without bodies, so that DeleteThis stays a call.

#include "davi_array.h"
#include "davi_string.h"

class CDaviRC {
public:
    void DeleteThis();

    virtual ~CDaviRC();

    __forceinline void Release()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }

    int m_refs; // 0x04
};

class CDaviObjectVirtual {
public:
    virtual ~CDaviObjectVirtual() {}
};

struct CUnkSystemCalledPointer {
    ~CUnkSystemCalledPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CDaviRC* m_object;
};

// Counted like CDaviRC, with the count marked before the object goes.
class CUnkSystemMarked {
public:
    virtual ~CUnkSystemMarked();

    __forceinline void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkSystemMarkedPointer {
    ~CUnkSystemMarkedPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkSystemMarked* m_object;
};

// Counted in the engine's own way: it goes when the last pointer goes.
class CUnkSystemObject {
public:
    virtual ~CUnkSystemObject();

    __forceinline void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkSystemObjectPointer {
    ~CUnkSystemObjectPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkSystemObject* m_object;
};

class CUnkChunkObject {
public:
    virtual ~CUnkChunkObject();
};

// The two lists that are emptied through their own function, declared as a whole.
struct IniEntry;
template <>
class DaviArray<IniEntry*> {
public:
    void Clear(bool p_free);
};

struct CUnkMenuValue;
template <>
class DaviArray<CUnkMenuValue> {
public:
    ~DaviArray() { Clear(true); }
    void Clear(bool p_free);

    void* m_items;  // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

struct CUnkRowOwner;
void Unk0x004b42f0(CUnkRowOwner* p_from, CUnkRowOwner* p_end); // leaf_methods_three.cpp

template <class T>
class CDaviRCPtr;
void Unk0x004a8db0(CDaviRCPtr<CDaviRC>* p_first, CDaviRCPtr<CDaviRC>* p_last); // race_chunk_destructor.cpp

struct CUnkHeldChunks {
    ~CUnkHeldChunks()
    {
        Unk0x004a8db0(reinterpret_cast<CDaviRCPtr<CDaviRC>*>(m_items),
                      reinterpret_cast<CDaviRCPtr<CDaviRC>*>(m_items + m_count));
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    void** m_items; // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

struct CUnkOwnedRow {
    char m_unk0x00[0x10];
};

struct CUnkOwnedRows {
    ~CUnkOwnedRows()
    {
        Unk0x004b42f0(reinterpret_cast<CUnkRowOwner*>(m_items), reinterpret_cast<CUnkRowOwner*>(m_items + m_count));
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CUnkOwnedRow* m_items; // 0x00
    int m_count;           // 0x04
    int m_capacity;        // 0x08
};

class CUnkChunkList : public DaviArray<int> {
public:
    int Number() const { return Count(); }
};

// VTABLE: KNIGHTRIDER 0x00612a68
class CDaviRaceChunkSystem : public CDaviObjectVirtual {
public:
    virtual ~CDaviRaceChunkSystem();

    int m_unk0x04;
    CUnkChunkList m_chunks;              // 0x08
    CUnkOwnedRows m_rows;                // 0x14
    CUnkSystemObjectPointer m_first;     // 0x20
    CUnkSystemMarkedPointer m_second;    // 0x24
    char m_unk0x28[0x2c - 0x28];
    void* m_buffer; // 0x2c
    char m_unk0x30[0x34 - 0x30];
    CUnkSystemObjectPointer m_third; // 0x34
    void* m_other;                   // 0x38
    CUnkHeldChunks m_held;           // 0x3c
    DaviArray<CUnkMenuValue> m_values; // 0x48
    CUnkSystemObjectPointer m_fourth;  // 0x54
    char m_unk0x58[0x7c - 0x58];
    CUnkSystemCalledPointer m_fifth; // 0x7c
    char m_unk0x80[0xb8 - 0x80];
    CUnkSystemCalledPointer m_sixth; // 0xb8
    DaviString m_name;               // 0xbc
};

// FUNCTION: KNIGHTRIDER 0x004ad900
CDaviRaceChunkSystem::~CDaviRaceChunkSystem()
{
    m_values.Clear(false);
    for (int i = 0; i < m_chunks.Number(); i++) {
        CUnkChunkObject* chunk = reinterpret_cast<CUnkChunkObject*>(m_chunks[i]);
        if (chunk) {
            delete chunk;
        }
    }
    reinterpret_cast<DaviArray<IniEntry*>*>(&m_chunks)->Clear(false);
    operator delete(m_buffer);
    m_buffer = 0;
    operator delete(m_other);
    m_other = 0;
}

// SYNTHETIC: KNIGHTRIDER 0x004ad8e0
// CDaviRaceChunkSystem::`scalar deleting destructor'

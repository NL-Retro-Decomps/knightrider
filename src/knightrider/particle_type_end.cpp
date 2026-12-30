// The destructor of CParticleSystemType. The class names CParticleSystemType and CDaviGameObjectType are the
// game's (from its RTTI); the other names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

struct IniEntry;
class CUnkSelfDeleting;

template <class T>
class DaviArray;

// The two kinds of list that are emptied through their own function, declared as a whole.
template <>
class DaviArray<IniEntry*> {
public:
    ~DaviArray() { Clear(true); }
    void Clear(bool p_free);

    void Free()
    {
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    IniEntry** m_items; // 0x00
    int m_count;        // 0x04
    int m_capacity;     // 0x08
};

template <>
class DaviArray<CDaviRCPtr<CUnkSelfDeleting> > {
public:
    ~DaviArray() { Clear(true); }
    void Clear(bool p_free);

    void Free();

    void* m_items;  // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

// The destructor of the elements of the last list stays a call.
class CUnkAddItemC;
template <>
class CDaviRCPtr<CUnkAddItemC> {
public:
    ~CDaviRCPtr();

    void* m_object;
};

inline void DaviArray<CDaviRCPtr<CUnkSelfDeleting> >::Free()
{
    CDaviRCPtr<CUnkAddItemC>* effect = static_cast<CDaviRCPtr<CUnkAddItemC>*>(m_items);
    CDaviRCPtr<CUnkAddItemC>* end = effect + m_count;
    for (; effect != end; effect++) {
        effect->~CDaviRCPtr<CUnkAddItemC>();
    }
    operator delete(m_items);
    m_capacity = 0;
    m_count = 0;
    m_items = 0;
}

class CUnkChainedTable {
public:
    void Unk0x004fb1c0(); // chained_table.cpp
};

// Declared in deleting_destructors.cpp too.
class CUnkOwnedTable {
public:
    virtual void Unk0x00();

    ~CUnkOwnedTable()
    {
        reinterpret_cast<CUnkChainedTable*>(this)->Unk0x004fb1c0();
        operator delete(m_chains);
    }

    int m_unk0x04;
    int m_unk0x08;
    void* m_chains; // 0x0c
};

// Counted in the engine's own way: it goes when the last pointer goes.
class CUnkParticlePicture {
public:
    virtual ~CUnkParticlePicture();

    __forceinline void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkParticlePicturePointer {
    ~CUnkParticlePicturePointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkParticlePicture* m_object;
};

// A list of values that need no destroying.
struct CUnkParticleRows {
    ~CUnkParticleRows() { Free(); }

    void Free()
    {
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    void** m_items; // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

class CDaviGameObjectType {
public:
    virtual ~CDaviGameObjectType();

    char m_unk0x04[0x50 - 4];
};

// VTABLE: KNIGHTRIDER 0x00613eec
class CParticleSystemType : public CDaviGameObjectType {
public:
    virtual ~CParticleSystemType();

    CDaviRCPtr<CDaviRC> m_shared;           // 0x50
    CUnkParticlePicturePointer m_texture;   // 0x54
    CUnkParticlePicturePointer m_material;  // 0x58
    CUnkParticlePicturePointer m_frames[4]; // 0x5c
    CUnkOwnedTable m_table;                 // 0x6c
    CUnkParticleRows m_blocks;              // 0x7c
    DaviArray<IniEntry*> m_names;           // 0x88
    DaviArray<IniEntry*> m_values;          // 0x94
    DaviArray<CDaviRCPtr<CUnkSelfDeleting> > m_effects; // 0xa0
};

// FUNCTION: KNIGHTRIDER 0x004e34d0
CParticleSystemType::~CParticleSystemType()
{
    int count = m_blocks.m_count;
    for (int i = 0; i < count; i++) {
        if (m_blocks.m_items[i]) {
            operator delete(m_blocks.m_items[i]);
        }
    }
    m_names.Free();
    m_effects.Free();
}

// SYNTHETIC: KNIGHTRIDER 0x004e34b0
// CParticleSystemType::`scalar deleting destructor'

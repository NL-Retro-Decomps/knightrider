// The destructor of CParticleSystemType. The class names CParticleSystemType and CDaviGameObjectType are the
// game's (from its RTTI); the other names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

struct IniEntry;
struct CUnkSelfDeleting;

// The two kinds of list that are emptied through their own function, declared as a whole.
template <>
class DaviArray<IniEntry*> {
public:
    ~DaviArray() { Clear(true); }
    void Clear(bool p_free);

    void Free()
    {
        DestroyItems(m_items, m_items + m_count);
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

// The destructor of the elements of the last list stays a call (0x004e353f).
class CUnkAddItemC {
public:
    virtual ~CUnkAddItemC();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};
template <>
class CDaviRCPtr<CUnkAddItemC> {
public:
    ~CDaviRCPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkAddItemC* m_object;
};

// The number of steps was found by trying, as in race_chunk_construction.cpp: with these the compiler calls the deleting
// destructor (0x0043c360) as the original does.
static inline void EndShape(CDaviRCPtr<CUnkAddItemC>* p_item) { p_item->~CDaviRCPtr<CUnkAddItemC>(); }
static inline void EndShape2(CDaviRCPtr<CUnkAddItemC>* p_item) { EndShape(p_item); }
static inline void EndShape3(CDaviRCPtr<CUnkAddItemC>* p_item) { EndShape2(p_item); }
static inline void EndShape4(CDaviRCPtr<CUnkAddItemC>* p_item) { EndShape3(p_item); }
static inline void EndShape5(CDaviRCPtr<CUnkAddItemC>* p_item) { EndShape4(p_item); }
static inline void EndShape6(CDaviRCPtr<CUnkAddItemC>* p_item) { EndShape5(p_item); }

static inline void EndShapes(CDaviRCPtr<CUnkAddItemC>* p_from, CDaviRCPtr<CUnkAddItemC>* p_end)
{
    for (; p_from != p_end; p_from++) {
        EndShape6(p_from);
    }
}

inline void DaviArray<CDaviRCPtr<CUnkSelfDeleting> >::Free()
{
    EndShapes(static_cast<CDaviRCPtr<CUnkAddItemC>*>(m_items), static_cast<CDaviRCPtr<CUnkAddItemC>*>(m_items) + m_count);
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

// The list of the free particles, which the destructor walks first.
class CUnkParticleBlocks : public DaviArray<int> {
public:
    int Number() const { return Count(); }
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

    CDaviRCPtr<CDaviRC> m_textures;             // 0x50
    CUnkParticlePicturePointer m_depthProperty; // 0x54: the NiZBufferProperty (0x004e4830)
    CUnkParticlePicturePointer m_colorProperty; // 0x58: the NiVertexColorProperty (0x004e48d0)
    CUnkParticlePicturePointer m_blends[4];     // 0x5c: a property for each way of blending (0x004e4970)
    CUnkOwnedTable m_properties;                // 0x6c: the properties by texture
    CUnkParticleBlocks m_freeParticles;         // 0x7c
    DaviArray<IniEntry*> m_free;                // 0x88: the free geometries
    DaviArray<IniEntry*> m_returned;            // 0x94: the geometries that were handed back (0x004e5390)
    DaviArray<CDaviRCPtr<CUnkSelfDeleting> > m_all; // 0xa0: all geometries
};

// FUNCTION: KNIGHTRIDER 0x004e34d0
CParticleSystemType::~CParticleSystemType()
{
    int count = m_freeParticles.Number();
    for (int i = 0; i < count; i++) {
        if (m_freeParticles[i]) {
            operator delete(reinterpret_cast<void*>(m_freeParticles[i]));
        }
    }
    m_free.Free();
    m_all.Free();
}

// SYNTHETIC: KNIGHTRIDER 0x004e34b0
// CParticleSystemType::`scalar deleting destructor'

// The destructor of CParticleSystem. The class names CParticleSystem and CDaviGameObject are the game's (from its
// RTTI); the other names are ours. CDaviRC is declared here without bodies, so that DeleteThis stays a call.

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

struct CUnkParticleCalledPointer {
    ~CUnkParticleCalledPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CDaviRC* m_object;
};

// Counted in the engine's own way: it goes when the last pointer goes.
class CUnkParticleObject {
public:
    virtual ~CUnkParticleObject();

    __forceinline void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkParticleObjectPointer {
    ~CUnkParticleObjectPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkParticleObject* m_object;
};

template <class T>
class CDaviRCPtr;

class CFixedProperty;
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr();

    CFixedProperty* m_object;
};

// The object behind a proxy, and what stands between them.
class CUnkParticleTarget {
public:
    virtual void Delete(int p_flags);

    CDaviRC* m_proxy; // 0x04
};

class CUnkParticleProxy {
public:
    int m_unk0x00;
    int m_unk0x04;
    CUnkParticleTarget* m_object; // 0x08
};

// A pointer that has its object deleted when only one other still keeps it.
struct CUnkParticleTargetPointer {
    ~CUnkParticleTargetPointer()
    {
        CUnkParticleProxy* proxy = reinterpret_cast<CUnkParticleProxy*>(m_proxy.m_object);
        if (proxy && proxy->m_object) {
            CUnkParticleTarget* object = proxy->m_object;
            if (object->m_proxy && object->m_proxy->m_refs - 1 == 1) {
                object->Delete(1);
            }
        }
    }

    CDaviRCPtr<CFixedProperty> m_proxy; // 0x00
};

struct IniEntry;

// The list that is emptied through its own function, declared as a whole.
template <>
class DaviArray<IniEntry*> {
public:
    ~DaviArray() { Clear(true); }
    void Clear(bool p_free);

    IniEntry** m_items; // 0x00
    int m_count;        // 0x04
    int m_capacity;     // 0x08
};

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();

    char m_unk0x04[0x1cc - 4];
};

// The node that the system is drawn with (NiParticleSystemNode), and its pointer back to the system. Another class has
// this name in key_close_and_pool.cpp: there it is the system.
struct CUnkParticleSource {
    char m_unk0x00[0x110];
    int m_unk0x110;
};

class CUnkOrders {
public:
    void Unk0x004e5a50(); // leaf_methods_three.cpp
};

// VTABLE: KNIGHTRIDER 0x00613f38
class CParticleSystem : public CDaviGameObject {
public:
    virtual ~CParticleSystem();

    CUnkParticleObjectPointer m_first;   // 0x1cc
    CUnkParticleObjectPointer m_second;  // 0x1d0
    char m_unk0x1d4[0x1e8 - 0x1d4];
    DaviString m_name;                   // 0x1e8
    DaviString m_path;                   // 0x1ec
    char m_unk0x1f0[0x1fc - 0x1f0];
    // The elements of these two are colours of 16 bytes (particle_system.h); int is right for the deletion only.
    DaviArray<int> m_startColors;        // 0x1fc
    DaviArray<int> m_endColors;          // 0x208
    char m_unk0x214[0x27c - 0x214];
    DaviArray<IniEntry*> m_geometries;   // 0x27c
    char m_unk0x288[0x294 - 0x288];
    CUnkParticleObjectPointer m_node;    // 0x294
    DaviArray<IniEntry*> m_particles;    // 0x298
    CUnkParticleTargetPointer m_target;  // 0x2a4
    CUnkParticleCalledPointer m_emitter; // 0x2a8
    char m_unk0x2ac[0x3dc - 0x2ac];
    CUnkParticleCalledPointer m_effect;  // 0x3dc
    char m_unk0x3e0[0x3ec - 0x3e0];
};

// FUNCTION: KNIGHTRIDER 0x004e5880
CParticleSystem::~CParticleSystem()
{
    if (m_node.m_object) {
        reinterpret_cast<CUnkParticleSource*>(m_node.m_object)->m_unk0x110 = 0;
    }
    reinterpret_cast<CUnkOrders*>(this)->Unk0x004e5a50();
}

// SYNTHETIC: KNIGHTRIDER 0x004e5860
// CParticleSystem::`scalar deleting destructor'

// The destructor of CAppGameObjectDedicated. The class names with CApp and CDavi are the game's (from its RTTI);
// the other names are ours. CDaviRC is declared here without bodies, so that its functions stay calls.

class CDaviRC {
public:
    void Release();

    virtual ~CDaviRC();

    int Refs() const { return m_refs; }

    int m_refs; // 0x04
};

class CLeaf0x00401c60 {
public:
    int Unk0x00401c60(); // leaf_getters_100d.cpp
};

class CFixedProperty;
template <class T>
class CDaviRCPtr {
public:
    ~CDaviRCPtr();

    T* m_object;
};

// The object behind a proxy, and what stands between them.
class CUnkDedicatedTarget {
public:
    virtual void Delete(int p_flags);

    CDaviRC* m_proxy; // 0x04
};

class CUnkDedicatedProxy : public CDaviRC {
public:
    CUnkDedicatedTarget* m_object; // 0x08
};

__forceinline void DropDedicatedTarget(CUnkDedicatedProxy* p_proxy)
{
    if (p_proxy && p_proxy->m_object) {
        CUnkDedicatedTarget* object = p_proxy->m_object;
        if (object->m_proxy && object->m_proxy->Refs() - 1 == 1) {
            object->Delete(1);
        }
    }
}

// Pointers that have their object deleted when only one other still keeps it.
struct CUnkDedicatedPointer {
    ~CUnkDedicatedPointer()
    {
        DropDedicatedTarget(m_proxy);
        if (m_proxy) {
            m_proxy->Release();
        }
    }

    CUnkDedicatedProxy* m_proxy; // 0x00
};

struct CUnkDedicatedProperty {
    ~CUnkDedicatedProperty()
    {
        DropDedicatedTarget(reinterpret_cast<CUnkDedicatedProxy*>(m_proxy.m_object));
    }

    CDaviRCPtr<CFixedProperty> m_proxy; // 0x00
};

struct CUnkDedicatedAsked {
    ~CUnkDedicatedAsked()
    {
        CUnkDedicatedProxy* proxy = reinterpret_cast<CUnkDedicatedProxy*>(m_proxy.m_object);
        if (proxy && proxy->m_object) {
            CUnkDedicatedTarget* object = proxy->m_object;
            if (reinterpret_cast<CLeaf0x00401c60*>(object)->Unk0x00401c60() == 1) {
                object->Delete(1);
            }
        }
    }

    CDaviRCPtr<CFixedProperty> m_proxy; // 0x00
};

// Counted like CDaviRC, with the count marked before the object goes.
class CUnkDedicatedMarked {
public:
    virtual ~CUnkDedicatedMarked();

    __forceinline void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkDedicatedMarkedPointer {
    ~CUnkDedicatedMarkedPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkDedicatedMarked* m_object;
};

class CDaviGameObjectPhysics {
public:
    virtual ~CDaviGameObjectPhysics(); // at 0x004bb4b0
};

__forceinline void DestroyPhysics(CDaviGameObjectPhysics* p_physics)
{
    if (p_physics) {
        p_physics->CDaviGameObjectPhysics::~CDaviGameObjectPhysics();
        operator delete(p_physics);
    }
}

// The base, named after its destructor.
class CUnkBase0x005294a0 {
public:
    virtual ~CUnkBase0x005294a0(); // at 0x005294a0

    char m_unk0x04[0xc4 - 4];
};

class CAppGameObjectDedicated : public CUnkBase0x005294a0 {
public:
    virtual ~CAppGameObjectDedicated();

    CDaviGameObjectPhysics* m_physics; // 0xc4
    char m_unk0xc8[0xf4 - 0xc8];
    CUnkDedicatedAsked m_asked;          // 0xf4
    CUnkDedicatedProperty m_first;       // 0xf8
    CUnkDedicatedProperty m_second;      // 0xfc
    CUnkDedicatedPointer m_third;        // 0x100
    CUnkDedicatedPointer m_fourth;       // 0x104
    CUnkDedicatedMarkedPointer m_marked; // 0x108
};

#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x005294a0
CUnkBase0x005294a0::~CUnkBase0x005294a0()
{
}

// FUNCTION: KNIGHTRIDER 0x00529340
CAppGameObjectDedicated::~CAppGameObjectDedicated()
{
    DestroyPhysics(m_physics);
}

#pragma auto_inline(on)

// SYNTHETIC: KNIGHTRIDER 0x00529320
// CAppGameObjectDedicated::`scalar deleting destructor'

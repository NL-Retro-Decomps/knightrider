// The constructors of the two menu properties that hold pointers: a font and a node. The class names of the
// properties are not known; these and the member names are ours.

#include "davi_array.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// As davi_rc.h, but the constructor is only declared: the original calls it here.
class CDaviRC {
public:
    CDaviRC();
    virtual ~CDaviRC();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }
    void DeleteThis();

    int m_refs; // 0x04
};

class CDaviMenuObject : public CDaviRC {
public:
    virtual void* Unk0x00490a70();
};

class CDaviMenuPropertyBase : public CDaviMenuObject {
public:
    CDaviMenuPropertyBase(const DaviString& p_name, bool p_flag)
        : m_unk0x08(0), m_name(p_name), m_unk0x10(p_flag), m_unk0x11(false)
    {
    }

    int m_unk0x08;     // 0x08
    DaviString m_name; // 0x0c
    bool m_unk0x10;    // 0x10
    bool m_unk0x11;    // 0x11
    DaviArray<int> m_unk0x14; // 0x14
    DaviArray<int> m_unk0x20; // 0x20
};

class CUnkHeldFont : public CDaviRC {
public:
    void ReleaseInPlace()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }
};

// The original lets the first value go in place and calls DeleteThis (0x00401c20) for the others.
static inline void SetInPlace(CDaviRCPtr<CUnkHeldFont>& p_to, const CDaviRCPtr<CUnkHeldFont>& p_value)
{
    if (p_value.Get()) {
        p_value.Get()->AddRef();
    }
    if (p_to.Get()) {
        p_to.Get()->ReleaseInPlace();
    }
    reinterpret_cast<CUnkHeldFont*&>(p_to) = p_value.Get();
}

// VTABLE: KNIGHTRIDER 0x00612770
// class CUnkValue0x004a7fb0

class CUnkValue0x004a7fb0 : public CDaviMenuPropertyBase {
public:
    CUnkValue0x004a7fb0(const DaviString& p_name, CDaviRCPtr<CUnkHeldFont> p_value, bool p_flag);

    CDaviRCPtr<CUnkHeldFont> m_values[3]; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x004a7fb0
CUnkValue0x004a7fb0::CUnkValue0x004a7fb0(const DaviString& p_name, CDaviRCPtr<CUnkHeldFont> p_value, bool p_flag)
    : CDaviMenuPropertyBase(p_name, p_flag)
{
    SetInPlace(m_values[0], p_value);
    m_values[1] = p_value;
    m_values[2] = p_value;
}

// Only the reference count of the node, as in menu_property_node.cpp.
class NiNode {
public:
    virtual ~NiNode();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: release
};

// The game's NiPointer<NiNode> stands here as a CDaviRCPtr, which compiles alike; its end is a call.
template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr() : m_object(0) {}
    ~CDaviRCPtr()
    {
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
    }
    void operator=(const CDaviRCPtr<NiNode>& p_other)
    {
        if (p_other.m_object) {
            p_other.m_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_other.m_object;
    }

    NiNode* m_object; // 0x00
};

// VTABLE: KNIGHTRIDER 0x006127d0
// class CUnkValue0x004a8490

class CUnkValue0x004a8490 : public CDaviMenuPropertyBase {
public:
    CUnkValue0x004a8490(const DaviString& p_name, CDaviRCPtr<NiNode> p_value, bool p_flag);

    CDaviRCPtr<NiNode> m_values[3]; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x004a8490
CUnkValue0x004a8490::CUnkValue0x004a8490(const DaviString& p_name, CDaviRCPtr<NiNode> p_value, bool p_flag)
    : CDaviMenuPropertyBase(p_name, p_flag)
{
    m_values[0] = p_value;
    m_values[1] = p_value;
    m_values[2] = p_value;
}

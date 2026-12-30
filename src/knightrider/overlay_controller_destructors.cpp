// The destructors of the overlay controller and the one for KITT's information. The class names are the game's
// (from its RTTI and the names of its templates); the member and helper names are ours.

#include "davi_rc_ptr.h"
#include "davi_string.h"

#pragma auto_inline(off)

// CDaviRC, with both of its functions only declared: the original calls them.
class CDaviRC {
public:
    virtual ~CDaviRC();

    void Release();
    void DeleteThis();
    void Unref()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }
    void Drop()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkUseCount {
    int m_unk0x00;
    int m_count; // 0x04
};

class CLeaf0x00401c60 {
public:
    virtual void Unk0x00(int p_flags);

    int Unk0x00401c60() { return m_uses ? m_uses->m_count - 1 : 0; }

    CUnkUseCount* m_uses; // 0x04
};

class CFixedProperty : public CDaviRC {
public:
    CLeaf0x00401c60* m_object; // 0x08
};

// The destructor of this pointer is a call in the original; emptying it is not.
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr();

    void Empty()
    {
        if (m_object) {
            m_object->Release();
        }
        m_object = 0;
    }

    CFixedProperty* Get() const { return m_object; }

    CFixedProperty* m_object;
};

class CDaviGameObject;

// A reference to a user of an object, which deletes that object when only it and one other still use it.
template <class T>
class CDaviObjectPtr {
public:
    __forceinline ~CDaviObjectPtr()
    {
        CFixedProperty* proxy = m_proxy.Get();
        if (proxy && proxy->m_object) {
            CLeaf0x00401c60* object = proxy->m_object;
            if (object->Unk0x00401c60() == 1) {
                object->Unk0x00(1);
            }
        }
    }

    CDaviRCPtr<CFixedProperty> m_proxy;
};

// The destructor of this one is a call in the original.
template <>
class CDaviObjectPtr<CDaviGameObject> {
public:
    ~CDaviObjectPtr();

    void* m_proxy;
};

// The one of the seventh reference: its pointer is released in place.
class CUnkOtherProxy : public CFixedProperty {
public:
    void Release()
    {
        CDaviRC::Release();
    }
};

struct CUnkOtherRef {
    ~CUnkOtherRef()
    {
        CUnkOtherProxy* proxy = m_proxy.Get();
        if (proxy && proxy->m_object) {
            CLeaf0x00401c60* object = proxy->m_object;
            if (object->Unk0x00401c60() == 1) {
                object->Unk0x00(1);
            }
        }
    }

    CDaviRCPtr<CUnkOtherProxy> m_proxy;
};

class CUnkOwnCounted {
public:
    void Unk0x00403d90();
};

// A counted object of the scene, released without the -1.
class CUnkOverlayThing {
public:
    virtual ~CUnkOverlayThing();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0x17c - 0x08];
    CUnkOwnCounted* m_unk0x17c;
};

// The counted pointer at 0x0c: put in place with the -1 when emptied, a call of DeleteThis when destroyed.
struct CUnkHeldRc {
    ~CUnkHeldRc()
    {
        CDaviRC* object = m_object;
        if (object) {
            object->Unref();
        }
    }

    void Empty()
    {
        CDaviRC* object = m_object;
        if (object) {
            object->Drop();
            m_object = 0;
        }
    }

    CDaviRC* m_object;
};

struct CUnkAttachedPtr; // row_growth_and_walks.cpp
class CUnkOverlayShown;

// The clearing of this row is a call in the original: it is only declared here.
template <class T>
class DaviArray {
public:
    ~DaviArray() { Clear(true); }
    void Clear(bool p_free);

    T* m_items;
    int m_count;
    int m_capacity;
};

class CDaviObjectVirtual {
public:
    virtual ~CDaviObjectVirtual() {}
};

class CAppOverlayController : public CDaviObjectVirtual {
public:
    virtual ~CAppOverlayController();

    int m_unk0x04;
    int m_unk0x08;
    CUnkHeldRc m_unk0x0c;
    CDaviRCPtr<CUnkOverlayThing> m_unk0x10;
    DaviArray<CUnkAttachedPtr> m_unk0x14;
    CDaviObjectPtr<CUnkOverlayShown> m_unk0x20;
};

// FUNCTION: KNIGHTRIDER 0x0041c1b0
CAppOverlayController::~CAppOverlayController()
{
    CUnkOverlayThing* thing = m_unk0x10.Get();
    if (thing) {
        if (thing->m_unk0x17c) {
            thing->m_unk0x17c->Unk0x00403d90();
        }
        thing->m_unk0x17c = 0;
    }
    m_unk0x08 = 0;
    m_unk0x0c.Empty();
    m_unk0x10 = static_cast<CUnkOverlayThing*>(0);
    m_unk0x20.m_proxy.Empty();
}

// SYNTHETIC: KNIGHTRIDER 0x0041c190
// CAppOverlayController::`scalar deleting destructor'

class CAppOverlayControllerKittInfo : public CAppOverlayController {
public:
    virtual ~CAppOverlayControllerKittInfo();

    CDaviObjectPtr<CDaviGameObject> m_unk0x24;
    CDaviObjectPtr<CDaviGameObject> m_unk0x28;
    CDaviObjectPtr<CDaviGameObject> m_unk0x2c;
    CDaviObjectPtr<CDaviGameObject> m_unk0x30;
    CDaviObjectPtr<CDaviGameObject> m_unk0x34;
    CDaviObjectPtr<CDaviGameObject> m_unk0x38;
    CDaviObjectPtr<CDaviGameObject> m_unk0x3c;
    CDaviObjectPtr<CUnkOverlayShown> m_unk0x40;
    CDaviObjectPtr<CUnkOverlayShown> m_unk0x44;
    CDaviObjectPtr<CUnkOverlayShown> m_unk0x48;
    CDaviObjectPtr<CUnkOverlayShown> m_unk0x4c;
    CDaviObjectPtr<CUnkOverlayShown> m_unk0x50;
    CUnkOtherRef m_unk0x54;
    CDaviObjectPtr<CUnkOverlayShown> m_unk0x58;
    CDaviObjectPtr<CUnkOverlayShown> m_unk0x5c;
    DaviString m_unk0x60;
};

// FUNCTION: KNIGHTRIDER 0x0041c530
CAppOverlayControllerKittInfo::~CAppOverlayControllerKittInfo()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0041c510
// CAppOverlayControllerKittInfo::`scalar deleting destructor'

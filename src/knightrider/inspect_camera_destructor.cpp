// The destructor of the target inspect camera property. The class names are the game's (from its RTTI and the
// names of its templates); the member and helper names are ours.

#define DAVI_RC_CALLS_DELETE_THIS

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

#pragma auto_inline(off)

class CFixedProperty;

// The release of one property is a call in the original: the destructor of this pointer is only declared.
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr();

    CFixedProperty* m_object;
};

// A counted object with the -1 on its release, put in place.
class CUnkHeldInspect {
public:
    virtual ~CUnkHeldInspect();

    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

// The same without the -1.
class CUnkPlainInspect {
public:
    virtual ~CUnkPlainInspect();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkInspectCount {
    int m_unk0x00;
    int m_count; // 0x04
};

class CUnkInspectUsed {
public:
    virtual void Unk0x00(int p_flags);

    CUnkInspectCount* m_uses; // 0x04
};

struct CUnkInspectUser {
    int m_unk0x00[2];
    CUnkInspectUsed* m_used; // 0x08
};

// A reference to a user of an object, which deletes that object when only it and one other still use it.
struct CUnkInspectRef {
    ~CUnkInspectRef()
    {
        CUnkInspectUser* user = reinterpret_cast<CUnkInspectUser*>(m_user.m_object);
        if (user && user->m_used && user->m_used->m_uses && user->m_used->m_uses->m_count - 1 == 1) {
            user->m_used->Unk0x00(1);
        }
    }

    CDaviRCPtr<CFixedProperty> m_user;
};

// The scene of counted_constructors_two.cpp, held by value.
class CDaviNiScene {
public:
    virtual ~CDaviNiScene();

    char m_unk0x04[0x2c];
};

struct CUnkMenuValue {
    int m_unk0x00;
};

// The clearing of this row is a call in the original: it is only declared here.
template <>
class DaviArray<CUnkMenuValue> {
public:
    ~DaviArray() { Clear(true); }
    void Clear(bool p_free);

    CUnkMenuValue* m_items;
    int m_count;
    int m_capacity;
};

class CDaviCameraPropertyStatic {
public:
    virtual ~CDaviCameraPropertyStatic();

    char m_unk0x04[8];
};

class CAppCameraPropertyStaticTargetInspect : public CDaviCameraPropertyStatic {
public:
    virtual ~CAppCameraPropertyStaticTargetInspect();

    int m_unk0x0c;
    CUnkInspectRef m_unk0x10;
    CDaviNiScene m_unk0x14;
    CDaviRCPtr<CUnkPlainInspect> m_unk0x44;
    CDaviRCPtr<CUnkPlainInspect> m_unk0x48;
    CDaviRCPtr<CUnkPlainInspect> m_unk0x4c;
    CDaviRCPtr<CUnkPlainInspect> m_unk0x50;
    DaviArray<CUnkMenuValue> m_unk0x54;
    int m_unk0x60;
    CDaviRCPtr<CDaviRC> m_unk0x64;
    CDaviRCPtr<CUnkHeldInspect> m_unk0x68;
    CDaviRCPtr<CDaviRC> m_unk0x6c;
    CDaviRCPtr<CUnkHeldInspect> m_unk0x70;
};

// FUNCTION: KNIGHTRIDER 0x00405ef0
CAppCameraPropertyStaticTargetInspect::~CAppCameraPropertyStaticTargetInspect()
{
}

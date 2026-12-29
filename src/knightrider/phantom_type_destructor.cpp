// The destructor of the type of the vehicle detection phantom. The class names are the game's (from its RTTI);
// the member and helper names are ours.

#include "davi_array.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#pragma auto_inline(off)

class CDaviGameObjectType {
public:
    virtual ~CDaviGameObjectType();

    char m_unk0x04[0x30];
};

class CDaviGameObjectPhantomType : public CDaviGameObjectType {};

class CFixedProperty;

// The destructor of this pointer is a call in the original.
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr();

    CFixedProperty* m_object;
};

class CLeaf0x00401c60 {
public:
    int Unk0x00401c60();
};

class CUnkPhantomUsed {
public:
    virtual void Unk0x00(int p_flags);
};

struct CUnkPhantomUser {
    int m_unk0x00[2];
    CUnkPhantomUsed* m_used; // 0x08
};

// A reference to a user of an object, which deletes that object when only it and one other still use it.
struct CUnkPhantomRef {
    ~CUnkPhantomRef()
    {
        CUnkPhantomUser* user = reinterpret_cast<CUnkPhantomUser*>(m_user.m_object);
        if (user) {
            CUnkPhantomUsed* used = user->m_used;
            if (used && reinterpret_cast<CLeaf0x00401c60*>(used)->Unk0x00401c60() == 1) {
                used->Unk0x00(1);
            }
        }
    }

    CDaviRCPtr<CFixedProperty> m_user;
};

class CVehicleDetectionPhantomObjectType : public CDaviGameObjectPhantomType {
public:
    virtual ~CVehicleDetectionPhantomObjectType();

    int m_unk0x34;
    DaviString m_unk0x38;
    bool m_unk0x3c;
    DaviArray<CUnkPhantomRef> m_unk0x40;
    DaviString m_unk0x4c;
};

// FUNCTION: KNIGHTRIDER 0x0050d080
CVehicleDetectionPhantomObjectType::~CVehicleDetectionPhantomObjectType()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0050d060
// CVehicleDetectionPhantomObjectType::`scalar deleting destructor'

// The destructors of two classes with counting pointers and arrays of them. The class names are the game's
// (from its RTTI); the factories declare them without their members. The member names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// What a counting pointer of its own kind points to: it deletes itself where it is released.
struct CUnkTrailObject {
    virtual ~CUnkTrailObject();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
};

// The destructor of the base is the one the classes between leave in place (0x004bde50).
class CDaviGameObjectType {
public:
    virtual ~CDaviGameObjectType();
};

class CRaceGameObjectEntityType : public CDaviGameObjectType {
};

// VTABLE: KNIGHTRIDER 0x0061489c
class CEffectTrail : public CDaviGameObject {
public:
    virtual ~CEffectTrail();

    char m_unk0x04[0xc8 - 4];
    DaviString m_unk0xc8;
    int m_unk0xcc;
    CDaviRCPtr<CDaviRC> m_unk0xd0;
    CDaviRCPtr<CUnkTrailObject> m_unk0xd4;
    CDaviRCPtr<CUnkTrailObject> m_unk0xd8;
    char m_unk0xdc[0xc];
    CDaviRCPtr<CUnkTrailObject> m_unk0xe8;
    char m_unk0xec[0x118 - 0xec];
    void* m_unk0x118;
};

// VTABLE: KNIGHTRIDER 0x00615b28
class CAICheapTrafficVehicleType : public CRaceGameObjectEntityType {
public:
    virtual ~CAICheapTrafficVehicleType();

    char m_unk0x04[0x34 - 4];
    CDaviRCPtr<CDaviRC> m_unk0x34;
    DaviArray<CDaviRCPtr<CUnkTrailObject> > m_unk0x38;
};

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x004fa120
CEffectTrail::~CEffectTrail()
{
    delete m_unk0x118;
}

// FUNCTION: KNIGHTRIDER 0x0051f990
CAICheapTrafficVehicleType::~CAICheapTrafficVehicleType()
{
}

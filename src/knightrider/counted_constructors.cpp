// Constructors of reference counted classes and of the traffic generators. The class names are the game's (from
// its RTTI); the member names are ours and many types are not known.

// The release of the elements of CBatch calls CDaviRC::DeleteThis.
#define DAVI_RC_CALLS_DELETE_THIS

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "vehicle_sirene_adapter.h"
#include "zeroed.h"

struct CUnkMarkPair {
    CUnkMarkPair();

    int m_first;
    int m_second;
};

extern CUnkMarkPair g_unk0x0065bc58; // zeroed_globals_split.cpp

struct CUnkCoronaLink : public CUnkSirenePtr {
    // The pointer to the member LIKELY only serves the match: it keeps the compiler from putting the release (0x00401c40) in
    // place.
    void Clear()
    {
        if (m_object) {
            (reinterpret_cast<CDaviRC*>(m_object)->*(&CDaviRC::Release))();
        }
        m_object = 0;
    }
};

// The two adapters have the same members.
// SYNTHETIC: KNIGHTRIDER 0x0050c180
// CVehicleCoronaAdapter::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x0061510c
class CVehicleCoronaAdapter : public CDaviRC {
public:
    CVehicleCoronaAdapter(const DaviString& p_name);
    virtual ~CVehicleCoronaAdapter()
    {
        static_cast<CUnkCoronaLink&>(m_unk0x1c).Clear();
    }

    DaviString m_name; // 0x08
    bool m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    int m_unk0x18;
    CUnkSirenePtr m_unk0x1c; // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x0050c120
CVehicleCoronaAdapter::CVehicleCoronaAdapter(const DaviString& p_name)
    : m_name(p_name), m_unk0x0c(false), m_unk0x10(0x11), m_unk0x14(g_unk0x0065bc58.m_first),
      m_unk0x18(g_unk0x0065bc58.m_second),
      m_unk0x1c(0)
{
}

// FUNCTION: KNIGHTRIDER 0x00514ac0
CVehicleSireneAdapter::CVehicleSireneAdapter(const DaviString& p_name)
    : m_name(p_name), m_unk0x0c(false), m_unk0x10(0x11), m_unk0x14(g_unk0x0065bc58.m_first),
      m_unk0x18(g_unk0x0065bc58.m_second),
      m_unk0x1c(0)
{
}

class CDaviGameObject;

// The rows' elements are destroyed by a call.
template <class T>
class CDaviObjectPtr;

template <>
class CDaviObjectPtr<CDaviGameObject> {
public:
    ~CDaviObjectPtr();

    void* m_proxy;
};

// What the lantern's owner pointer counts; its release does not mark the count.
class CUnkLanternOwner {
public:
    virtual ~CUnkLanternOwner();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// VTABLE: KNIGHTRIDER 0x006162a0
class CGOLantern : public CDaviRC {
public:
    CGOLantern(CDaviRC* p_owner, float p_viewingDistance);

    DaviArray<int> m_unk0x08;
    DaviArray<CDaviObjectPtr<CDaviGameObject> > m_unk0x14;
    float m_viewingDistance;
    int m_unk0x24;
    CDaviRCPtr<CUnkLanternOwner> m_owner; // 0x28
};

// SYNTHETIC: KNIGHTRIDER 0x0052c810
// CGOLantern::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x0052c7d0
CGOLantern::CGOLantern(CDaviRC* p_owner, float p_viewingDistance)
    : m_viewingDistance(p_viewingDistance), m_unk0x24(0), m_owner(reinterpret_cast<CUnkLanternOwner*>(p_owner))
{
}

// What CBatch releases last. name guessed
class CUnkBatchCounted {
public:
    virtual ~CUnkBatchCounted();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// VTABLE: KNIGHTRIDER 0x00612998
class CBatch : public CDaviRC {
public:
    CBatch(const int& p_unk0, int p_unk1);
    DaviArray<CDaviRCPtr<CDaviRC> > m_unk0x08;
    int m_unk0x14;
    int m_unk0x18;
    int m_unk0x1c;
    bool m_unk0x20;
    CDaviRCPtr<CUnkBatchCounted> m_unk0x24;
    bool m_unk0x28;
};

// SYNTHETIC: KNIGHTRIDER 0x004a98e0
// CBatch::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x004a98a0
CBatch::CBatch(const int& p_unk0, int p_unk1)
    : m_unk0x14(p_unk0), m_unk0x18(p_unk1), m_unk0x1c(-1), m_unk0x20(false), m_unk0x28(false)
{
}

// Two flags and numbers that the constructor sets (0x00526610).
struct CUnkDefaults0x00526610 {
    CUnkDefaults0x00526610();

    int m_unk0x00[7];
};

// As in deleting_destructors3.cpp, which has the destructor of CAITrafficGeneratorBase.
struct CUnkTrafficName {
    DaviString m_unk0x00;
    DaviString m_unk0x04;
    char m_unk0x08[0xc];
};

// VTABLE: KNIGHTRIDER 0x00615e18
class CTrafficGenerator {
public:
    CTrafficGenerator() {}
    virtual ~CTrafficGenerator();
};

// VTABLE: KNIGHTRIDER 0x00615df8
class CAITrafficGeneratorBase : public CTrafficGenerator {
public:
    CAITrafficGeneratorBase(bool p_unk);
    virtual ~CAITrafficGeneratorBase();

    CUnkDefaults0x00526610 m_unk0x04;
    DaviArray<CUnkTrafficName> m_unk0x20;
    float m_wait; // 0x2c: as in sibling_shapes.cpp
    bool m_unk0x30;
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x00526690
CAITrafficGeneratorBase::CAITrafficGeneratorBase(bool p_unk)
    : m_wait(0.0f)
{
    m_unk0x30 = p_unk;
}
#pragma auto_inline(on)

// VTABLE: KNIGHTRIDER 0x00615b08
class CAICheapTrafficGenerator : public CAITrafficGeneratorBase {
public:
    CAICheapTrafficGenerator(bool p_unk);
    virtual ~CAICheapTrafficGenerator();

    CUnkZeroed<int> m_unk0x34;
    int m_unk0x38;
    int m_unk0x3c;
    int m_unk0x40;
    int m_unk0x44;
    int m_unk0x48;
    int m_unk0x4c;
};

// FUNCTION: KNIGHTRIDER 0x0051ef30
CAICheapTrafficGenerator::CAICheapTrafficGenerator(bool p_unk)
    : CAITrafficGeneratorBase(p_unk), m_unk0x38(0), m_unk0x3c(0), m_unk0x40(0), m_unk0x44(0),
      m_unk0x48(0), m_unk0x4c(0)
{
}

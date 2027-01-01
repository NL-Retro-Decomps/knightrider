// Constructors of counted objects, and copies of pairs of counted pointers. The class names with a virtual table are
// the game's (from its RTTI, data/classes.tsv); the other names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

// The first byte of these pairs is copied once more: they have an empty base (LIKELY; it gives the same code).
struct CUnkEmptyBase {};

struct CUnkCountedPairAndFlag : public CUnkEmptyBase {
    CUnkCountedPairAndFlag(const CUnkCountedPairAndFlag& p_other);

    CDaviRCPtr<CDaviRC> m_first;  // 0x00
    CDaviRCPtr<CDaviRC> m_second; // 0x04
    bool m_unk0x08;               // 0x08
};

// FUNCTION: KNIGHTRIDER 0x00490280
CUnkCountedPairAndFlag::CUnkCountedPairAndFlag(const CUnkCountedPairAndFlag& p_other)
    : CUnkEmptyBase(p_other), m_first(p_other.m_first), m_second(p_other.m_second), m_unk0x08(p_other.m_unk0x08)
{
}

struct CUnkCountedPair : public CUnkEmptyBase {
    CUnkCountedPair(const CUnkCountedPair& p_other);

    CDaviRCPtr<CDaviRC> m_first;  // 0x00
    CDaviRCPtr<CDaviRC> m_second; // 0x04
};

// FUNCTION: KNIGHTRIDER 0x004b3df0
CUnkCountedPair::CUnkCountedPair(const CUnkCountedPair& p_other)
    : CUnkEmptyBase(p_other), m_first(p_other.m_first), m_second(p_other.m_second)
{
}

struct CUnkChangerState {
    CUnkChangerState() : m_unk0x00(0), m_unk0x04(0), m_unk0x08(0) {}

    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
};

// VTABLE: KNIGHTRIDER 0x00614d90
class CDaviPropertyChanger : public CDaviRC {
public:
    CDaviPropertyChanger(int p_unk0, int p_unk1, bool p_unk2);
    void Unk0x00502310(int p_unk0, int p_unk1);

    CUnkChangerState m_unk0x08; // 0x08
    bool m_unk0x14;             // 0x14
    bool m_unk0x15;             // 0x15
};

// FUNCTION: KNIGHTRIDER 0x005022d0
CDaviPropertyChanger::CDaviPropertyChanger(int p_unk0, int p_unk1, bool p_unk2) : m_unk0x14(p_unk2), m_unk0x15(false)
{
    Unk0x00502310(p_unk0, p_unk1);
}

class CDaviObjectWithRefProp {
public:
    void Unk0x004da6b0(); // ref_prop_on_demand.cpp

    CDaviRC* Proxy()
    {
        Unk0x004da6b0();
        return m_proxy;
    }

    int m_unk0x00;
    CDaviRC* m_proxy; // 0x04
};

// VTABLE: KNIGHTRIDER 0x0060f744
class CParticleSystemDirector : public CDaviRC {
public:
    CParticleSystemDirector() {}
};

// VTABLE: KNIGHTRIDER 0x00615328
class CVehicleParticleSystemDirector : public CParticleSystemDirector {
public:
    CVehicleParticleSystemDirector(CDaviObjectWithRefProp* p_object, void* p_adapter);
    virtual void Unk0x00513cd0(int p_system, int p_step); // vehicle_particle_directing.cpp

    CDaviRCPtr<CDaviRC> m_object; // 0x08: the proxy of the vehicle
    void* m_adapter;              // 0x0c: the CVehicleParticleSystemAdapter that makes this (0x00513b60)
};

// FUNCTION: KNIGHTRIDER 0x00513bf0
CVehicleParticleSystemDirector::CVehicleParticleSystemDirector(CDaviObjectWithRefProp* p_object, void* p_adapter)
    : m_object(p_object == 0 ? 0 : p_object->Proxy())
{
    m_adapter = p_adapter;
}

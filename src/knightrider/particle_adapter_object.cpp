// The particle system adapter of a vehicle gets the object it follows. CVehicle, CDaviGameObject,
// CDaviObjectWithRefProp and the two adapter classes are the game's names (from its RTTI); the others are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
};

class CVehicle : public CDaviGameObject {};

class CDaviObjectWithRefProp;
class CUnkHeldRef;

class CUnkShownObject {
public:
    void Unk0x004e74f0(CDaviObjectWithRefProp* p_source); // camera_target_of_kitt.cpp
};

class CUnkHolder0x004e75b0 {
public:
    void Unk0x004e75b0(CUnkHeldRef* p_value); // ref_setters.cpp
};

struct CUnkAdapterSystem {
    char m_unk0x00[0x08];
    CUnkShownObject* m_shown; // 0x08

    CUnkHolder0x004e75b0* Holder() const { return reinterpret_cast<CUnkHolder0x004e75b0*>(m_shown); }
};

class CVehicleParticleSystemDirector : public CDaviRC {
public:
    CVehicleParticleSystemDirector(CDaviObjectWithRefProp* p_object, void* p_adapter); // counted_pair_copies.cpp

    char m_unk0x08[0x10 - 0x08];
};

class CVehicleParticleSystemAdapter {
public:
    void Unk0x00513b60(CDaviGameObject* p_object);

    char m_unk0x00[0x1c];
    CUnkAdapterSystem* m_system;                          // 0x1c
    CDaviRCPtr<CVehicleParticleSystemDirector> m_director; // 0x20
};

// FUNCTION: KNIGHTRIDER 0x00513b60
void CVehicleParticleSystemAdapter::Unk0x00513b60(CDaviGameObject* p_object)
{
    m_system->m_shown->Unk0x004e74f0(reinterpret_cast<CDaviObjectWithRefProp*>(p_object));
    CVehicle* vehicle = dynamic_cast<CVehicle*>(p_object);
    m_director = new CVehicleParticleSystemDirector(reinterpret_cast<CDaviObjectWithRefProp*>(vehicle), this);
    if (m_system) {
        m_system->Holder()->Unk0x004e75b0(reinterpret_cast<CUnkHeldRef*>(m_director.Get()));
    }
}

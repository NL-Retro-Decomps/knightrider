// What the adapter of a particle system does with the object it makes. CVehicleParticleSystemAdapter,
// CDaviObjectRefProp, CDaviGameState, CDaviRC and CDaviRCPtr and the class of the object are the game's names (from
// its RTTI); the other names are ours.

#define DAVI_RC_CALLS_RELEASE

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// The node of the scene. LIKELY its method at 0xa0 takes a child out and gives it back.
class CDaviGameState {
public:
    virtual ~CDaviGameState();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58();
    virtual void Unk0x5c();
    virtual void Unk0x60();
    virtual void Unk0x64();
    virtual void Unk0x68();
    virtual void Unk0x6c();
    virtual void Unk0x70();
    virtual void Unk0x74();
    virtual void Unk0x78();
    virtual void Unk0x7c();
    virtual void Unk0x80();
    virtual void Unk0x84();
    virtual void Unk0x88();
    virtual void Unk0x8c();
    virtual void Unk0x90();
    virtual void Unk0x94();
    virtual void Unk0x98();
    virtual void Unk0x9c();
    virtual CDaviRCPtr<CDaviGameState> Unk0xa0(CDaviGameState* p_child);

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0x18 - 0x08];
    CDaviGameState* m_parent; // 0x18
    char m_unk0x1c[0xe4 - 0x1c];
    CDaviGameState** m_children; // 0xe4
    int m_unk0xe8;
    unsigned int m_childCount; // 0xec
};

// The linker kept one copy of equal copy constructors, the one of game_state_tree.cpp: it is declared here.
template <>
CDaviRCPtr<CDaviGameState>::CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

// A weak pointer, as menu_window_focus.cpp has it: only its end is used here.
class CDaviGameObject;

template <class T>
class CDaviObjectPtr {
public:
    ~CDaviObjectPtr();

    CDaviRCPtr<CDaviGameState> m_ref; // 0x00
};

class CDaviObjectWithRefProp;

class CDaviObjectRefProp : public CDaviRC {
public:
    CDaviObjectWithRefProp* m_object; // 0x08
};

// The same function ends both kinds of pointer.
template <>
inline CDaviRCPtr<CDaviObjectRefProp>::~CDaviRCPtr()
{
    reinterpret_cast<CDaviObjectPtr<CDaviGameObject>*>(this)->~CDaviObjectPtr<CDaviGameObject>();
}

class CDaviObjectWithRefProp {
public:
    virtual ~CDaviObjectWithRefProp();
    CDaviRCPtr<CDaviObjectRefProp> Unk0x004da710(); // object_ref_prop.cpp
};

class CFixedProperty : public CDaviRC {
public:
    CDaviObjectWithRefProp* m_object; // 0x08
};

// Its end is in ini_file_system.cpp.
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    CDaviRCPtr(CFixedProperty* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    // The linker kept one copy of equal copy constructors, so this is the one of game_state_tree.cpp.
    CDaviRCPtr(const CDaviRCPtr<CDaviObjectRefProp>& p_other)
    {
        reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(this)->CDaviRCPtr<CDaviGameState>::CDaviRCPtr(reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_other));
    }
    ~CDaviRCPtr();

    void operator=(CFixedProperty* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_object;
    }

    void operator=(const CDaviRCPtr<CFixedProperty>& p_other)
    {
        if (p_other.m_object) {
            p_other.m_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_other.m_object;
    }

    CFixedProperty* operator->() const { return m_object; }
    CFixedProperty* Get() const { return m_object; }

private:
    CFixedProperty* m_object; // 0x00
};

int Unk0x0050a850(const DaviString& p_name); // effect_names.cpp

class CDaviGameObject : public CDaviObjectWithRefProp {};
class CParticleSystem : public CDaviGameObject {
public:
    virtual void Unk0x00();
};

class CUnkStateMaker {
public:
    void* Unk0x004bded0(
        CDaviRCPtr<CDaviGameState> p_state, int p_first, int p_second, int p_third); // state_maker_forward.cpp
};

class CUnk0x004b5270 {
public:
    void* Unk0x004b5270(const DaviString& p_name); // name_lookups.cpp
};

class CUnkLevelObjects {
public:
    void Unk0x004b5560(void* p_object); // effect_and_wheel_makers.cpp
};

// The pointers and the object under the names that other files have them.
class CUnkMarked;

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_value); // leaf_methods_assignments.cpp
};

class CUnkMinePart {
public:
    void Unk0x004e7340(bool p_on); // mine_states.cpp
};

class CUnkSwitched {
public:
    void Unk0x004e74a0(bool p_on); // leaf_methods_three.cpp
};

class CUnkHeldRef;

class CUnkHolder0x004e75b0 {
public:
    void Unk0x004e75b0(CUnkHeldRef* p_value); // ref_setters.cpp
};

class CUnkPropertyA {
public:
    void Unk0x004bf8f0(bool p_set, unsigned char p_bit); // lazy_properties.cpp
};

class CVehicleParticleSystemAdapter {
public:
    void Unk0x00513920(CDaviRCPtr<CDaviGameState> p_state, int p_first, CUnkLevelObjects* p_level, int p_third);

    char m_unk0x00[0x08];
    DaviString m_effect; // 0x08
    int m_unk0x0c;       // 0x0c
    int m_state;         // 0x10
    char m_unk0x14[0x1c - 0x14];
    CDaviRCPtr<CFixedProperty> m_system; // 0x1c
    CUnkHeldRef* m_unk0x20;              // 0x20
};

// GLOBAL: KNIGHTRIDER 0x00634918
// ??_R0?AVCParticleSystem@@@8

// Makes the particle system of the level and takes the node and its children out of the scene.
// FUNCTION: KNIGHTRIDER 0x00513920
void CVehicleParticleSystemAdapter::Unk0x00513920(
    CDaviRCPtr<CDaviGameState> p_state, int p_first, CUnkLevelObjects* p_level, int p_third)
{
    CUnkStateMaker* type = static_cast<CUnkStateMaker*>(
        reinterpret_cast<CUnk0x004b5270*>(p_level)->Unk0x004b5270("ParticleSystem"));
    CParticleSystem* system = dynamic_cast<CParticleSystem*>(static_cast<CDaviGameObject*>(
        type->Unk0x004bded0(p_state, p_first, reinterpret_cast<int>(p_level), p_third)));
    CDaviRCPtr<CFixedProperty>& kept = m_system;
    if (!system) {
        reinterpret_cast<CUnk0x004c5b50*>(&kept)->Unk0x004c5b50(reinterpret_cast<CUnkMarked*>(system));
    }
    else {
        CDaviRCPtr<CFixedProperty> prop(system->Unk0x004da710());
        reinterpret_cast<CUnk0x004c5b50*>(&kept)->Unk0x004c5b50(reinterpret_cast<CUnkMarked*>(prop.Get()));
    }
    reinterpret_cast<CUnkMinePart*>(kept->m_object)->Unk0x004e7340(false);
    reinterpret_cast<CUnkSwitched*>(kept->m_object)->Unk0x004e74a0(true);
    reinterpret_cast<CUnkHolder0x004e75b0*>(kept->m_object)->Unk0x004e75b0(m_unk0x20);
    m_state = Unk0x0050a850(m_effect);
    p_level->Unk0x004b5560(!kept.Get() ? 0 : kept->m_object);
    reinterpret_cast<CUnkPropertyA*>(p_state.Get())->Unk0x004bf8f0(true, 0);
    for (unsigned int i = 0; i < p_state->m_childCount; i++) {
        CDaviRCPtr<CDaviGameState> child(p_state->m_children[i]);
        if (child.Get()) {
            p_state->Unk0xa0(child.Get());
        }
    }
    p_state->m_parent->Unk0xa0(p_state.Get());
}

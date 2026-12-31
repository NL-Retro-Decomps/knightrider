// What the adapter of a siren does with the object it makes. CVehicleSireneAdapter, CDaviObjectRefProp,
// CDaviGameState, CDaviRC and CDaviRCPtr are the game's names (from its RTTI); the other names are ours.

#define DAVI_RC_CALLS_RELEASE

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CDaviGameState {
public:
    virtual ~CDaviGameState();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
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

class CDaviGameObject : public CDaviObjectWithRefProp {};
class CGOSirene : public CDaviGameObject {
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

class CVehicleSireneAdapter {
public:
    void Unk0x00514bc0(CDaviRCPtr<CDaviGameState> p_state, int p_first, CUnkLevelObjects* p_level, int p_third);

    char m_unk0x00[0x10];
    int m_state; // 0x10
    char m_unk0x14[0x1c - 0x14];
    CDaviRCPtr<CFixedProperty> m_sirene; // 0x1c
};

// GLOBAL: KNIGHTRIDER 0x00641650
// ??_R0?AVCGOSirene@@@8

// Makes the siren of the level and keeps a pointer to it.
// FUNCTION: KNIGHTRIDER 0x00514bc0
void CVehicleSireneAdapter::Unk0x00514bc0(
    CDaviRCPtr<CDaviGameState> p_state, int p_first, CUnkLevelObjects* p_level, int p_third)
{
    CUnkStateMaker* type = static_cast<CUnkStateMaker*>(
        reinterpret_cast<CUnk0x004b5270*>(p_level)->Unk0x004b5270("Sirene"));
    CGOSirene* sirene = dynamic_cast<CGOSirene*>(static_cast<CDaviGameObject*>(
        type->Unk0x004bded0(p_state, p_first, reinterpret_cast<int>(p_level), p_third)));
    if (!sirene) {
        m_sirene = 0;
    }
    else {
        CDaviRCPtr<CFixedProperty> prop(
            reinterpret_cast<CFixedProperty*>(sirene->Unk0x004da710().Get()));
        m_sirene = prop.Get();
    }
    p_level->Unk0x004b5560(!m_sirene.Get() ? 0 : m_sirene->m_object);
    m_state = 14;
}

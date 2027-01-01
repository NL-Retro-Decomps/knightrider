// What the adapter of a corona does with the object it makes. CVehicleCoronaAdapter,
// CDaviGameObjectCoronaType, CDaviObjectRefProp, CDaviGameState, CDaviRC and CDaviRCPtr are the game's names (from
// its RTTI); the other names are ours.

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

int Unk0x0050a850(const DaviString& p_name); // effect_names.cpp

class CDaviGameObjectCoronaType {
public:
    void* Unk0x004b8ac0(CDaviRCPtr<CDaviGameState> p_passed, int p_first, int p_second, int p_third,
                        bool p_fourth); // corona_making.cpp
};

class CUnk0x004b5270 {
public:
    void* Unk0x004b5270(const DaviString& p_name); // name_lookups.cpp
};

class CUnkLevelObjects {
public:
    void Unk0x004b5560(void* p_object); // effect_and_wheel_makers.cpp
};

// The same pointer under the names of leaf_methods_assignments.cpp, which has its assignment.
class CUnkMarked;

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_value);
};

class CVehicleCoronaAdapter {
public:
    void Unk0x0050c290(CDaviRCPtr<CDaviGameState> p_state, int p_first, CUnkLevelObjects* p_level, int p_third);

    char m_unk0x00[0x08];
    DaviString m_effect; // 0x08
    int m_unk0x0c;       // 0x0c
    int m_state;         // 0x10
    char m_unk0x14[0x1c - 0x14];
    CDaviRCPtr<CFixedProperty> m_corona; // 0x1c
};

// Makes the corona of the level and keeps a pointer to it.
// FUNCTION: KNIGHTRIDER 0x0050c290
void CVehicleCoronaAdapter::Unk0x0050c290(
    CDaviRCPtr<CDaviGameState> p_state, int p_first, CUnkLevelObjects* p_level, int p_third)
{
    CDaviGameObjectCoronaType* type = static_cast<CDaviGameObjectCoronaType*>(
        reinterpret_cast<CUnk0x004b5270*>(p_level)->Unk0x004b5270("Corona"));
    CDaviObjectWithRefProp* corona = static_cast<CDaviObjectWithRefProp*>(
        type->Unk0x004b8ac0(p_state, p_first, reinterpret_cast<int>(p_level), p_third, true));
    CDaviRCPtr<CFixedProperty>& kept = m_corona;
    if (!corona) {
        kept = 0;
    }
    else {
        CDaviRCPtr<CFixedProperty> prop(reinterpret_cast<CFixedProperty*>(corona->Unk0x004da710().Get()));
        reinterpret_cast<CUnk0x004c5b50*>(&kept)->Unk0x004c5b50(reinterpret_cast<CUnkMarked*>(prop.Get()));
    }
    p_level->Unk0x004b5560(!kept.Get() ? 0 : kept->m_object);
    m_state = Unk0x0050a850(m_effect);
}

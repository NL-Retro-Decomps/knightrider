// Pointing a vehicle and its listeners at a game object. CDaviRC, CDaviRCPtr, CDaviObjectPtr, CDaviGameObject,
// CVehicleBase, CFixedProperty, CDaviObjectWithRefProp and CDaviObjectRefProp are the game's names, the others are ours.

// Only declared, so that the release of a counted object stays a call.
class CDaviRC {
public:
    virtual ~CDaviRC();
    void AddRef() { m_refs++; }
    void Release(); // ini_file_system.cpp

    int m_refs; // 0x04
};

#include "davi_rc_ptr.h"

class CDaviObjectRefProp : public CDaviRC {
public:
    void* m_object; // 0x08
};

class CFixedProperty : public CDaviRC {};

// The linker kept one copy of equal destructors, the one of ini_file_system.cpp: it is declared here.
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    CDaviRCPtr(const CDaviRCPtr<CFixedProperty>& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CDaviRCPtr();

    CFixedProperty* m_object; // 0x00
};

class CDaviObjectWithRefProp {
public:
    CDaviRCPtr<CDaviObjectRefProp> Unk0x004da710(); // object_ref_prop.cpp
};

class CDaviGameObject;
class CVehicleBase : public CDaviObjectWithRefProp {};

template <class T>
class CDaviObjectPtr {
public:
    ~CDaviObjectPtr(); // menu_window_focus.cpp

    CDaviRCPtr<CFixedProperty> m_prop; // 0x00
};

// What the reference is taken as here: its destructor is the one of a pointer to an object.
typedef CDaviObjectPtr<CDaviGameObject> (CDaviObjectWithRefProp::*CUnkGetRef)();

class CUnkListenerList {
public:
    void Unk0x00514a90(int p_unk); // leaf_methods_three.cpp

    void** m_items; // 0x00
    int m_count;    // 0x04
};

class CUnkTargetedPart {
public:
    void Unk0x004bab70(CVehicleBase* p_target); // part_targets.cpp
};

struct CUnkTargetPtr {
    void Set(CFixedProperty* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_object;
    }

    CFixedProperty* m_object; // 0x00
};

class CUnk0x004ffc80 {
public:
    void Unk0x004ffc80(CVehicleBase* p_target);

    char m_unk0x00[0x178];
    CUnkListenerList m_listeners; // 0x178
    char m_unk0x180[0x1ac - 0x180];
    CUnkTargetedPart** m_parts; // 0x1ac
    int m_partCount;            // 0x1b0
    char m_unk0x1b4[0x268 - 0x1b4];
    CUnkTargetPtr m_target; // 0x268
};

// FUNCTION: KNIGHTRIDER 0x004ffc80
void CUnk0x004ffc80::Unk0x004ffc80(CVehicleBase* p_target)
{
    if (!p_target) {
        m_target.Set(0);
    }
    else {
        CDaviRCPtr<CFixedProperty> target(
            (p_target->*reinterpret_cast<CUnkGetRef>(&CDaviObjectWithRefProp::Unk0x004da710))().m_prop);
        m_target.Set(target.m_object);
    }
    m_listeners.Unk0x00514a90(reinterpret_cast<int>(p_target));
    for (int i = 0; i < m_partCount; i++) {
        m_parts[i]->Unk0x004bab70(p_target);
    }
}

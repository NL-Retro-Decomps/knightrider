// Constructors with the same shape as ones matched elsewhere. CGOSafepointTrigger, CEffectAnimatedCorona and
// CDaviStringPool are the game's names (from their RTTI); parameter types and members are ours.

#include <string.h>

#include "davi_rc_ptr.h"
#include "davi_rc.h"
#include "davi_sorted_array.h"
#include "davi_string.h"

class CDGOTriggerVehicleType;
class CGOSafepointTriggerType;
class CEffectAnimatedCoronaType;

// Matched in object_constructors.cpp.
class CDGOTriggerVehicle {
public:
    CDGOTriggerVehicle(void* p_unk, CDGOTriggerVehicleType* p_type);
    virtual ~CDGOTriggerVehicle();

    char m_unk0x04[4];
    bool m_unk0x08;
    char m_unk0x09[0xdf];
};

class CUnkCorona {
public:
    virtual void Delete(int p_flags);

    CDaviRC* m_proxy; // 0x04
};

class CUnkCoronaProxy : public CDaviRC {
public:
    CUnkCorona* m_object; // 0x08
};

// A pointer to an object that empties when the object goes, as in menu_label_events.cpp.
template <class T>
class CDaviObjectPtr {
public:
    CDaviObjectPtr() {}
    ~CDaviObjectPtr()
    {
        if (m_proxy.Get() && m_proxy->m_object) {
            T* object = m_proxy->m_object;
            if (object->m_proxy && object->m_proxy->Refs() - 1 == 1) {
                object->Delete(1);
            }
        }
    }

    CDaviRCPtr<CUnkCoronaProxy> m_proxy; // 0x00
};

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc4];
};

class CEffect : public CDaviGameObject {
public:
    CEffect(void* p_unk, void* p_type);

    DaviString m_unk0xc8;
    int m_unk0xcc;
    CDaviRCPtr<CDaviRC> m_unk0xd0;
};

// VTABLE: KNIGHTRIDER 0x0060f310
class CGOSafepointTrigger : public CDGOTriggerVehicle {
public:
    CGOSafepointTrigger(void* p_unk, CGOSafepointTriggerType* p_type);
};

// VTABLE: KNIGHTRIDER 0x0061412c
class CEffectAnimatedCorona : public CEffect {
public:
    CEffectAnimatedCorona(void* p_unk, CEffectAnimatedCoronaType* p_type);

    CDaviRCPtr<CDaviRC> m_unk0xd4;
    CDaviObjectPtr<CUnkCorona> m_unk0xd8;
};

// SYNTHETIC: KNIGHTRIDER 0x004ead50
// CEffectAnimatedCorona::`scalar deleting destructor'

struct CUnkPooledString;

int CompareUnk0x004e10f0(DaviString p_item, const DaviString& p_name);

// VTABLE: KNIGHTRIDER 0x00613c04
class CDaviStringPool : public CDaviRC {
public:
    CDaviStringPool();

    DaviSortedArray<DaviString, DaviString> m_strings; // 0x08
};

// SYNTHETIC: KNIGHTRIDER 0x004e1180
// CDaviStringPool::`scalar deleting destructor'

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004e10f0
int CompareUnk0x004e10f0(DaviString p_item, const DaviString& p_name)
{
    return strcmp(p_item.Text(), p_name.Text());
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x00426660
CGOSafepointTrigger::CGOSafepointTrigger(void* p_unk, CGOSafepointTriggerType* p_type)
    : CDGOTriggerVehicle(p_unk, reinterpret_cast<CDGOTriggerVehicleType*>(p_type))
{
    m_unk0x08 = false;
}

// FUNCTION: KNIGHTRIDER 0x004ead20
CEffectAnimatedCorona::CEffectAnimatedCorona(void* p_unk, CEffectAnimatedCoronaType* p_type)
    : CEffect(p_unk, p_type)
{
}

// FUNCTION: KNIGHTRIDER 0x004e1150
CDaviStringPool::CDaviStringPool() : m_strings(CompareUnk0x004e10f0)
{
}

// VTABLE: KNIGHTRIDER 0x0060f118
class CGOCustomTrafficController : public CDaviGameObject {
public:
    CGOCustomTrafficController();

    char m_unk0xc8[0x18];
    CDaviObjectPtr<CUnkCorona> m_unk0xe0;
    CDaviObjectPtr<CUnkCorona> m_unk0xe4;
};

// Only here so that the compiler writes the table and the deleting destructor.
CGOCustomTrafficController::CGOCustomTrafficController()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00422d70
// CGOCustomTrafficController::`scalar deleting destructor'

template class DaviSortedArray<DaviString, DaviString>;

// TEMPLATE: KNIGHTRIDER 0x004e12a0
// DaviSortedArray<DaviString,DaviString>::Search

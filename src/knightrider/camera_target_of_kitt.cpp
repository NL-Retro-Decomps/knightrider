// The car that the cameras follow, looked up once and held. The class names of the vehicles and drivers and
// of CFixedProperty are the game's (from its RTTI); members and the other classes are ours.

// Only what is called here (ini_file_system.cpp): the original calls both.
class CDaviRC {
public:
    virtual ~CDaviRC();
    void AddRef() { m_refs++; }
    void Release();
    void DeleteThis();

    int m_refs; // 0x04
};

#include "davi_rc_ptr.h"

struct CameraTargetState;
class CDaviObjectRefProp;

class CUnkHeldCar {
public:
    virtual void Delete(int p_flags);
};

class CLeaf0x00401c60 {
public:
    int Unk0x00401c60(); // leaf_getters_100d.cpp
};

// The reference to the car, whose pointer the original destroys with the copy kept for CFixedProperty.
class CFixedProperty : public CDaviRC {
public:
    CUnkHeldCar* m_object; // 0x08
};

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    CDaviRCPtr() : m_object(0) {}
    CDaviRCPtr(const CDaviRCPtr<CFixedProperty>& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CDaviRCPtr();
    void operator=(const CDaviRCPtr<CFixedProperty>& p_other)
    {
        CFixedProperty* object = p_other.m_object;
        if (object) {
            object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = object;
    }

    CFixedProperty* m_object; // 0x00
};

class CDaviObjectWithRefProp {
public:
    CDaviRCPtr<CDaviObjectRefProp> Unk0x004da710(); // object_ref_prop.cpp
};

struct CUnkCarPtr {
    __forceinline ~CUnkCarPtr()
    {
        if (m_ref.m_object && m_ref.m_object->m_object) {
            CUnkHeldCar* object = m_ref.m_object->m_object;
            if (reinterpret_cast<CLeaf0x00401c60*>(object)->Unk0x00401c60() == 1) {
                object->Delete(1);
            }
        }
    }

    CDaviRCPtr<CFixedProperty> m_ref;
};

typedef CUnkCarPtr (CDaviObjectWithRefProp::*CUnkGetRef)();

class CVehicle {
public:
    virtual void V00();
};

class CKittVehicle : public CVehicle {};

struct CUnkDrivenCar {
    char m_unk0x00[0x08];
    CVehicle* m_vehicle; // 0x08
};

class CVehicleDriver {
public:
    virtual void V00();
};

class CHumanVehicleDriver : public CVehicleDriver {
public:
    char m_unk0x04[0xdc - 0x04];
    CUnkDrivenCar* m_car; // 0xdc
};

struct CUnkDriverSlot {
    char m_unk0x00[0x08];
    CVehicleDriver* m_driver; // 0x08
};

// The pointer to a driver, through what stands for it.
struct CUnkDriverRef {
    CVehicleDriver* Object() const { return m_slot->m_driver; }
    CVehicleDriver* Get() const { return !m_slot ? 0 : Object(); }

    CUnkDriverSlot* m_slot; // 0x00
};

struct CUnkDriverList {
    const CUnkDriverRef& First() const { return m_first[0]; }

    char m_unk0x00[0x8c];
    CUnkDriverRef* m_first; // 0x8c
};

struct CUnkCameraContext {
    char m_unk0x00[0x0c];
    CUnkDriverList* m_drivers; // 0x0c
};

class CDaviCameraPropertyStatic {
public:
    CameraTargetState* Unk0x004076e0(void* p_unk);

    char m_unk0x00[0x0c];
    CDaviRCPtr<CFixedProperty> m_car; // 0x0c
};

class CUnkCarCamera {
public:
    CameraTargetState* Unk0x00406cb0(void* p_context);

    char m_unk0x00[0x10];
    CDaviRCPtr<CFixedProperty> m_car; // 0x10
};

// FUNCTION: KNIGHTRIDER 0x004076e0
CameraTargetState* CDaviCameraPropertyStatic::Unk0x004076e0(void* p_context)
    {
    if (!m_car.m_object || !m_car.m_object->m_object) {
        CHumanVehicleDriver* driver
            = dynamic_cast<CHumanVehicleDriver*>(static_cast<CUnkCameraContext*>(p_context)->m_drivers->First().Get());
        CKittVehicle* kitt = dynamic_cast<CKittVehicle*>(driver->m_car->m_vehicle);
        if (!kitt) {
            CFixedProperty* car = m_car.m_object;
            if (car) {
                if (--car->m_refs == 0) {
                    car->DeleteThis();
                }
            }
            m_car.m_object = 0;
        }
        else {
            CDaviRCPtr<CFixedProperty> found((reinterpret_cast<CDaviObjectWithRefProp*>(kitt)
                                                  ->*reinterpret_cast<CUnkGetRef>(&CDaviObjectWithRefProp::Unk0x004da710))()
                                                 .m_ref);
            m_car = found;
        }
    }
    if (!m_car.m_object) {
        return 0;
    }
    return reinterpret_cast<CameraTargetState*>(m_car.m_object->m_object);
}

// FUNCTION: KNIGHTRIDER 0x00406cb0
CameraTargetState* CUnkCarCamera::Unk0x00406cb0(void* p_context)
    {
    if (!m_car.m_object || !m_car.m_object->m_object) {
        CHumanVehicleDriver* driver
            = dynamic_cast<CHumanVehicleDriver*>(static_cast<CUnkCameraContext*>(p_context)->m_drivers->First().Get());
        CKittVehicle* kitt = dynamic_cast<CKittVehicle*>(driver->m_car->m_vehicle);
        if (!kitt) {
            CFixedProperty* car = m_car.m_object;
            if (car) {
                if (--car->m_refs == 0) {
                    car->DeleteThis();
                }
            }
            m_car.m_object = 0;
        }
        else {
            CDaviRCPtr<CFixedProperty> found((reinterpret_cast<CDaviObjectWithRefProp*>(kitt)
                                                  ->*reinterpret_cast<CUnkGetRef>(&CDaviObjectWithRefProp::Unk0x004da710))()
                                                 .m_ref);
            m_car = found;
        }
    }
    if (!m_car.m_object) {
        return 0;
    }
    return reinterpret_cast<CameraTargetState*>(m_car.m_object->m_object);
}

class CDaviGameState;

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(class CUnkMarked* p_value); // leaf_methods_assignments.cpp: holds it
};

// A reference that keeps a thing for as long as it lives.
struct CUnkKeptRef {
    CUnkKeptRef(const CDaviRCPtr<CFixedProperty>& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkKeptRef()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CFixedProperty* m_object; // 0x00
};

typedef CUnkCarPtr (CDaviObjectWithRefProp::*CUnkGetCarPtr)();

// The game object that shows what another object refers to.
class CUnkShownObject {
public:
    void Unk0x004b7c90(bool p_attached);                   // leaf_methods_three.cpp
    void Unk0x004b7820(CDaviGameState* p_node, int p_unk); // object_node_setting.cpp
    void Unk0x004e74f0(CDaviObjectWithRefProp* p_source);

    char m_unk0x00[0x94];
    bool m_loaded;          // 0x94
    CDaviGameState* m_node; // 0x98
    char m_unk0x9c[0x2a4 - 0x9c];
    CFixedProperty* m_held; // 0x2a4
};

// Takes the thing another object refers to, or lets go of it, and shows the result.
// FUNCTION: KNIGHTRIDER 0x004e74f0
void CUnkShownObject::Unk0x004e74f0(CDaviObjectWithRefProp* p_source)
{
    CFixedProperty*& held = m_held;
    if (!p_source) {
        if (held) {
            held->Release();
        }
        held = 0;
    }
    else {
        CUnkKeptRef found(
            (p_source->*reinterpret_cast<CUnkGetCarPtr>(&CDaviObjectWithRefProp::Unk0x004da710))().m_ref);
        reinterpret_cast<CUnk0x004c5b50*>(&held)->Unk0x004c5b50(reinterpret_cast<CUnkMarked*>(found.m_object));
    }
    Unk0x004b7c90(false);
    Unk0x004b7820(m_loaded ? m_node : 0, 0);
}

class CDaviGameObject;

// The reference as another file of the game takes it: here its end is a call.
template <class T>
class CDaviObjectPtr {
public:
    ~CDaviObjectPtr();

    CDaviRCPtr<CFixedProperty> m_ref; // 0x00
};

typedef CDaviObjectPtr<CDaviGameObject> (CDaviObjectWithRefProp::*CUnkGetObjectPtr)();

struct CUnkPlace;

class CUnkPlaces {
public:
    CUnkPlace* Unk0x004b1690(const float* p_point, int p_kind) const; // leaf_methods_twelve.cpp

    char m_unk0x00[8];
    CUnkPlace** m_items; // 0x08
};

struct CUnkTrafficDriver {
    char m_unk0x00[0xdc];
    CUnkDrivenCar* m_car; // 0xdc
};

struct CUnkTrafficSlot {
    char m_unk0x00[0x08];
    CUnkTrafficDriver* m_driver; // 0x08
};

struct CUnkTrafficLevel {
    char m_unk0x00[0x58];
    CUnkPlaces* m_places; // 0x58
    char m_unk0x5c[0x8c - 0x5c];
    CUnkTrafficSlot** m_first; // 0x8c
};

struct CUnkTrafficContext {
    char m_unk0x00[0x0c];
    CUnkTrafficLevel* m_level; // 0x0c
};

class CGOCustomTrafficController {
public:
    void Unk0x00422e80(CUnkTrafficContext* p_context);

    char m_unk0x00[0xcc];
    float m_point[3]; // 0xcc
    char m_unk0xd8[0xe0 - 0xd8];
    CDaviRCPtr<CFixedProperty> m_car; // 0xe0
    int m_unk0xe4;
    int m_index;        // 0xe8
    CUnkPlace* m_place; // 0xec
    int m_kind;         // 0xf0
};

// Takes the car of the first driver, and the place on the road where the traffic starts.
// FUNCTION: KNIGHTRIDER 0x00422e80
void CGOCustomTrafficController::Unk0x00422e80(CUnkTrafficContext* p_context)
{
    CUnkTrafficLevel* level = p_context->m_level;
    CDaviObjectWithRefProp* car =
        reinterpret_cast<CDaviObjectWithRefProp*>((*level->m_first)->m_driver->m_car->m_vehicle);
    if (!car) {
        if (m_car.m_object) {
            m_car.m_object->Release();
        }
        m_car.m_object = 0;
    }
    else {
        CDaviRCPtr<CFixedProperty> found(
            (car->*reinterpret_cast<CUnkGetObjectPtr>(&CDaviObjectWithRefProp::Unk0x004da710))().m_ref);
        m_car = found;
    }
    CUnkPlace* place;
    if (m_index < 0) {
        int kind = m_kind;
        CUnkPlaces* places = level->m_places;
        place = places->Unk0x004b1690(m_point, kind);
    }
    else {
        CUnkPlaces* places = level->m_places;
        place = places->m_items[m_index];
    }
    m_place = place;
}

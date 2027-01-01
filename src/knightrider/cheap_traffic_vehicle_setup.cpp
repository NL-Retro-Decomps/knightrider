// A cheap traffic vehicle is set up from its description. CAICheapTrafficVehicle, CAICheapTrafficVehicleArgs and
// CAICheapTrafficVehicleUpdateState are the game's names (from its RTTI); the other names are ours.

// CDaviRC, with its DeleteThis only declared: the original calls it in one place here.
class CDaviRC {
public:
    CDaviRC();
    virtual ~CDaviRC();

    void DeleteThis();
    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            Destroy();
        }
    }
    void Destroy()
    {
        m_refs = -1;
        delete this;
    }
    void Drop()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }

    int m_refs; // 0x04
};

#include "cheap_traffic_vehicle.h"

struct CUnkMatrix33 {
    float m_values[9];
};

// A counted object that is deleted without the count being marked.
class CUnkShared {
public:
    virtual ~CUnkShared();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CDaviIniFile;

// What a vehicle is made from; the generator fills it in cheap_traffic_description.cpp.
struct CUnkTrafficDescription {
    DaviString m_name;              // 0x00
    DaviString m_model;             // 0x04
    CDaviRCPtr<CUnkShared> m_scene; // 0x08
    CUnkTriple3 m_place;            // 0x0c
    CUnkMatrix33 m_rotation;        // 0x18
    int m_level;                    // 0x3c: how much of the vehicle is drawn (0x0051fb80)
    CDaviRCPtr<CDaviRC> m_unk0x40;
    CDaviIniFile* m_graphics;       // 0x44: filled in by 0x0051fb80
};

// A counted pointer that lets go of its old object with a call.
class CUnkHeldPtr {
public:
    ~CUnkHeldPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    void operator=(const CDaviRCPtr<CDaviRC>& p_other)
    {
        if (p_other.Get()) {
            p_other->AddRef();
        }
        if (m_object) {
            m_object->Drop();
        }
        m_object = p_other.Get();
    }

    CDaviRC* m_object; // 0x00
};

class CUnkVehicleArgs {
public:
    CUnkVehicleArgs(); // leaf_constructors.cpp
    virtual void Unk0x00();

    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
    CUnkHeldPtr m_unk0x10;
    CDaviIniFile* m_graphics; // 0x14
    int m_unk0x18;
    CDaviRCPtr<CUnkShared> m_scene; // 0x1c
    CUnkMatrix33 m_rotation;        // 0x20
    CUnkTriple3 m_place;            // 0x44
    DaviString m_name;              // 0x50
    bool m_unk0x54;
    bool m_unk0x55;
    bool m_unk0x56;
    bool m_unk0x57;
    bool m_unk0x58;
};

class CAICheapTrafficVehicleArgs : public CUnkVehicleArgs {
public:
    CAICheapTrafficVehicleArgs(); // leaf_constructors.cpp

    int m_unk0x5c;
};

class CDaviGameState;
class CDaviGameObjectGraphicalVehicle;

class CUnkLevelObjects {
public:
    void Unk0x004b5560(void* p_object); // level_object_adding.cpp
};

class CUnkVehicleSet {
public:
    char m_unk0x00[0x0c];
    CUnkLevelObjects* m_objects; // 0x0c
};

CDaviGameObjectGraphicalVehicle* Unk0x005039c0(int p_first, CUnkVehicleSet* p_set); // script_and_trigger_casts.cpp

class CUnkCallee0x004ffad0 {
public:
    void Unk0x004ffad0(int p_index); // tree_and_type_steps.cpp
};

class CUnkTrafficShape : public CUnkCallee0x004ffad0 {
public:
    char m_unk0x00[0x174];
    CDaviGameState* m_node; // 0x174
};

class CDaviGameObjectSPOSimWait {
public:
    void Unk0x004b7820(CDaviGameState* p_node, int p_unk); // effect_factory_methods.cpp
};

class CDaviGameObject {
public:
    void Unk0x004b9740(void* p_unk, bool p_value); // trigger_factory_methods.cpp
};

class CAICheapTrafficVehicleUpdateState : public CDaviRC {
public:
    CAICheapTrafficVehicleUpdateState(CAICheapTrafficVehicle* p_vehicle, CUnkVehicleSet* p_set);

    char m_unk0x08[0x4c - 0x08];
};

// The virtual function of the vehicle that is called here, by its place in the table.
class CUnkShapeTaker {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void SetShape(CDaviGameObjectGraphicalVehicle* p_shape, CUnkVehicleSet* p_set); // vtable+0x40
};

// FUNCTION: KNIGHTRIDER 0x00520910
void CAICheapTrafficVehicle::Unk0x00520910(const CUnkTrafficDescription* p_description, CUnkVehicleSet* p_set)
{
    CAICheapTrafficVehicleArgs args;
    args.m_unk0x08 = 1;
    args.m_unk0x0c = 0;
    args.m_name = p_description->m_name;
    args.m_place = p_description->m_place;
    args.m_rotation = p_description->m_rotation;
    args.m_graphics = p_description->m_graphics;
    args.m_scene = p_description->m_scene;
    args.m_unk0x10 = p_description->m_unk0x40;
    args.m_unk0x04 = 4;
    args.m_unk0x58 = true;
    args.m_unk0x18 = 2;
    args.m_unk0x54 = true;
    args.m_unk0x56 = false;
    m_name = p_description->m_name;
    reinterpret_cast<CUnkShapeTaker*>(this)->SetShape(Unk0x005039c0(reinterpret_cast<int>(&args), p_set), p_set);
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(this)->Unk0x004b7820(m_shape->m_node, 1);
    reinterpret_cast<CDaviGameObject*>(this)->Unk0x004b9740(m_node, true);
    p_set->m_objects->Unk0x004b5560(m_shape);
    m_state = new CAICheapTrafficVehicleUpdateState(this, p_set);
    if (args.m_unk0x5c >= 0) {
        m_shape->Unk0x004ffad0(args.m_unk0x5c);
    }
}

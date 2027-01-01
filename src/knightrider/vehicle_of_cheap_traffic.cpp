// The constructor of a cheap traffic vehicle. CAICheapTrafficVehicle, CVehicleBase, CCheapPhysicalVehicle and
// CDaviObjectWithRefProp are the game's names (from its RTTI); the other names are ours.

#include "davi_rc.h"
#include "cheap_traffic_vehicle.h"

extern CUnkTriple3 g_unk0x0065ce60; // small_vectors.cpp

// What the pointers to a game object count.
class CUnkLinked : public CDaviRC {
};

class CDaviObjectWithRefProp {
public:
    void Unk0x004da6b0(); // ref_prop_on_demand.cpp

    CUnkLinked* Proxy()
    {
        Unk0x004da6b0();
        return m_proxy;
    }

    int m_unk0x00;
    CUnkLinked* m_proxy; // 0x04
};

struct CUnkLinkHandle {
    CUnkLinkHandle(CDaviObjectWithRefProp* p_object) : m_object(!p_object ? 0 : p_object->Proxy())
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkLinkHandle();

    CUnkLinked* m_object; // 0x00
};

class CAppGameObjectDedicated {
public:
    void Unk0x004b7b40(bool p_value); // small_defaults.cpp
};

// FUNCTION: KNIGHTRIDER 0x005201a0
CAICheapTrafficVehicle::CAICheapTrafficVehicle(void* p_unk, CAICheapTrafficVehicleType* p_type)
    : CVehicleBase(p_unk, p_type), m_unk0x270(1), m_unk0x274(0), m_unk0x278(g_unk0x0065ce60), m_unk0x284(-1.0f),
      m_unk0x2a0(false), m_unk0x2b4(false), m_unk0x2b8(0),
      m_unk0x2bc(0), m_unk0x2d0(0), m_unk0x2d4(0.5f), m_unk0x2d8(1.0f), m_unk0x2dc(false), m_unk0x2de(true),
      m_horns(2), m_unk0x2e8(0)
{
    m_physics = new CCheapPhysicalVehicle;
    reinterpret_cast<CUnkVehicleLink*>(&m_next)->Unk0x005167b0(reinterpret_cast<CDaviObjectWithRefProp*>(this));
    m_unk0x2c4 = 0;
    m_unk0x2c8 = 0;
    m_unk0x2b0 = 0;
    m_lane = 0;
    m_unk0x2ac = 0;
    reinterpret_cast<CAppGameObjectDedicated*>(this)->Unk0x004b7b40(false);
}

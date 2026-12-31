// What makes a cheap traffic vehicle. CAICheapTrafficVehicle, CAICheapTrafficVehicleType and CDaviGameState are the
// game's names (from its RTTI); the other names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "ini_file.h"

DaviString Unk0x0048dda0(void* p_node); // small_forwards.cpp: the name of the node

class CDaviGameState;

class CUnkSceneEntry {
public:
    virtual ~CUnkSceneEntry();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CDaviGameState {
public:
    virtual ~CDaviGameState();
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
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual CDaviRCPtr<CUnkSceneEntry> Entry(int p_index); // vtable+0xa4

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0xf0 - 0x08];
    int m_entries; // 0xf0
};

class CUnkTrafficBody {
public:
    virtual void V00();
    virtual void V01();
    virtual void Unk0x08(void* p_vehicle, int p_a, int p_b, int p_c, int p_d); // vtable+0x08
};

class CUnkTrafficCar {
public:
    void Unk0x005207e0(CDaviIniFile* p_file, int p_first, int p_second); // traffic_settings.cpp
};

class CAICheapTrafficVehicle {
public:
    char m_unk0x00[0xc4];
    CUnkTrafficBody* m_body; // 0xc4
};

class CDaviGameObjectSPOSimWait {
public:
    void Unk0x004b7820(CDaviGameState* p_node, int p_unk); // effect_factory_methods.cpp
};

class CUnk0x004bdeb0 {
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
    virtual int Unk0x30(); // vtable+0x30

    void* Unk0x004bdeb0(int p_unk); // small_methods.cpp
};

class CAICheapTrafficVehicleType : public CUnk0x004bdeb0 {
public:
    CAICheapTrafficVehicle* Unk0x005200a0(
        CDaviRCPtr<CDaviGameState> p_state, int p_a, int p_b, int p_c, int p_d, int p_e);

    int Number() const { return m_number; }

    char m_unk0x04[0x0c - 0x04];
    int m_number; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x005200a0
CAICheapTrafficVehicle* CAICheapTrafficVehicleType::Unk0x005200a0(
    CDaviRCPtr<CDaviGameState> p_state, int p_a, int p_b, int p_c, int p_d, int p_e)
{
    DaviString name = DaviString::Format("%s_%d", Unk0x0048dda0(p_state.Get()).Text(), Number());
    CAICheapTrafficVehicle* vehicle =
        static_cast<CAICheapTrafficVehicle*>(Unk0x004bdeb0(reinterpret_cast<int>(&name)));
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(vehicle)->Unk0x004b7820(p_state.Get(), 1);
    CUnkTrafficBody* body = vehicle->m_body;
    body->Unk0x08(vehicle, p_a, p_b, p_c, Unk0x30());
    reinterpret_cast<CUnkTrafficCar*>(vehicle)->Unk0x005207e0(reinterpret_cast<CDaviIniFile*>(p_a), p_d, p_e);
    int count = p_state.Get()->m_entries;
    for (int i = 0; i < count; i++) {
        p_state.Get()->Entry(i);
    }
    return vehicle;
}

// What makes a vehicle and reads its parts from the settings. CVehicleType and CDaviGameState are the game's names
// (from its RTTI); the other names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

DaviString Unk0x0048dda0(void* p_node); // small_forwards.cpp: the name of the node
void Unk0x00574250(void* p_sound, int p_first, int p_on, int p_last); // leaf_methods_three.cpp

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

class CUnkPartMaker {
public:
    void Unk0x0050f9e0(int p_first, int p_second); // leaf_methods_two.cpp
    void Unk0x0050fa90(int p_first, int p_second); // leaf_methods_two.cpp
};

class CUnk0x0050a360 {
public:
    void Unk0x0050a360(const DaviString& p_name, int p_value); // leaf_methods_requesters.cpp
};

class CDaviGameObjectSPOSimWait {
public:
    void Unk0x004b7820(CDaviGameState* p_node, int p_unk); // effect_factory_methods.cpp
};

struct CUnkTunedVehicle;
struct CUnkTunerContext;

class CUnkTuner {
public:
    void Unk0x0050f790(CUnkTunedVehicle* p_vehicle, CUnkTunerContext* p_context); // ini_file_openers.cpp
};

class CUnkExtraDataHolder {
public:
    void Unk0x004b7c90(bool p_attached); // leaf_methods_three.cpp
};

class CUnk0x0050f850 {
public:
    void Unk0x0050f850(int p_first, int p_second);
};

class CUnkMade {
public:
    void Unk0x0050fa00(int p_first, int p_second); // leaf_methods_five.cpp
};

class CUnk0x0050fa40 {
public:
    void Unk0x0050fa40(int p_first, int p_second); // leaf_methods_updates.cpp
};

class CUnkPartHolder {
public:
    void Unk0x0050fab0(int p_unused, int p_value); // leaf_methods_three.cpp
};

class CUnk0x0050af10 {
public:
    void Unk0x0050af10(int p_unk); // small_methods.cpp
};

struct CUnkVehicleSettings {
    char m_unk0x00[0x0c];
    char m_unk0x0c[0x54 - 0x0c]; // 0x0c: starts with the name
    int m_unk0x54;               // 0x54
    char m_unk0x58[0x5c - 0x58];
    int m_unk0x5c; // 0x5c
};

struct CUnkRaceContext {
    char m_unk0x00[0x08];
    int m_unk0x08; // 0x08
    int m_unk0x0c; // 0x0c
};

class CUnkVehicleBody {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void Unk0x10(void* p_vehicle, int p_a, int p_b, int p_c, int p_d, int p_e); // vtable+0x10
};

class CUnkMadeVehicle {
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
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual int Unk0x4c(); // vtable+0x4c
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void Unk0x6c(CUnkRaceContext* p_context); // vtable+0x6c
    virtual void Unk0x70();                          // vtable+0x70
    virtual void Unk0x74(CUnkVehicleSettings* p_settings, CUnkRaceContext* p_context, DaviString* p_name); // vtable+0x74

    char m_unk0x04[0xc4 - 0x04];
    CUnkVehicleBody* m_body; // 0xc4
};

class CUnk0x004bdeb0 {
public:
    void* Unk0x004bdeb0(int p_unk); // small_methods.cpp
};

class CVehicleType : public CUnk0x004bdeb0 {
public:
    CUnkMadeVehicle* Unk0x0050f350(CUnkVehicleSettings* p_settings, CUnkRaceContext* p_context,
        CDaviRCPtr<CDaviGameState> p_state, int p_unk);

    int Number() const { return m_number; }

    char m_unk0x00[0x0c];
    int m_number; // 0x0c
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0050f850
void CUnk0x0050f850::Unk0x0050f850(int p_first, int p_second)
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0050f350
CUnkMadeVehicle* CVehicleType::Unk0x0050f350(CUnkVehicleSettings* p_settings, CUnkRaceContext* p_context,
    CDaviRCPtr<CDaviGameState> p_state, int p_unk)
{
    DaviString name = DaviString::Format("%s_%d", Unk0x0048dda0(p_state.Get()).Text(), Number());
    CUnkMadeVehicle* vehicle = static_cast<CUnkMadeVehicle*>(Unk0x004bdeb0(reinterpret_cast<int>(&name)));
    int settings = reinterpret_cast<int>(p_settings);
    int context = reinterpret_cast<int>(p_context);
    reinterpret_cast<CUnkPartMaker*>(vehicle)->Unk0x0050f9e0(settings, context);
    reinterpret_cast<CUnkPartMaker*>(vehicle)->Unk0x0050fa90(settings, context);
    reinterpret_cast<CUnk0x0050a360*>(vehicle)->Unk0x0050a360(
        *reinterpret_cast<const DaviString*>(p_settings->m_unk0x0c), p_settings->m_unk0x54);
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(vehicle)->Unk0x004b7820(p_state.Get(), 1);
    reinterpret_cast<CUnkTuner*>(vehicle)->Unk0x0050f790(
        reinterpret_cast<CUnkTunedVehicle*>(p_settings), reinterpret_cast<CUnkTunerContext*>(p_context));
    Unk0x00574250(p_state.Get(), 1, 1, 0);
    reinterpret_cast<CUnkExtraDataHolder*>(vehicle)->Unk0x004b7c90(true);
    vehicle->Unk0x6c(p_context);
    CUnkVehicleBody* body = vehicle->m_body;
    int second = p_context->m_unk0x08;
    int first = p_context->m_unk0x0c;
    body->Unk0x10(vehicle, p_unk, first, second, vehicle->Unk0x4c(), p_settings->m_unk0x54);
    vehicle->Unk0x70();
    vehicle->Unk0x74(p_settings, p_context, &name);
    reinterpret_cast<CUnk0x0050f850*>(vehicle)->Unk0x0050f850(settings, context);
    reinterpret_cast<CUnkMade*>(vehicle)->Unk0x0050fa00(settings, context);
    reinterpret_cast<CUnk0x0050fa40*>(vehicle)->Unk0x0050fa40(settings, context);
    reinterpret_cast<CUnkPartHolder*>(vehicle)->Unk0x0050fab0(settings, context);
    reinterpret_cast<CUnk0x0050af10*>(vehicle)->Unk0x0050af10(p_settings->m_unk0x5c);
    return vehicle;
}

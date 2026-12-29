// Functions with the shape of one that already matches: another adapter's factory, another setting that is read, and
// a few forwards. CAICheapTrafficVehicleUpdateState, CHumanVehicleDriver, CVehicleSireneAdapter and the CForm classes
// are the game's names (from its RTTI); the CUnk names and all members and functions are ours.

#include <math.h>
#include <stdio.h>

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#pragma auto_inline(off)

DaviString Unk0x0048e3d0(void* p_unk, const char* p_section, const char* p_key, const char* p_default);

// FUNCTION: KNIGHTRIDER 0x005025c0
bool Unk0x005025c0(void* p_unk)
{
    return Unk0x0048e3d0(p_unk, "general", "texturechange", "false").ToBool();
}

// FUNCTION: KNIGHTRIDER 0x00482080
int Unk0x00482080(FILE* p_file)
{
    return fclose(p_file);
}

class CUnkListedSlot {
public:
    void Unk0x004cbdb0(int p_value); // frame_steps_and_comparisons.cpp
};

class CUnkListedSlots {
public:
    void Unk0x004d23b0(int p_value, int p_index);

    char m_unk0x00[8];
    CUnkListedSlot** m_slots; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x004d23b0
void CUnkListedSlots::Unk0x004d23b0(int p_value, int p_index)
{
    if (m_slots[p_index]) {
        m_slots[p_index]->Unk0x004cbdb0(p_value);
    }
}

class CUnk0x00515680 {
public:
    void Unk0x00515680(int p_value);
};

class CUnkLimitUser {
public:
    void Unk0x00521d50(int p_value);
};

class CAICheapTrafficVehicleUpdateState {
public:
    void Unk0x00521fb0(int p_value);
};

// FUNCTION: KNIGHTRIDER 0x00521fb0
void CAICheapTrafficVehicleUpdateState::Unk0x00521fb0(int p_value)
{
    reinterpret_cast<CUnk0x00515680*>(this)->Unk0x00515680(p_value);
    reinterpret_cast<CUnkLimitUser*>(this)->Unk0x00521d50(p_value);
}

class CUnk0x004ff340 {
public:
    void Unk0x004ff370(); // leaf_methods_vehicles.cpp
};

class CUnkSirenSounds {
public:
    void Unk0x004fd100();

    char m_unk0x00[4];
    bool m_active; // 0x04
    char m_unk0x05[0x174 - 5];
    CUnk0x004ff340 m_siren; // 0x174
    char m_unk0x175[0x198 - 0x175];
    bool m_heard;    // 0x198
    bool m_muted;    // 0x199
    bool m_quiet;    // 0x19a
    char m_unk0x19b[0x1a3 - 0x19b];
    bool m_hasSiren; // 0x1a3
};

// FUNCTION: KNIGHTRIDER 0x004fd100
void CUnkSirenSounds::Unk0x004fd100()
{
    if (m_active && m_heard && !m_muted && !m_quiet && m_hasSiren) {
        m_siren.Unk0x004ff370();
    }
}

class CUnkHeld : public CDaviRC {};

class CUnkCallee0x004be8a0 {
public:
    void Unk0x004be8a0(int p_unk, CDaviRCPtr<CUnkHeld> p_held); // game_state_tree.cpp
};

class CUnkMarkedState {
public:
    void Unk0x005327d0();

    char m_unk0x00[0x14];
    bool m_unk0x14; // 0x14
};

// FUNCTION: KNIGHTRIDER 0x005327d0
void CUnkMarkedState::Unk0x005327d0()
{
    m_unk0x14 = true;
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(1, 0);
}

struct CUnkPairOfNone {
    CUnkPairOfNone();

    int m_first;  // 0x00
    int m_second; // 0x04
};

// FUNCTION: KNIGHTRIDER 0x004d4810
CUnkPairOfNone::CUnkPairOfNone() : m_first(-1), m_second(-1)
{
}

class CUnkVehicleSounds {
public:
    void Unk0x004fd080(); // vehicle_sound_switches.cpp
};

class CUnkSoundOwner {
public:
    void Unk0x0050a770();

    char m_unk0x00[0x278];
    CUnkVehicleSounds* m_sounds; // 0x278
};

// FUNCTION: KNIGHTRIDER 0x0050a770
void CUnkSoundOwner::Unk0x0050a770()
{
    if (m_sounds) {
        m_sounds->Unk0x004fd080();
    }
}

class CUnkDefaulted {
public:
    void Unk0x004145f0(int p_value);
    void Unk0x00414600(int p_value, int p_unk);
};

// STUB: KNIGHTRIDER 0x00414600
void CUnkDefaulted::Unk0x00414600(int p_value, int p_unk)
{
}

// FUNCTION: KNIGHTRIDER 0x004145f0
void CUnkDefaulted::Unk0x004145f0(int p_value)
{
    Unk0x00414600(p_value, 0);
}

class CHumanVehicleDriver {
public:
    void Unk0x00508400(int p_unk);

private:
    void Unk0x0050e070(int p_unk, float p_value);
};

// FUNCTION: KNIGHTRIDER 0x00508400
void CHumanVehicleDriver::Unk0x00508400(int p_unk)
{
    Unk0x0050e070(p_unk, 0.0f);
}

class CVehicleSireneAdapter {
public:
    CVehicleSireneAdapter(const DaviString& p_name); // counted_constructors.cpp

    char m_unk0x00[0x20];
};

// FUNCTION: KNIGHTRIDER 0x00514b80
CVehicleSireneAdapter* Unk0x00514b80(const DaviString& p_name)
{
    return new CVehicleSireneAdapter(p_name);
}

class CUnkDriverGoal {
public:
    CUnkDriverGoal(int p_first, int p_second, int p_third);

    char m_unk0x00[0x80];
};

// STUB: KNIGHTRIDER 0x00523990
CUnkDriverGoal::CUnkDriverGoal(int p_first, int p_second, int p_third)
{
}

// FUNCTION: KNIGHTRIDER 0x00523f60
CUnkDriverGoal* Unk0x00523f60(int p_first, int p_second, int p_third)
{
    return new CUnkDriverGoal(p_first, p_second, p_third);
}

class CFormDifficulty {
    friend class CUnkShownForm;
    bool Unk0x0053e320();
};

class CUnkShownForm {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void Unk0xec(int p_unk);

    void Unk0x00549790();
};

// FUNCTION: KNIGHTRIDER 0x00549790
void CUnkShownForm::Unk0x00549790()
{
    Unk0xec(0);
    reinterpret_cast<CFormDifficulty*>(this)->Unk0x0053e320();
}

// Forwards, a trigger's contact and a steering value, whose callees already match. CAidedSteeringStrategy,
// CDaviGameObjectDestinationTrigger and CGOSpecialZoneTrigger are the game's names (from its RTTI).

int Unk0x00481400(int p_slot, void* p_buffer, unsigned int p_count); // save_file_sizes.cpp
long Unk0x00481530(int p_slot, long p_offset, int p_origin);         // save_file_sizes.cpp
float Unk0x004cbad0(float p_value, float p_low, float p_high);

extern const float g_unk0x00614928;
extern const float g_unk0x0061492c;

// FUNCTION: KNIGHTRIDER 0x004d6b40
long __stdcall Unk0x004d6b40(int p_slot, long p_offset, int p_origin)
{
    return Unk0x00481530(p_slot, p_offset, p_origin);
}

// FUNCTION: KNIGHTRIDER 0x004d6b60
int __stdcall Unk0x004d6b60(int p_slot, void* p_buffer, unsigned int p_count)
{
    return Unk0x00481400(p_slot, p_buffer, p_count);
}

struct CUnkSteeringValues {
    char m_unk0x00[8];
    float m_speed; // 0x08
    char m_unk0x0c[0x34 - 0xc];
    float m_factor; // 0x34
};

class CAidedSteeringStrategy {
public:
    void Unk0x004fb940(void* p_unk);

    char m_unk0x00[8];
    CUnkSteeringValues* m_values; // 0x08
};

static inline float Unk0x004fb940Size(float p_value)
{
    return (float)fabs(p_value);
}

// FUNCTION: KNIGHTRIDER 0x004fb940
void CAidedSteeringStrategy::Unk0x004fb940(void* p_unk)
{
    CUnkSteeringValues* values = m_values;
    values->m_factor = Unk0x004cbad0(Unk0x004fb940Size(values->m_speed), g_unk0x00614928, g_unk0x0061492c);
}

class CUnkVehicleContact;

class CGOSpecialZoneTrigger {
public:
    void Unk0x0052eaf0(CUnkVehicleContact* p_contact, int p_unk); // vehicle_factories.cpp
};

class CDaviGameObjectDestinationTrigger {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual bool Unk0x4c(CUnkVehicleContact* p_contact);

    void Unk0x0052ed70(CUnkVehicleContact* p_contact, int p_unk);

    char m_unk0x04[0x11c - 4];
    bool m_reached;                // 0x11c
    CUnkVehicleContact* m_contact; // 0x120
};

// FUNCTION: KNIGHTRIDER 0x0052ed70
void CDaviGameObjectDestinationTrigger::Unk0x0052ed70(CUnkVehicleContact* p_contact, int p_unk)
{
    reinterpret_cast<CGOSpecialZoneTrigger*>(this)->Unk0x0052eaf0(p_contact, p_unk);
    if (Unk0x4c(p_contact)) {
        m_reached = true;
        m_contact = p_contact;
    }
}

// A device's axis mode, a pair of angles and a copied position.

struct CUnkPropertyHeader {
    int m_size;
    int m_headerSize;
    int m_object;
    int m_how;
};

struct CUnkPropertyValue {
    CUnkPropertyHeader m_header;
    int m_data;
};

// The part of IDirectInputDevice that is used here.
struct CUnkAxisDevice {
    virtual void __stdcall V0();
    virtual void __stdcall V1();
    virtual void __stdcall V2();
    virtual void __stdcall V3();
    virtual void __stdcall V4();
    virtual void __stdcall V5();
    virtual int __stdcall SetProperty(int p_property, const CUnkPropertyHeader* p_value); // vtable+0x18
};

class CUnk0x004c62a0 {
public:
    int Unk0x004c62a0(); // trivial_methods.cpp
    void Unk0x004c9250();
};

// FUNCTION: KNIGHTRIDER 0x004c9250
void CUnk0x004c62a0::Unk0x004c9250()
{
    CUnkPropertyValue value;
    value.m_header.m_size = sizeof(value);
    value.m_header.m_headerSize = sizeof(value.m_header);
    value.m_header.m_object = 0;
    value.m_header.m_how = 0;
    value.m_data = 1;
    reinterpret_cast<CUnkAxisDevice*>(Unk0x004c62a0())->SetProperty(2, &value.m_header);
}

// FUNCTION: KNIGHTRIDER 0x00485440
void Unk0x00485440(const float* p_bounds, float* p_first, float* p_second)
{
    *p_first = (float)atan2(fabs(p_bounds[1] - p_bounds[0]), 2.0) * 114.59155f;
    *p_second = (float)atan2(fabs(p_bounds[3] - p_bounds[2]), 2.0) * 114.59155f;
}

struct CUnkPosition {
    CUnkPosition(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkPositionSource {
    char m_unk0x00[8];
    const float* m_position; // 0x08
};

class CUnkPositioned {
public:
    CUnkPosition Unk0x004cc050() const;

    CUnkPositionSource* m_source; // 0x00
};

// FUNCTION: KNIGHTRIDER 0x004cc050
CUnkPosition CUnkPositioned::Unk0x004cc050() const
{
    const float* position = m_source->m_position;
    CUnkPosition result(position[0], position[1], position[2]);
    return result;
}

// A gauge's event passed on to each part, and a recorded vehicle's step.

struct CUnkGaugeEvent;

class CUnkGaugeSaver {
public:
    void Unk0x00415b20(const CUnkGaugeEvent* p_event); // timed_steps_and_sound_calls.cpp
};

class CLeaf0x00415b00 {
public:
    void Unk0x00415b00(void* p_unk); // leaf_getters_50f.cpp
};

class CUnk0x004155b0 {
public:
    void Unk0x004155b0(); // driver_states.cpp
};

class CUnkHornButton {
public:
    void Unk0x00415a20(int p_unk); // timed_steps_and_sound_calls.cpp
};

class CLeaf0x00415ae0 {
public:
    void Unk0x00415ae0(); // leaf_getters_50.cpp
};

class CLeaf0x0041b580 {
public:
    void Unk0x0041b580(); // leaf_getters_50f.cpp
};

class CUnkGauge {
public:
    void Unk0x00415440(CUnkGaugeEvent* p_event);

    char m_unk0x00[0x3c];
    CLeaf0x0041b580* m_unk0x3c; // 0x3c
};

// FUNCTION: KNIGHTRIDER 0x00415440
void CUnkGauge::Unk0x00415440(CUnkGaugeEvent* p_event)
{
    reinterpret_cast<CUnkGaugeSaver*>(this)->Unk0x00415b20(p_event);
    reinterpret_cast<CLeaf0x00415b00*>(this)->Unk0x00415b00(p_event);
    reinterpret_cast<CUnk0x004155b0*>(this)->Unk0x004155b0();
    reinterpret_cast<CUnkHornButton*>(this)->Unk0x00415a20(reinterpret_cast<int>(p_event));
    reinterpret_cast<CLeaf0x00415ae0*>(this)->Unk0x00415ae0();
    if (m_unk0x3c) {
        m_unk0x3c->Unk0x0041b580();
    }
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(2, 0);
}

class CVehicleMotionRecorder {
public:
    void Unk0x00439810(int p_unk); // motion_recorder_and_casts.cpp
};

class CLeaf0x004397d0 {
public:
    void Unk0x004397d0(); // leaf_getters_100.cpp
};

class CUnkListenedTo {
public:
    void Unk0x004b7d40(); // level_node_and_log_methods.cpp
};

struct CUnkRecordedState {
    char m_unk0x00[0x14];
    unsigned short m_active : 1; // 0x14
};

class CUnkRecordedPart {
public:
    void Unk0x0043a610();

    CUnkRecordedState* State() const { return m_hasState ? m_state : 0; }

    char m_unk0x00[0x94];
    bool m_hasState;                 // 0x94
    CUnkRecordedState* m_state;      // 0x98
    char m_unk0x9c[0x3c8 - 0x9c];
    int m_unk0x3c8;                  // 0x3c8
    char m_recorder[4];              // 0x3cc
};

// FUNCTION: KNIGHTRIDER 0x0043a610
void CUnkRecordedPart::Unk0x0043a610()
{
    reinterpret_cast<CVehicleMotionRecorder*>(m_recorder)->Unk0x00439810(reinterpret_cast<int>(&m_unk0x3c8));
    reinterpret_cast<CLeaf0x004397d0*>(m_recorder)->Unk0x004397d0();
    State()->m_active = 0;
    reinterpret_cast<CUnkListenedTo*>(this)->Unk0x004b7d40();
}

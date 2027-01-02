// Functions with the shape of one that already matches: another adapter's factory, another setting that is read, and
// a few forwards. CAICheapTrafficVehicleUpdateState, CHumanVehicleDriver, CVehicleSireneAdapter and the CForm classes
// are the game's names (from its RTTI); the CUnk names and all members and functions are ours.

#include "checked_list.h"
#include "countdown.h"
#include "davi_memory.h"
#include <math.h>
#include <stdio.h>

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "effect_animation_controller.h"
#include "zeroed.h"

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

struct CUnkVector3;

class CUnkSlot {
public:
    void Unk0x004cbdb0(const CUnkVector3* p_push); // vehicle_steps_two.cpp
};

class CUnkListedSlots {
public:
    void Unk0x004d23b0(int p_value, int p_index);

    char m_unk0x00[8];
    CUnkSlot** m_slots; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x004d23b0
void CUnkListedSlots::Unk0x004d23b0(int p_value, int p_index)
{
    if (m_slots[p_index]) {
        m_slots[p_index]->Unk0x004cbdb0(reinterpret_cast<const CUnkVector3*>(p_value));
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
    float m_steering; // 0x08: as in vehicle_controller_strategy.h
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
    float factor = Unk0x004cbad0(Unk0x004fb940Size(values->m_steering), g_unk0x00614928, g_unk0x0061492c);
    values->m_factor = factor;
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
    virtual int __stdcall GetProperty(int p_property, CUnkPropertyHeader* p_value);       // vtable+0x14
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
    CVehicleMotionRecorder();      // leaf_constructors_engine.cpp
    void Unk0x00439810(const DaviString& p_name); // motion_recorder_and_casts.cpp

    char m_unk0x00[0x3c];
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
    reinterpret_cast<CVehicleMotionRecorder*>(m_recorder)->Unk0x00439810(*reinterpret_cast<const DaviString*>(&m_unk0x3c8));
    reinterpret_cast<CLeaf0x004397d0*>(m_recorder)->Unk0x004397d0();
    State()->m_active = 0;
    reinterpret_cast<CUnkListenedTo*>(this)->Unk0x004b7d40();
}

// A legal text's key, a video's frame, a backup goal's speed, a traffic generator's timer and the reset of a
// vehicle's marks. CDaviVideoPlayerPC, CAIGoalBackup, CAppGameStateLegalText and CAICheapTrafficGenerator are the
// game's names (from its RTTI).

class CUnkStageUser {
public:
    void Unk0x0040e530(int p_value); // tiny_calls.cpp
};

class CUnk0x004196f0 {
public:
    void Unk0x004196f0(); // leaf_methods_settings.cpp
};

struct CUnkTextEvent {
    float m_x;
    float m_y;
    int m_key;

    float X() const { return m_x; }
    float Y() const { return m_y; }
};

class CAppGameStateLegalText;

struct CUnkTextMessage {
    float m_x;
    float m_y;
    int m_key;
    int m_text;
    CAppGameStateLegalText* m_sender;
};

class CAppGameStateLegalText {
public:
    void Unk0x0040e4c0(const CUnkTextEvent* p_event);

    char m_unk0x00[0x10];
    int m_stage; // 0x10
    char m_unk0x14[0x30 - 0x14];
    int m_text;           // 0x30
    CUnk0x004196f0* m_unk0x34; // 0x34
};

// FUNCTION: KNIGHTRIDER 0x0040e4c0
void CAppGameStateLegalText::Unk0x0040e4c0(const CUnkTextEvent* p_event)
{
    CUnkTextMessage message;
    message.m_x = p_event->X();
    message.m_y = p_event->Y();
    message.m_key = p_event->m_key;
    message.m_text = m_text;
    message.m_sender = this;
    switch (m_stage) {
    case 2:
        reinterpret_cast<CUnkStageUser*>(this)->Unk0x0040e530(reinterpret_cast<int>(&message));
        break;
    case 1:
        if (m_unk0x34) {
            m_unk0x34->Unk0x004196f0();
        }
        reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(2, 0);
        break;
    }
}

// The parts of DirectShow's multimedia stream and stream sample that are used here.
struct CUnkMediaStream {
    virtual void __stdcall V0();
    virtual void __stdcall V1();
    virtual void __stdcall V2();
    virtual void __stdcall V3();
    virtual void __stdcall V4();
    virtual void __stdcall V5();
    virtual void __stdcall V6();
    virtual int __stdcall SetState(int p_state); // vtable+0x1c
    virtual void __stdcall V8();
    virtual void __stdcall V9();
    virtual int __stdcall Seek(__int64 p_time); // vtable+0x28
};

struct CUnkStreamSample {
    virtual void __stdcall V0();
    virtual void __stdcall V1();
    virtual void __stdcall V2();
    virtual void __stdcall V3();
    virtual void __stdcall V4();
    virtual void __stdcall V5();
    virtual int __stdcall Update(int p_flags, void* p_event, void* p_routine, int p_data); // vtable+0x18
};

class CDaviVideoPlayerPC {
public:
    void Unk0x004e2820();

    char m_unk0x00[8];
    bool m_ended;   // 0x08
    bool m_running; // 0x09
    char m_unk0x0a[0x14 - 0x0a];
    CUnkMediaStream* m_stream; // 0x14
    char m_unk0x18[8];
    CUnkStreamSample* m_sample; // 0x20
};

// FUNCTION: KNIGHTRIDER 0x004e2820
void CDaviVideoPlayerPC::Unk0x004e2820()
{
    if (!m_running) {
        if (m_stream) {
            m_stream->Seek(0);
            m_stream->SetState(1);
        }
        m_running = true;
    }
    int result = m_sample->Update(0, 0, 0, 0);
    if (result) {
        m_stream->SetState(0);
        m_running = false;
        if (result == 0x40003) {
            m_ended = true;
        }
    }
}

class CUnkOvertake {
public:
    bool Unk0x0051e680(); // small_vectors.cpp

    char m_unk0x00[0x1a8];
    bool m_unk0x1a8; // 0x1a8
};

float Unk0x004de9a0(float p_from, float p_to); // driver_settings.cpp

class CAIGoalBackup {
public:
    float Unk0x005224d0(int p_unk);

    char m_unk0x00[8];
    bool m_active; // 0x08
    char m_unk0x09[3];
    CUnkOvertake* m_driver; // 0x0c
    char m_unk0x10[0x44 - 0x10];
    int m_phase; // 0x44
};

// FUNCTION: KNIGHTRIDER 0x005224d0
float CAIGoalBackup::Unk0x005224d0(int p_unk)
{
    float speed = 0.0f;
    if (m_active) {
        if (m_phase == 4) {
            m_driver->m_unk0x1a8 = false;
            return 0.0f;
        }
        m_phase = 1;
        return 1.0f;
    }
    if (m_driver->Unk0x0051e680()) {
        return Unk0x004de9a0(0.4f, 0.52f);
    }
    return speed;
}

struct CUnkTrafficState {
    char m_unk0x00[0xa8];
    int m_mode; // 0xa8
};

struct CUnkTrafficTick {
    int m_unk0x00;
    float m_delta; // 0x04
    int m_unk0x08;
    CUnkTrafficState* m_state; // 0x0c

    float Delta() const { return m_delta; }
};

class CAICheapTrafficGenerator {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void Spawn(CUnkTrafficTick* p_tick, int p_unk); // vtable+0x10
    virtual void Update(CUnkTrafficTick* p_tick);           // vtable+0x14
    virtual float Scale();                                  // vtable+0x18

    void Unk0x005271f0(CUnkTrafficTick* p_tick);

    bool m_enabled; // 0x04
    char m_unk0x05[0x14 - 5];
    float m_from; // 0x14
    float m_to;   // 0x18
    int m_unk0x1c;
    char m_unk0x20[0x2c - 0x20];
    float m_wait; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x005271f0
void CAICheapTrafficGenerator::Unk0x005271f0(CUnkTrafficTick* p_tick)
{
    if (m_enabled) {
        Update(p_tick);
        if (p_tick->m_state->m_mode == 1) {
            if ((m_wait -= p_tick->Delta()) <= 0.0f) {
                Spawn(p_tick, m_unk0x1c);
                float scale = Scale();
                m_wait = Unk0x004de9a0(m_from, m_to) * scale;
            }
        }
    }
}

struct CUnkMark {
    int m_unk0x00[3];
    int m_value; // 0x0c
};

struct CUnkMarkList {
    char m_unk0x00[0x24];
    CUnkMark* m_marks; // 0x24
    char m_unk0x28[0x2e - 0x28];
    short m_last; // 0x2e
};

struct CUnkMarkedVehicle {
    char m_unk0x00[0xe8];
    CUnkMarkList* m_list; // 0xe8
    char m_unk0xec[0x104 - 0xec];
    int m_used; // 0x104
};

extern const float g_unk0x00614944;

class CUnk0x00501550 {
public:
    void Unk0x00501550();
};

static inline float Unk0x005012a0Delay()
{
    return g_unk0x00614944;
}

class CUnkMarker {
public:
    void Unk0x005012a0();

    char m_unk0x00[0xc4];
    CUnkMarkedVehicle* m_vehicle; // 0xc4
    char m_unk0xc8[8];
    float m_unk0xd0;
    float m_unk0xd4;
    float m_unk0xd8;
    bool m_unk0xdc;
};

// FUNCTION: KNIGHTRIDER 0x005012a0
void CUnkMarker::Unk0x005012a0()
{
    CUnkMarkedVehicle* vehicle = m_vehicle;
    if (vehicle->m_used > 0) {
        CUnkMark* mark = &vehicle->m_list->m_marks[vehicle->m_used + 1];
        mark->m_value = 0;
        mark[-1].m_value = 0;
        m_vehicle->m_list->m_last = -1;
        m_unk0xd0 = Unk0x005012a0Delay();
        m_unk0xd4 = g_unk0x00613b5c;
        m_unk0xd8 = 1.0f;
        m_unk0xdc = true;
    } else {
        reinterpret_cast<CUnk0x00501550*>(this)->Unk0x00501550();
    }
}

// The constructors along the chain of vehicles. CVehicle, CPlayerVehicle, CGeneralVehicle and CPlayedBackVehicle are
// the game's names (from its RTTI). Their destructors, in other files, divide the members differently.

class CVehicleType;
class CPlayerVehicleType;
class CGeneralVehicleType;
class CPlayedBackVehicleType;

class CVehicle {
public:
    CVehicle(void* p_unk, CVehicleType* p_type);
    virtual ~CVehicle();

    char m_unk0x04[0x318 - 4];
};

class CUnkRecord {
public:
    CUnkRecord(); // small_defaults.cpp
    virtual void Unk0x00();

    char m_unk0x04[0x84];
};

class CPlayerVehicle : public CVehicle {
public:
    CPlayerVehicle(void* p_unk, CPlayerVehicleType* p_type);
    virtual ~CPlayerVehicle();
    void Unk0x00509950(int p_unk); // leaf_methods_elements.cpp

    bool m_unk0x318;
    int m_unk0x31c;
    DaviString m_unk0x320;
    CUnkRecord m_unk0x324;
    bool m_unk0x3ac;
};

// FUNCTION: KNIGHTRIDER 0x00509730
CPlayerVehicle::CPlayerVehicle(void* p_unk, CPlayerVehicleType* p_type)
    : CVehicle(p_unk, reinterpret_cast<CVehicleType*>(p_type)), m_unk0x318(false), m_unk0x31c(0), m_unk0x320(""),
      m_unk0x3ac(false)
{
}

class CGeneralVehicle : public CPlayerVehicle {
public:
    CGeneralVehicle(void* p_unk, CGeneralVehicleType* p_type);
    virtual ~CGeneralVehicle();

    bool m_unk0x3b0;
    bool m_unk0x3b1;
    CUnkZeroed<int> m_unk0x3b4;
    int m_unk0x3b8;
    int m_unk0x3bc;
    int m_unk0x3c0;
    int m_unk0x3c4;
};

// FUNCTION: KNIGHTRIDER 0x00422450
CGeneralVehicle::CGeneralVehicle(void* p_unk, CGeneralVehicleType* p_type)
    : CPlayerVehicle(p_unk, reinterpret_cast<CPlayerVehicleType*>(p_type)), m_unk0x3b0(true), m_unk0x3b1(true), m_unk0x3b8(0), m_unk0x3bc(0), m_unk0x3c0(0), m_unk0x3c4(0)
{
}

class CPlayedBackVehicle : public CGeneralVehicle {
public:
    CPlayedBackVehicle(void* p_unk, CPlayedBackVehicleType* p_type);
    virtual ~CPlayedBackVehicle();

    DaviString m_unk0x3c8;
    CVehicleMotionRecorder m_unk0x3cc;
    int m_unk0x408;
    int m_unk0x40c;
    bool m_unk0x410;
    CUnkZeroed<int> m_unk0x414;
};

// FUNCTION: KNIGHTRIDER 0x0043a530
CPlayedBackVehicle::CPlayedBackVehicle(void* p_unk, CPlayedBackVehicleType* p_type)
    : CGeneralVehicle(p_unk, reinterpret_cast<CGeneralVehicleType*>(p_type)), m_unk0x408(5), m_unk0x40c(10),
      m_unk0x410(false)
{
}

#include "davi_array.h"
#include "davi_setting.h"
#include <stdlib.h>

// The goal that rams the other car. CAIGoalBash is the game's name (from its RTTI).
class CAIGoal {
public:
    CAIGoal(void* p_unk);
    virtual ~CAIGoal();

    char m_unk0x04[8];
};

class CAIGoalWithTarget : public CAIGoal {
public:
    CAIGoalWithTarget(void* p_unk, void* p_target); // base_derived_constructors.cpp
    virtual ~CAIGoalWithTarget();

    void* m_target; // 0x0c
    int m_unk0x10;
};

class CAIGoalSettings522810 {
public:
    void Unk0x00522810(); // ai_goal_settings.cpp
};

class CAIGoalBash : public CAIGoalWithTarget {
public:
    CAIGoalBash(void* p_unk, void* p_target);
    virtual ~CAIGoalBash();

    float m_unk0x14;
    float m_unk0x18;
    float m_unk0x1c;
    float m_unk0x20;
    float m_unk0x24;
    float m_unk0x28;
    float m_unk0x2c;
    int m_unk0x30;
    int m_unk0x34;
};

// FUNCTION: KNIGHTRIDER 0x00522760
CAIGoalBash::CAIGoalBash(void* p_unk, void* p_target)
    : CAIGoalWithTarget(p_unk, p_target), m_unk0x14(100.0f), m_unk0x18(20.0f), m_unk0x1c(30.0f), m_unk0x20(5.0f),
      m_unk0x24(50.0f), m_unk0x28(5.0f), m_unk0x2c((rand() % 1000) * 0.001f * m_unk0x20), m_unk0x30(0), m_unk0x34(0)
{
    reinterpret_cast<CAIGoalSettings522810*>(this)->Unk0x00522810();
}

// The settings of a particle trail. CEffectParticleTrailSettings and CEffectParticleSkinSettings are the game's names.
class CEffectParticleSkinSettings : public CDaviRC {
public:
    CEffectParticleSkinSettings(); // member_constructors2.cpp

    char m_unk0x08[0x28 - 8];
};

class CLeaf0x004f79b0 {
public:
    void Unk0x004f79b0(); // leaf_getters_50d.cpp
};

class CEffectParticleTrailSettings : public CDaviRC {
public:
    CEffectParticleTrailSettings();
    virtual ~CEffectParticleTrailSettings();

    float m_minDistance; // 0x08
    float m_unk0x0c;
    float m_maxAngle; // 0x10
    float m_unk0x14;
    float m_unk0x18;
    float m_unk0x1c;
    float m_unk0x20;
    float m_unk0x24;
    float m_unk0x28;
    int m_unk0x2c;
    float m_unk0x30;
    bool m_optimize; // 0x34
    DaviArray<int> m_unk0x38;
    CDaviRCPtr<CEffectParticleSkinSettings> m_skin; // 0x44
    CDaviRCPtr<CDaviRC> m_unk0x48;
};

// FUNCTION: KNIGHTRIDER 0x004f7860
CEffectParticleTrailSettings::CEffectParticleTrailSettings()
    : m_minDistance(0.01f), m_maxAngle(0.034906585f), m_unk0x18(0.05f), m_unk0x1c(4.0f), m_unk0x20(1.0f),
      m_unk0x24(0.25f), m_unk0x28(1.0f), m_unk0x2c(0), m_unk0x30(1.0f), m_optimize(true),
      m_skin(new CEffectParticleSkinSettings)
{
    reinterpret_cast<CLeaf0x004f79b0*>(this)->Unk0x004f79b0();
}

// An effect. CEffect, CEffectTrail and CEffectTrailType are the game's names (from its RTTI).
class CEffectTrailType;

class CEffect {
public:
    CEffect(void* p_unk, void* p_type); // object_constructors.cpp
    virtual ~CEffect();
    void Unk0x004e9050(bool p_on, bool p_children); // scene_object_casts.cpp

    char m_unk0x04[0xd4 - 4];
};

struct CUnkTrailPoint {
    float m_x;
    float m_y;
    float m_z;
};

// LIKELY NetImmerse's zero point.
// GLOBAL: KNIGHTRIDER 0x0065cb00
CUnkTrailPoint g_unk0x0065cb00;

class CEffectTrail : public CEffect {
public:
    CEffectTrail(void* p_unk, CEffectTrailType* p_type);
    virtual ~CEffectTrail();

    CUnkPreset<int> m_unk0xd4;
    int m_unk0xd8;
    int m_unk0xdc;
    float m_unk0xe0;
    float m_unk0xe4;
    int m_unk0xe8;
    int m_unk0xec;
    int m_unk0xf0;
    int m_unk0xf4;
    int m_unk0xf8;
    float m_unk0xfc;
    int m_unk0x100[3];
    CUnkTrailPoint m_unk0x10c;
    int m_unk0x118;
};

// FUNCTION: KNIGHTRIDER 0x004fa060
CEffectTrail::CEffectTrail(void* p_unk, CEffectTrailType* p_type)
    : CEffect(p_unk, p_type), m_unk0xd4(0), m_unk0xd8(0), m_unk0xdc(0), m_unk0xe0(0.04f), m_unk0xe4(0.5f),
      m_unk0xe8(0), m_unk0xec(0), m_unk0xf0(32), m_unk0xf4(8), m_unk0xf8(0), m_unk0xfc(50.0f),
      m_unk0x10c(g_unk0x0065cb00), m_unk0x118(0)
{
}

// The type of the dedicated objects. CAppGameObjectDedicatedType and CRaceGameObjectEntityType are the game's names.
class CRaceGameObjectEntityType {
public:
    CRaceGameObjectEntityType(const DaviString& p_name); // derived_constructors.cpp
    virtual ~CRaceGameObjectEntityType();

    char m_unk0x04[0x34 - 4];
};

class CUnk0x0048f090 {
public:
    CUnk0x0048f090();

    char m_unk0x00[0x18];
};

class CAppGameObjectDedicatedType : public CRaceGameObjectEntityType {
public:
    CAppGameObjectDedicatedType(CDaviRCPtr<CDaviRC> p_unk);
    virtual ~CAppGameObjectDedicatedType();

    int m_unk0x34;
    int m_unk0x38;
    int m_unk0x3c;
    bool m_unk0x40;
    CDaviRCPtr<CDaviRC> m_unk0x44;
    int m_unk0x48;
    int m_unk0x4c;
    int m_unk0x50;
    CUnk0x0048f090 m_unk0x54;
    int m_unk0x6c;
    CUnkZeroed<int> m_unk0x70;
    CUnkZeroed<int> m_unk0x74;
};

// FUNCTION: KNIGHTRIDER 0x00529140
CAppGameObjectDedicatedType::CAppGameObjectDedicatedType(CDaviRCPtr<CDaviRC> p_unk)
    : CRaceGameObjectEntityType("DedicatedObject"), m_unk0x34(0), m_unk0x38(0), m_unk0x3c(0), m_unk0x40(false),
      m_unk0x44(p_unk), m_unk0x48(0), m_unk0x4c(0), m_unk0x50(0), m_unk0x6c(0)
{
}

// The score of a track. CTrackScore and CGameScore are the game's names (from its RTTI).
class CGameScore {
public:
    CGameScore(); // presence_wheel_and_score_constructors.cpp
    virtual ~CGameScore();

    char m_unk0x04[0x20 - 4];
};

// VTABLE: KNIGHTRIDER 0x006166fc
class CTrackScore : public CGameScore {
public:
    CTrackScore();
    virtual ~CTrackScore();

    int m_unk0x20;
};

// FUNCTION: KNIGHTRIDER 0x00531ac0
CTrackScore::CTrackScore() : m_unk0x20(0)
{
}

// A character and a text: the constructor takes the text and starts with a comma.
class CUnkSeparatedText {
public:
    CUnkSeparatedText(const DaviString& p_text);

    DaviString m_text; // 0x00
    char m_separator;  // 0x04
};

// FUNCTION: KNIGHTRIDER 0x004dea00
CUnkSeparatedText::CUnkSeparatedText(const DaviString& p_text) : m_separator(',')
{
    m_text = p_text;
}

// Takes its value from a setting and tells it to its three copies.
class CUnkSettingValue {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14(int p_value);

    void Unk0x004a1b00(CDaviSettingInfo* p_setting);

    char m_unk0x04[0x2c - 4];
    int m_unk0x2c;
    int m_unk0x30;
    int m_unk0x34;
};

// FUNCTION: KNIGHTRIDER 0x004a1b00
void CUnkSettingValue::Unk0x004a1b00(CDaviSettingInfo* p_setting)
{
    int value = p_setting->Unk0x004dd850().ToInt();
    V14(value);
    m_unk0x2c = value;
    m_unk0x30 = value;
    m_unk0x34 = value;
}

struct CUnkShownBody {
    char m_unk0x00[0x16c];
    bool m_shown; // 0x16c
};

struct CUnkShownObject {
    char m_unk0x00[0xc4];
    CUnkShownBody* m_body; // 0xc4
};

struct CUnkShownEntry {
    char m_unk0x00[0x08];
    CUnkShownObject* m_object; // 0x08
};

class CUnkShownList {
public:
    void Unk0x0052d000();

    char m_unk0x00[0x14];
    CUnkShownEntry** m_entries; // 0x14
    int m_count;                // 0x18
};

// FUNCTION: KNIGHTRIDER 0x0052d000
void CUnkShownList::Unk0x0052d000()
{
    for (int i = 0; i < m_count; i++) {
        CUnkShownEntry** slot = &m_entries[i];
        if (*slot && (*slot)->m_object) {
            (*slot)->m_object->m_body->m_shown = false;
        }
    }
}

struct CUnkPlaceData {
    char m_unk0x00[0x08];
    int m_level;   // 0x08
    int m_unk0x0c; // 0x0c
};

struct CUnkPlaceOwner {
    char m_unk0x00[0x3ac];
    char* m_data; // 0x3ac
};

struct CUnkPlaceRequest {
    char m_unk0x00[0x08];
    CUnkPlaceOwner* m_owner; // 0x08
};

class CUnkPlaceSaver {
public:
    void Unk0x00417b70(const CUnkPlaceRequest* p_request);
    int Unk0x004180e0(int p_level); // small_arrays.cpp

    char m_unk0x00[0x120];
    int m_unk0x120;
    char m_unk0x124[0x140 - 0x124];
    int m_unk0x140;
};

// FUNCTION: KNIGHTRIDER 0x00417b70
void CUnkPlaceSaver::Unk0x00417b70(const CUnkPlaceRequest* p_request)
{
    CUnkPlaceData* data = reinterpret_cast<CUnkPlaceData*>(p_request->m_owner->m_data + 0x94);
    data->m_level = Unk0x004180e0(m_unk0x140);
    data->m_unk0x0c = m_unk0x120;
}

class CUnkPassedTarget : public CDaviRC {
public:
    void Unk0x004be9a0(int p_unk0, int p_unk1); // LIKELY CMemoryCardTarget's
};

class CMemoryCardTarget {
public:
    void Unk0x004be9a0(int p_unk0, int p_unk1);
};

class CUnkTargetPasser {
public:
    void Unk0x004150e0(int p_unk0, int p_unk1);

    CDaviRCPtr<CUnkPassedTarget> Target() const { return m_target; }

    char m_unk0x00[0x0c];
    CDaviRCPtr<CUnkPassedTarget> m_target; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x004150e0
void CUnkTargetPasser::Unk0x004150e0(int p_unk0, int p_unk1)
{
    CUnkPassedTarget* target = Target().Get();
    if (target) {
        reinterpret_cast<CMemoryCardTarget*>(target)->Unk0x004be9a0(p_unk0, p_unk1);
    }
}

// The goal that rams an opponent. CAIGoalBashByOpponent is the game's name (from its RTTI). Its constructor takes
// the two numbers two_argument_factories.cpp passes.
class CAIGoalSettings522d90 {
public:
    void Unk0x00522d90(); // ai_goal_settings.cpp
};

// VTABLE: KNIGHTRIDER 0x00615c58
class CAIGoalBashByOpponent : public CAIGoalBash {
public:
    CAIGoalBashByOpponent(int p_unk, int p_target);
    virtual ~CAIGoalBashByOpponent();

    int m_unk0x38;
    int m_unk0x3c;
    float m_unk0x40;
    float m_unk0x44;
    CUnkPreset<int> m_unk0x48;
    bool m_unk0x4c;
};

// FUNCTION: KNIGHTRIDER 0x00522d40
CAIGoalBashByOpponent::CAIGoalBashByOpponent(int p_unk, int p_target)
    : CAIGoalBash(reinterpret_cast<void*>(p_unk), reinterpret_cast<void*>(p_target)), m_unk0x38(2), m_unk0x3c(3),
      m_unk0x40(800.0f), m_unk0x44(100.0f), m_unk0x48(1), m_unk0x4c(false)
{
    reinterpret_cast<CAIGoalSettings522d90*>(this)->Unk0x00522d90();
}

// The sound of a vehicle's turbo. CAudibleVehicleTurbo and CDaviSoundProperty are the game's names (from its RTTI).
class CDaviSoundProperty : public CDaviRC {
public:
    CDaviSoundProperty(); // counted_deleting_destructors.cpp

    char m_unk0x08[0x14 - 8];
};

class CAudibleVehicleTurbo : public CDaviSoundProperty {
public:
    CAudibleVehicleTurbo();
    virtual ~CAudibleVehicleTurbo();

    CUnkPreset<int> m_unk0x14;
    int m_unk0x18;
    bool m_unk0x1c;
    int m_unk0x20;
};

// FUNCTION: KNIGHTRIDER 0x004ff200
CAudibleVehicleTurbo::CAudibleVehicleTurbo() : m_unk0x14(-1), m_unk0x18(-1), m_unk0x1c(false), m_unk0x20(0)
{
}

// Counted without the -1 on its release.
class CUnkPlainCounted {
public:
    virtual ~CUnkPlainCounted();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// Three texts and something counted; only the destructor is known.
class CUnkThreeTexts {
public:
    ~CUnkThreeTexts();

    DaviString m_first;           // 0x00
    DaviString m_second;          // 0x04
    DaviString m_third;           // 0x08
    CDaviRCPtr<CUnkPlainCounted> m_object; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x00490160
CUnkThreeTexts::~CUnkThreeTexts()
{
}

class CFixedRecordType : public CDaviRC {};

// A table of the game, which application_tables_making.cpp gives its type. CFixedTable and CFixedRecordType are the
// game's names (from its RTTI).
class CFixedTable {
public:
    void Unk0x0043fcd0(const CDaviRCPtr<CFixedRecordType>& p_type);

    char m_unk0x00[0x18];
    CDaviRCPtr<CFixedRecordType> m_type; // 0x18
};

// FUNCTION: KNIGHTRIDER 0x0043fcd0
void CFixedTable::Unk0x0043fcd0(const CDaviRCPtr<CFixedRecordType>& p_type)
{
    m_type = p_type;
}

struct CUnkDirection {
    float m_x;
    float m_y;
    float m_z;
    float m_w;
};

void Unk0x004d09a0(struct CUnkVector3& p_vector); // tiny_methods2.cpp

struct CUnkDirectionTable {
    char m_unk0x00[0xc4];
    CUnkDirection* m_rows; // 0xc4
};

class CUnkDirectionReader {
public:
    void Unk0x004d1920();

    int m_unk0x00;
    CUnkDirectionTable* m_table; // 0x04
    int m_index;                 // 0x08
    int m_unk0x0c[2];
    float m_x; // 0x14
    float m_y;
    float m_z;
};

// The direction of one row, made a unit vector.
// FUNCTION: KNIGHTRIDER 0x004d1920
void CUnkDirectionReader::Unk0x004d1920()
{
    CUnkDirection direction = m_table->m_rows[m_index + 0x75];
    m_x = direction.m_x;
    m_y = direction.m_y;
    m_z = direction.m_z;
    Unk0x004d09a0(*reinterpret_cast<CUnkVector3*>(&m_x));
}

class CUnkSwitched {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08(void* p_owner);

    bool m_on; // 0x04
};

struct CUnkSwitchedEntry {
    CUnkSwitched* m_switched;
    int m_unk0x04[2];
};

class CUnkSwitchOwner {
public:
    void Unk0x004ba820();

    char m_unk0x00[0x08];
    bool m_active; // 0x08
    char m_unk0x09[0x35 - 0x09];
    bool m_unk0x35;
    bool m_on; // 0x36
    char m_unk0x37[0x3c - 0x37];
    CUnkSwitchedEntry m_entries[2]; // 0x3c
};

// FUNCTION: KNIGHTRIDER 0x004ba820
void CUnkSwitchOwner::Unk0x004ba820()
{
    if (!m_active) {
        m_unk0x35 = false;
        m_on = false;
        for (int i = 0; i < 2; i++) {
            CUnkSwitched* switched = m_entries[i].m_switched;
            if (switched) {
                switched->m_on = false;
                switched->V08(0);
            }
        }
    }
    else {
        bool on = m_on;
        for (int i = 0; i < 2; i++) {
            CUnkSwitched* switched = m_entries[i].m_switched;
            if (switched) {
                switched->m_on = on;
                switched->V08(this);
            }
        }
    }
}

// A value that follows the speed, between two points of the line through them.
class CUnkSpeedCurve {
public:
    float Unk0x00430150(float p_from, float p_to, float p_low, float p_high) const;

    char m_unk0x00[0x240];
    float m_speed; // 0x240
    float m_top;   // 0x244
};

// FUNCTION: KNIGHTRIDER 0x00430150
float CUnkSpeedCurve::Unk0x00430150(float p_from, float p_to, float p_low, float p_high) const
{
    float speed = m_speed;
    float top = m_top;
    top /= 3.6f;
    float value = speed / top;
    if (value < p_from) {
        return p_low;
    }
    if (!(value > p_to)) {
        float slope = (p_high - p_low) / (p_to - p_from);
        p_high = slope * value + (p_low - slope * p_from);
    }
    return p_high;
}

class CUnkDeformedMesh {
public:
    char m_unk0x00[0x08];
    unsigned short m_count; // 0x08
    char m_unk0x0a[0x1c - 0x0a];
    void* m_vertices; // 0x1c
    unsigned short Count() const { return m_count; }
    char m_unk0x20[0x2e - 0x20];
    unsigned char m_flags; // 0x2e
};

struct CUnkDeformedPart {
    char m_unk0x00[0xe8];
    CUnkDeformedMesh* m_mesh; // 0xe8
};

struct CUnkDeformValue {
    int m_value;
};

class CUnkDeformer {
public:
    virtual void V00(), V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28(), V2c();
    virtual void V30(), V34(), V38(), V3c(), V40(), V44();
    virtual bool V48();
    virtual bool V4c(unsigned int p_count, void* p_vertices, CUnkDeformValue p_value);

    void Unk0x004ef920(int p_unk);

    char m_unk0x04[0xf0 - 4];
    CUnkDeformedPart** m_parts; // 0xf0
    int m_count;                // 0xf4
    int m_unk0xf8;
    CUnkDeformValue* m_forms; // 0xfc
};

// FUNCTION: KNIGHTRIDER 0x004ef920
void CUnkDeformer::Unk0x004ef920(int p_unk)
{
    int count;
    if (V48()) {
        count = m_count;
        for (int i = 0; i < count; i++) {
            CUnkDeformValue value = m_forms[i];
            CUnkDeformedPart* part = m_parts[i];
            if (V4c(part->m_mesh->Count(), part->m_mesh->m_vertices, value)) {
                part->m_mesh->m_flags |= 1;
            }
        }
    }
}

struct CUnkPrioritized {
    virtual void V00(), V04(), V08(), V0c(), V10();
    virtual void V14();

    int m_unk0x04;
    int m_priority; // 0x08
    char m_unk0x0c[0x58 - 0x0c];
    float m_time; // 0x58

    float Time() const { return m_time; }
};

class CUnkPriorityList {
public:
    void Unk0x004d79b0(int p_priority, float p_time);

    char m_unk0x00[0x1c];
    CUnkPrioritized** m_items; // 0x1c
    int m_count;               // 0x20
};

// Calls the best of the items that come before the given priority and time.
// FUNCTION: KNIGHTRIDER 0x004d79b0
void CUnkPriorityList::Unk0x004d79b0(int p_priority, float p_time)
{
    CUnkPrioritized* best = 0;
    for (int i = 0; i < m_count; i++) {
        CUnkPrioritized* item = m_items[i];
        if (!best) {
            if (item->m_priority < p_priority || (item->m_priority == p_priority && item->m_time > p_time)) {
                best = item;
            }
        }
        else if (item->m_priority < best->m_priority ||
                 (item->m_priority == best->m_priority && item->Time() > best->Time())) {
            best = item;
        }
    }
    if (best) {
        best->V14();
    }
}

// Counted without the -1 on its release, four references at once.
class CUnkFourCounted {
public:
    virtual ~CUnkFourCounted();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkFourRef {
    ~CUnkFourRef()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkFourCounted* m_object;
};

class CUnk0x0048aff0 {
public:
    ~CUnk0x0048aff0();

    CUnkFourRef m_unk0x00;
    CUnkFourRef m_unk0x04;
    CUnkFourRef m_unk0x08;
    CUnkFourRef m_unk0x0c;
};

// FUNCTION: KNIGHTRIDER 0x0048aff0
CUnk0x0048aff0::~CUnk0x0048aff0()
{
}

struct CUnkShownValue {
    char m_unk0x00[0x50];
    float m_value; // 0x50
};

class CUnkShownCounter {
public:
    virtual void V00(), V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28();
    virtual void V2c(int p_unk, const DaviString& p_text);

    void Unk0x005295d0(int p_unk);

    char m_unk0x04[0x34 - 4];
    CUnkShownValue* m_source; // 0x34
    char m_unk0x38[0x108 - 0x38];
    CUnkShownList* m_listener;  // 0x108
    char m_unk0x10c[0x114 - 0x10c];
    float m_start;  // 0x114
    float m_value;  // 0x118
    bool m_started; // 0x11c
    bool m_clear;   // 0x11d
};

// FUNCTION: KNIGHTRIDER 0x005295d0
void CUnkShownCounter::Unk0x005295d0(int p_unk)
{
    float value = m_source->m_value;
    m_value = value;
    if (!m_started) {
        m_start = value;
    }
    m_started = true;
    if (m_clear) {
        V2c(0, DaviString(""));
    }
    if (m_listener) {
        m_listener->Unk0x0052d000();
    }
}

class CUnk0x00485c40Owner;
struct CUnkOwner;
void Unk0x0041de40(CUnkOwner* p_owner); // leaf_methods_elements.cpp

class CUnkToldElement {
public:
    virtual void V00(), V04();
    virtual void V08(CUnkOwner* p_owner);
};

struct CUnkToldSlot {
    CUnkToldElement* m_element;
    int m_unk0x04;
};

class CUnkTeller {
public:
    virtual void V00(), V04(), V08();
    virtual void V0c(CUnkOwner* p_owner);

    void Unk0x0041dec0(CUnkOwner* p_owner);

    char m_unk0x04[0x0c - 4];
    CUnkToldSlot* m_slots; // 0x0c
    int m_count;           // 0x10
};

// FUNCTION: KNIGHTRIDER 0x0041dec0
void CUnkTeller::Unk0x0041dec0(CUnkOwner* p_owner)
{
    Unk0x0041de40(p_owner);
    for (int i = 0; i < m_count; i++) {
        m_slots[i].m_element->V08(p_owner);
    }
    V0c(p_owner);
}

class CDaviGameObject;

class CUnk0x00422840 {
public:
    int Unk0x00422840(void* p_item, int p_current);
};

class CUnkTrafficQuestion {
public:
    bool Unk0x00422880(CDaviGameObject* p_object);
};

class CUnk0x0050a790 {
public:
    void Unk0x0050a790(bool p_on);
};

class CUnkOfferedVehicle {
public:
    void Unk0x004228b0(void* p_item);

    char m_unk0x00[0x3b0];
    bool m_busy; // 0x3b0
};

// FUNCTION: KNIGHTRIDER 0x004228b0
void CUnkOfferedVehicle::Unk0x004228b0(void* p_item)
{
    int chosen = reinterpret_cast<CUnk0x00422840*>(this)->Unk0x00422840(p_item, reinterpret_cast<int>(this));
    if (reinterpret_cast<CUnkTrafficQuestion*>(this)->Unk0x00422880(reinterpret_cast<CDaviGameObject*>(chosen)) &&
        !m_busy) {
        reinterpret_cast<CUnk0x0050a790*>(this)->Unk0x0050a790(false);
    }
    reinterpret_cast<CPlayerVehicle*>(this)->Unk0x00509950(reinterpret_cast<int>(p_item));
    reinterpret_cast<CUnk0x0050a790*>(this)->Unk0x0050a790(true);
}

class CUnkForwardedTo {
public:
    virtual void V00(), V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28(), V2c();
    virtual void V30(), V34();
    virtual void V38(void* p_from, const DaviString& p_text);
};

class CUnkFormSound {
public:
    void Unk0x004d3680(bool p_unk);
};

struct CUnkForwardSlot {
    char m_unk0x00[0x08];
    CUnkForwardedTo* m_target; // 0x08

    CUnkForwardedTo* Target() const { return m_target; }
};

// The pointer read in two steps, as the two tests of the original need.
struct CUnkForwardRef {
    CUnkForwardSlot* m_proxy;

    CUnkForwardedTo* Object() const { return m_proxy->m_target; }
    CUnkForwardedTo* Get() const { return !m_proxy ? 0 : Object(); }
};

struct CUnkForwardBank {
    char m_unk0x00[0x1c];
    CheckedList<CUnkFormSound*> m_sounds; // 0x1c
    char m_unk0x24[0x38 - 0x24];
    bool m_on; // 0x38
};

class CDaviGameObject {
public:
    void Unk0x004b7570(void* p_from, const DaviString& p_text); // scene_children.cpp
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4;

class CUnkForwarder {
public:
    void Unk0x00529550(void* p_from, const DaviString& p_text);

    char m_unk0x00[0xf0];
    int m_sound; // 0xf0
    CUnkForwardRef m_first; // 0xf4
    char m_unk0xf8[0x100 - 0xf8];
    CUnkForwardRef m_second; // 0x100
};

// FUNCTION: KNIGHTRIDER 0x00529550
void CUnkForwarder::Unk0x00529550(void* p_from, const DaviString& p_text)
{
    if (m_first.Get()) {
        m_first.Object()->V38(p_from, p_text);
    }
    if (m_second.Get()) {
        m_second.Object()->V38(p_from, p_text);
    }
    CUnkForwardBank* bank = reinterpret_cast<CUnkForwardBank*>(g_unk0x0065b5f4);
    if (bank->m_on && m_sound != -1) {
        bank->m_sounds[m_sound]->Unk0x004d3680(0);
    }
    reinterpret_cast<CDaviGameObject*>(this)->Unk0x004b7570(p_from, p_text);
}

// A node of a list, from the game's pool.
struct CUnkPooledNode {
    CUnkFourRef m_value;    // 0x00
    CUnkPooledNode* m_next; // 0x04

    void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); }
};

class CUnkPooledChain {
public:
    void Unk0x004a6a90();

    CUnkFourCounted* m_head; // 0x00
    CUnkPooledNode* m_nodes; // 0x04
};

// FUNCTION: KNIGHTRIDER 0x004a6a90
void CUnkPooledChain::Unk0x004a6a90()
{
    while (m_nodes) {
        CUnkPooledNode* next = m_nodes->m_next;
        delete m_nodes;
        m_nodes = next;
    }
    if (m_head) {
        m_head->Release();
    }
    m_head = 0;
}

// The same with its step.
struct CUnkSteppedCountdown : public CUnkCountdown {
    // Gives false when the time is up. A time to run of -1 never ends.
    __forceinline bool Step(float p_now)
    {
        bool running = true;
        if (m_length != g_unk0x00613b5c) {
            if (m_end == g_unk0x00613b5c) {
                m_end = p_now + m_length;
                m_left = 1.0f;
            }
            else if (p_now > m_end) {
                m_left = 0.0f;
                running = false;
            }
            else if (m_length > 0.0f) {
                m_left = (m_end - p_now) / m_length;
            }
            else {
                m_left = 0.0f;
            }
        }
        m_running = running;
        return running;
    }
};

struct CUnkFadeTarget {
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58();
    virtual void Unk0x5c();
    virtual void Unk0x60(float p_time, int p_unk); // vtable+0x60
};

class CUnkTreeNode {
public:
    void Unk0x004b7a60(); // leaf_methods_ten.cpp
};

class CUnkBlinking {
public:
    void Unk0x00529f10();

    char m_unk0x00[0xc1];
    bool m_unk0xc1; // 0xc1
    char m_unk0xc2[0xe0 - 0xc2];
    float m_first;  // 0xe0
    float m_second; // 0xe4
    char m_unk0xe8[0x11e - 0xe8];
    bool m_enabled; // 0x11e
    char m_unk0x11f[0x124 - 0x11f];
    CUnkSteppedCountdown m_countdown; // 0x124
    int m_phase;               // 0x134
};

// FUNCTION: KNIGHTRIDER 0x00529f10
void CUnkBlinking::Unk0x00529f10()
{
    if (m_enabled && !m_phase && !m_unk0xc1) {
        float time = m_first;
        if (time > 0.0f) {
            m_countdown.Start(time);
            m_phase = 1;
            return;
        }
        time = m_second;
        if (time > 0.0f) {
            m_countdown.Start(time);
            m_phase = 2;
            return;
        }
        reinterpret_cast<CUnkTreeNode*>(this)->Unk0x004b7a60();
    }
}

// Goes through the phases of the effect: in, full, out and gone. It gives the time to the node at 0x98 when asked to.
// FUNCTION: KNIGHTRIDER 0x004ea5d0
void CEffectAnimationController::Unk0x004ea5d0(float p_time, float p_now, unsigned char p_show)
{
    if (m_phase != c_phaseGone) {
        if (m_phase == c_phaseIn) {
            if (!static_cast<CUnkSteppedCountdown&>(m_countdown).Step(p_now)) {
                m_phase = c_phaseFull;
                m_fullTime = 0.0f;
                m_countdown.Start(g_unk0x00613b5c);
            }
        }
        else if (m_phase == c_phaseOut) {
            if (!static_cast<CUnkSteppedCountdown&>(m_countdown).Step(p_now)) {
                m_countdown.Start(g_unk0x00613b5c);
                m_phase = c_phaseGone;
                reinterpret_cast<CEffect*>(this)->Unk0x004e9050(false, false);
            }
        }
        if (p_show) {
            (*reinterpret_cast<CUnkFadeTarget**>(reinterpret_cast<char*>(this) + 0x98))->Unk0x60(p_time, 1);
        }
    }
}

// Starts the last phase. In the first one the stop delay is multiplied by the share of that phase that has passed.
// FUNCTION: KNIGHTRIDER 0x004ea450
void CEffectAnimationController::Unk0x004ea450()
{
    float time = m_stopDelay;
    if (time > 0.0f) {
        if (m_phase == c_phaseIn) {
            float left = m_countdown.m_left;
            left = 1.0f - left;
            time *= left;
        }
        if (time > 0.0f) {
            m_phase = c_phaseOut;
            m_countdown.Start(time);
            return;
        }
    }
    m_phase = c_phaseGone;
    m_countdown.Start(g_unk0x00613b5c);
    reinterpret_cast<CEffect*>(this)->Unk0x004e9050(false, false);
}

// A range with what to do outside it.
struct CUnkLimit {
    float m_low;
    float m_high;
    int m_mode;

    float Apply(float p_value) const
    {
        int side;
        if (p_value < m_low) {
            side = -1;
        }
        else if (p_value > m_high) {
            side = 1;
        }
        else {
            return p_value;
        }
        switch (m_mode) {
        case 0:
            p_value = 0.0f;
            break;
        case 1:
            p_value = side == -1 ? m_low : m_high;
            break;
        default:
            p_value = 0.0f;
            break;
        }
        return p_value;
    }
};

class CUnkFormula {
public:
    virtual float V00(float p_value);

    float Unk0x004ded10(float p_value);

    CUnkLimit m_input;  // 0x04
    CUnkLimit m_output; // 0x10
};

// FUNCTION: KNIGHTRIDER 0x004ded10
float CUnkFormula::Unk0x004ded10(float p_value)
{
    return m_output.Apply(V00(m_input.Apply(p_value)));
}

// menu_control_field.h has the base and its vtable annotation.
class CDaviMenuObject : public CDaviRC {
public:
    virtual void* Unk0x00490a70();
};

// VTABLE: KNIGHTRIDER 0x00610fc4
class CDaviMenuAnimation : public CDaviMenuObject {
public:
    CDaviMenuAnimation(const DaviString& p_name, int p_first, int p_last, float p_duration);
    virtual ~CDaviMenuAnimation();

    DaviString m_name; // 0x08
    bool m_forward;  // 0x0c
    bool m_unk0x0d;  // 0x0d
    int m_first;     // 0x10
    int m_last;      // 0x14
    float m_speed;   // 0x18
    float m_duration; // 0x1c
    int m_unk0x20;
    float m_start; // 0x24
    float m_end;   // 0x28
};

// FUNCTION: KNIGHTRIDER 0x00490f80
CDaviMenuAnimation::CDaviMenuAnimation(const DaviString& p_name, int p_first, int p_last, float p_duration)
    : m_name(p_name), m_unk0x0d(false), m_first(p_first), m_last(p_last), m_speed(1.0f),
      m_duration(p_duration), m_unk0x20(0)
{
    m_start = p_first * (1.0f / 30.0f);
    m_end = p_last * (1.0f / 30.0f);
    m_forward = m_start <= m_end;
    if (p_duration != 0.0f) {
        int frames = abs(p_first - p_last);
        if (frames > 0) {
            m_speed = frames / (p_duration * 30.0f);
        }
    }
}

// A player that keeps the object it was given and the one before it.
class CUnkPlayedObject : public CDaviRC {};

class CUnkObjectPlayer {
public:
    virtual void V00(), V04(), V08(), V0c(), V10();
    virtual bool V14(CDaviRCPtr<CUnkPlayedObject> p_object);

    void Unk0x004a90c0(CDaviRCPtr<CUnkPlayedObject> p_object);

    char m_unk0x04[0x2c - 4];
    CDaviRCPtr<CUnkPlayedObject> m_previous; // 0x2c
    CDaviRCPtr<CUnkPlayedObject> m_current;  // 0x30
};

// FUNCTION: KNIGHTRIDER 0x004a90c0
void CUnkObjectPlayer::Unk0x004a90c0(CDaviRCPtr<CUnkPlayedObject> p_object)
{
    if (V14(p_object)) {
        m_previous = m_current;
        m_current = p_object;
    }
}

// The range of a DirectInput object, as DIPROPRANGE lays it out.
struct CUnkAxisRange {
    CUnkPropertyHeader m_header;
    long m_min;
    long m_max;
};

class CUnkAxisOwner {
public:
    void Unk0x004c7cb0(int p_object, long* p_min, long* p_max);

    CUnkAxisDevice* Device() { return reinterpret_cast<CUnkAxisDevice*>(reinterpret_cast<CUnk0x004c62a0*>(this)->Unk0x004c62a0()); }
};

#pragma auto_inline(off)
// Asks for the range of an axis; an axis that will not say gets -1000 to 1000.
// FUNCTION: KNIGHTRIDER 0x004c7cb0
void CUnkAxisOwner::Unk0x004c7cb0(int p_object, long* p_min, long* p_max)
{
    CUnkAxisRange range;
    range.m_header.m_size = sizeof(CUnkAxisRange);
    range.m_header.m_headerSize = sizeof(range.m_header);
    range.m_header.m_object = p_object;
    range.m_header.m_how = 1;
    if (Device()->GetProperty(4, &range.m_header)) {
        range.m_header.m_size = sizeof(CUnkAxisRange);
        range.m_header.m_headerSize = sizeof(range.m_header);
        range.m_header.m_object = p_object;
        range.m_header.m_how = 1;
        range.m_min = -1000;
        range.m_max = 1000;
        Device()->SetProperty(4, &range.m_header);
    }
    *p_min = range.m_min;
    *p_max = range.m_max;
}

// What the two functions below belong to is not known.
struct CUnkDeviceRecord {
    int First() const { return m_first; }
    int Second() const { return m_second; }

    char m_unk0x00[8];
    int m_value;    // 0x08
    int m_first;    // 0x0c
    int m_second;   // 0x10
};

class CUnkRecordDevice {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual bool V10(int* p_value, int p_first, int p_second);

    int State() const { return m_state; }

    int m_unk0x04;
    int m_state; // 0x08
};

class CUnk0x00533850 {
public:
    void Unk0x00533bc0();
    void Unk0x00533c80();
};

class CUnk0x00532ff0 {
public:
    void Unk0x00533d40();
    void Unk0x00533dc0();
};

class CUnkRecordSender {
public:
    void Unk0x005331e0();

    CUnk0x00533850* Forms() { return reinterpret_cast<CUnk0x00533850*>(this); }
    CUnk0x00532ff0* Cards() { return reinterpret_cast<CUnk0x00532ff0*>(this); }

    char m_unk0x00[0x30];
    CUnkDeviceRecord* m_record; // 0x30
    int m_unk0x34;
    CUnkRecordDevice* m_device; // 0x38
    char m_unk0x3c[8];
    bool m_second; // 0x44
};

// Does not match yet: the original loads the state of the device into a register before it compares it with -8 (0x0053320a).
// FUNCTION: KNIGHTRIDER 0x005331e0
void CUnkRecordSender::Unk0x005331e0()
{
    if (m_second) {
        if (!m_device->V10(&m_record->m_value, m_record->First(), m_record->Second()) && m_device->State() == -8) {
            Forms()->Unk0x00533c80();
        }
        else {
            Forms()->Unk0x00533bc0();
        }
    }
    else {
        if (!m_device->V10(&m_record->m_value, m_record->First(), m_record->Second())) {
            Cards()->Unk0x00533d40();
        }
        else {
            Cards()->Unk0x00533dc0();
        }
    }
}

struct CUnkTickEvent {
    char m_unk0x00[0x2c];
    bool m_paused; // 0x2c
    char m_unk0x2d[3];
    struct CUnkTickedObject* m_object; // 0x30
};

struct CUnkTickSource {
    float Value() const { return m_value; }

    char m_unk0x00[0x50];
    float m_value; // 0x50
};

struct CUnkTickedObject {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual bool V3c();

    char m_unk0x04[0x34 - 4];
    CUnkTickSource* m_source; // 0x34
    char m_unk0x38[0x110 - 0x38];
    float m_value; // 0x110
    char m_unk0x114[0x11c - 0x114];
    bool m_unk0x11c; // 0x11c
};

class CAppGameObjectDedicated {
public:
    void Unk0x004b7b40(bool p_value); // small_defaults.cpp
};

// FUNCTION: KNIGHTRIDER 0x005290f0
void Unk0x005290f0(int p_unk, CUnkTickEvent* p_event)
{
    CUnkTickedObject* object = p_event->m_object;
    if (p_event->m_paused) {
        object->m_value = object->m_source->Value();
    }
    else {
        object->m_value = -1.0f;
    }
    if (object->m_unk0x11c && !p_event->m_paused) {
        reinterpret_cast<CUnkBlinking*>(object)->Unk0x00529f10();
    }
    reinterpret_cast<CAppGameObjectDedicated*>(object)->Unk0x004b7b40(object->V3c());
}

#pragma auto_inline(on)

// What DIDEVCAPS says about an input device.
struct CUnkDeviceCaps {
    unsigned long m_size;
    unsigned long m_flags;
    unsigned long m_type;
    unsigned long m_axes;
    unsigned long m_buttons;
    unsigned long m_povs;
    unsigned long m_unk0x18[5];
};

class CUnkDeviceSetup {
public:
    void Unk0x004c7d70();

    CUnkAxisOwner* Axes() { return reinterpret_cast<CUnkAxisOwner*>(this); }

    char m_unk0x00[0x50];
    CUnkDeviceCaps m_caps; // 0x50
    char m_unk0x7c[0xd8 - 0x7c];
    long m_xMin; // 0xd8
    long m_xMax; // 0xdc
    long m_yMin; // 0xe0
    long m_yMax; // 0xe4
    char m_unk0xe8[0xfc - 0xe8];
    unsigned long m_buttonCount; // 0xfc
    unsigned long m_deviceType;  // 0x100
};

// FUNCTION: KNIGHTRIDER 0x004c7d70
void CUnkDeviceSetup::Unk0x004c7d70()
{
    CUnkDeviceCaps caps = m_caps;
    if (caps.m_axes > 0) {
        Axes()->Unk0x004c7cb0(0, &m_xMin, &m_xMax);
    }
    if (caps.m_axes > 1) {
        Axes()->Unk0x004c7cb0(4, &m_yMin, &m_yMax);
    }
    m_buttonCount = caps.m_buttons;
    m_deviceType = caps.m_type;
}

struct CUnkSpeedCar {
    float Speed() const { return m_speed; }
    float TopSpeed() const { return m_top / 3.6f; } // from km/h to m/s
    float Ratio() const { return Speed() / TopSpeed(); }

    char m_unk0x00[0x240];
    float m_speed; // 0x240: in m/s, as in human_vehicle_driver.h
    float m_top;   // 0x244: in km/h
};

struct CUnkSpeedTrain {
    char m_unk0x00[8];
    CUnkSpeedCar* m_car; // 0x08
};

struct CUnkSpeedBox {
    char m_unk0x00[0x28];
    CUnkSpeedTrain* m_train; // 0x28
};

// The path to the car is that of automatic_gearbox.cpp. The name of the class is older than what is known of it here.
// A value that falls off between two parts of the range of the speed.
class CUnkRevCurve {
public:
    float Unk0x0042ab00() const;

    char m_unk0x00[8];
    CUnkSpeedBox* m_box; // 0x08
    char m_unk0x0c[0x20 - 0x0c];
    float m_low;   // 0x20
    float m_high;  // 0x24
    float m_from;  // 0x28
    float m_until; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x0042ab00
float CUnkRevCurve::Unk0x0042ab00() const
{
    CUnkSpeedCar* car = m_box->m_train->m_car;
    float ratio = car->Ratio();
    if (ratio < m_from) {
        return m_low;
    }
    if (ratio > m_until) {
        return m_high;
    }
    float t = (ratio - m_from) / (float)fabs(m_until - m_from);
    float low = m_low;
    return low - (float)fabs(low - m_high) * t;
}

// The goal made from three values. The names are ours.
// The class between the goal and the goal it makes is ours: it has its own table.
// VTABLE: KNIGHTRIDER 0x00615cfc
class CUnkDriverGoalBase : public CAIGoal {
public:
    CUnkDriverGoalBase(int p_first, int p_third) : CAIGoal(reinterpret_cast<void*>(p_first)), m_unk0x0c(p_third) {}
    virtual ~CUnkDriverGoalBase();

    int m_unk0x0c;
};

class CUnkDriverSetup {
public:
    void Unk0x00523a60(); // driver_settings.cpp
};

// VTABLE: KNIGHTRIDER 0x00615cc4
class CUnkDriverGoal : public CUnkDriverGoalBase {
public:
    CUnkDriverGoal(int p_first, int p_second, int p_third);
    virtual ~CUnkDriverGoal();

    float m_unk0x10;
    float m_unk0x14;
    float m_unk0x18;
    float m_unk0x1c;
    float m_unk0x20;
    float m_unk0x24;
    bool m_unk0x28;
    CUnkPreset<bool> m_unk0x29;
    bool m_unk0x2a;
    char m_unk0x2b[0x40 - 0x2b];
    int m_unk0x40;
    int m_unk0x44;
    int m_unk0x48;
    int m_unk0x4c;
    bool m_unk0x50;
    CUnkCountdown m_first;  // 0x54
    CUnkCountdown m_second; // 0x64
    int m_unk0x74;
    int m_unk0x78;
    CUnkPreset<int> m_unk0x7c;
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x00523990
CUnkDriverGoal::CUnkDriverGoal(int p_first, int p_second, int p_third)
    : CUnkDriverGoalBase(p_first, p_third), m_unk0x10(0.35f), m_unk0x14(0.7f), m_unk0x18(50.0f), m_unk0x1c(20.0f),
      m_unk0x20(100.0f), m_unk0x24(2.0f), m_unk0x28(false), m_unk0x29(true), m_unk0x2a(true), m_unk0x40(p_second),
      m_unk0x44(0), m_unk0x48(0), m_unk0x4c(0), m_unk0x50(false), m_first(g_unk0x00613b5c),
      m_second(g_unk0x00613b5c), m_unk0x74(0), m_unk0x78(0), m_unk0x7c(0)
{
    reinterpret_cast<CUnkDriverSetup*>(this)->Unk0x00523a60();
}

// FUNCTION: KNIGHTRIDER 0x00523f60
CUnkDriverGoal* Unk0x00523f60(int p_first, int p_second, int p_third)
{
    return new CUnkDriverGoal(p_first, p_second, p_third);
}

// What a vehicle shows after its physics have moved it: the wheels, the light, the skid marks, the lamps, the driver, the
// effect of the hull, the animated parts, the shadow and the ground under two of the wheels. Most parts have their own time,
// so that they can be done less often. CVehicleUpdateState, CGraphicalDriver and CVehicleEffect are the game's names (from
// its RTTI), the others are ours.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_rc.h"
#include "davi_rc_ptr.h"

int Unk0x00484500(); // trivial_methods.cpp: the application

struct CUnkThree {
    CUnkThree(float p_a, float p_b, float p_c); // tiny_methods.cpp

    float m_a; // 0x00
    float m_b; // 0x04
    float m_c; // 0x08
};

struct CUnkGroundPoint {
    float m_x;
    float m_y;
    float m_z;
};

struct CUnkGroundHit {
    CUnkGroundHit() : m_x(0.0f), m_y(0.0f), m_z(0.0f), m_w(0.0f) {}

    float m_x;
    float m_y;
    float m_z;
    float m_w;
};

// What the level asks about its ground. CUnkLevelPlayer of level_object_adding.cpp is the same object.
class CUnkGround {
public:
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
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void Find(const CUnkGroundPoint& p_from, CUnkGroundHit& p_hit, unsigned char& p_kind, CUnkGroundPoint& p_point,
        int p_place); // vtable+0x4c
};

struct CUnkUpdateLevel {
    char m_unk0x00[0x64];
    CUnkGround* m_ground; // 0x64
};

static inline float AsFloat(int p_value)
{
    return reinterpret_cast<float&>(p_value);
}

// The moment that is shown.
struct CUnkDriverStep : public CUnkThree {
    CUnkDriverStep(float p_time, float p_delta, CUnkUpdateLevel* p_level)
        : CUnkThree(p_time, p_delta, AsFloat(Unk0x00484500())), m_level(p_level), m_unk0x10(0)
    {
    }

    CUnkUpdateLevel* m_level; // 0x0c
    int m_unk0x10;
};

struct CUnkDrivenVehicle;

class CGraphicalDriver : public CDaviRC {
public:
    void Unk0x00516f00(const CUnkDriverStep* p_step, CUnkDrivenVehicle* p_vehicle); // vehicle_steering_driver.cpp
};

class CUnkShownPair {
public:
    void Unk0x00517190(void* p_unk0, void* p_unk1, void* p_to, bool p_moved); // shown_pair.cpp: the same object
};

// The animated parts: the CAnimatableVehiclePartManager that 0x00504a30 makes (vehicle_part_animations.cpp).
class CUnkTimedList {
public:
    virtual ~CUnkTimedList();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }
    void Unk0x00517720(const float* p_time, int p_unused); // leaf_methods_three.cpp

    int m_refs; // 0x04
};

class CUnk0x004ffb60 {
public:
    bool Unk0x004ffb60(); // leaf_methods_searches.cpp
};

struct CUnkPartFrame;
class CUnkPartRow {
public:
    void Unk0x00506830(CUnkPartFrame* p_frame, int p_unk); // rotation_results.cpp: places the wheels
};

struct CUnkFollowState;
struct CUnkDrawContext;
class CUnkPassForwarder {
public:
    void Unk0x00506990(
        const CUnkFollowState* p_state, bool p_on, CUnkDrawContext* p_context); // leaf_methods_three.cpp: the light
};

struct CUnkPadState;
class CUnk0x00506070 {
public:
    void Unk0x00506070(void* p_unused, const CUnkPadState* p_state); // leaf_methods_timing.cpp
};

class CUnkLampedVehicle {
public:
    void Unk0x00506100(); // vehicle_lamp_switching.cpp
};

class CUnkStepPart {
public:
    void Unk0x005068b0(int p_kind, bool p_unk, int p_value); // state_steps_and_releases.cpp
};

class CUnk0x00506a20 {
public:
    void Unk0x00506a20(int p_unk); // small_families.cpp, as all of these
    void Unk0x00506a40(char p_value, int p_index);
    void Unk0x00506a70(int p_unk);
    void Unk0x00506a90(char p_value, int p_index);
    void Unk0x00506ac0(int p_unk);
    void Unk0x00506ae0(char p_value, int p_index);
    void Unk0x00506b10(int p_unk);
    void Unk0x00506b30(char p_value, int p_index);
};

struct CUnkShownWheel {
    char m_unk0x00[0x84];
    CUnkGroundPoint m_place; // 0x84
};

struct CUnkWheelEntry {
    CUnkShownWheel* m_wheel; // 0x00
    int m_number;            // 0x04
    char m_unk0x08[0x60 - 0x08];
};

// What is shown of the vehicle. The functions above all take this object.
struct CUnkUpdateGraphics {
    // Found by trying: the original has the rest of counting up and down again (0x0051590f), which takes this copy.
    CDaviRCPtr<CGraphicalDriver> Driver() const { return m_driver; }

    char m_unk0x000[0x100];
    CUnkWheelEntry* m_wheels; // 0x100
    int m_wheelCount;         // 0x104
    char m_unk0x108[0x1f0 - 0x108];
    int m_skidPair[8]; // 0x1f0
    bool m_unk0x210;
    char m_unk0x211[0x26c - 0x211];
    CDaviRCPtr<CGraphicalDriver> m_driver; // 0x26c
    CDaviRCPtr<CUnkTimedList> m_parts;     // 0x270
};

struct CUnkPairOfValues;
struct CUnkSkidSource;
struct CUnkSkiddingVehicle;

// The constructor is in leaf_methods_searches.cpp. leaf_methods_three.cpp and vehicle_step.cpp call this class
// CUnkEngineEffects.
class CVehicleEffect : public CDaviRC {
public:
    int Unk0x0050e270(CUnkSkidSource* p_step, CUnkSkiddingVehicle* p_vehicle, int p_mode,
        CUnkPairOfValues* p_pair); // vehicle_wheel_skidding.cpp

    bool m_unk0x08;
};

// The effect of the hull: CONFIRMED, for 0x0050f960 keeps in the vehicle what 0x0050e380 makes, with the vtable of
// CVehicleEffectHull (0x0061521c). LIKELY it shows the bonus repair: 0x0050e4a0 loads "e_bonus_repair.tga" for it.
class CUnkStateReader {
public:
    void Unk0x0050ea20(int p_unk0, int p_unk1); // small_passers.cpp: the first is not used
};

class CUnkUpdateNode {
public:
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
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5c();
    virtual void Update(float p_time, bool p_unk); // vtable+0x60
};

// The vehicle: CVehicle of object_factories3.cpp.
struct CUnkUpdateVehicle {
    // Found by trying: with this call the registers are those of the original.
    CVehicleEffect* Effects() const { return m_effects; }
    CUnkUpdateNode* Node() const { return m_hasNode ? m_node : 0; }

    char m_unk0x000[0x34];
    CUnkUpdateLevel* m_level; // 0x34
    char m_unk0x038[0x40 - 0x38];
    int m_place; // 0x40
    char m_unk0x044[0x94 - 0x44];
    bool m_hasNode;         // 0x94
    CUnkUpdateNode* m_node; // 0x98
    char m_unk0x09c[0xd0 - 0x9c];
    CUnkUpdateGraphics* m_graphics; // 0xd0
    char m_controls[0xf8 - 0xd4];   // 0xd4
    char m_frame[0x27c - 0xf8];     // 0xf8
    CVehicleEffect* m_effects;      // 0x27c
    int m_unk0x280;
    CUnkStateReader* m_hullEffect; // 0x284
};

class CUnk0x00502af0 {
public:
    CUnk0x00502af0(); // leaf_methods_three.cpp

    bool m_recalcNormals; // 0x00
    bool m_lights;        // 0x01
    char m_unk0x02[0x0b - 0x02];
    bool m_ground; // 0x0b
    char m_unk0x0c[0x1c - 0x0c];
};

extern CUnk0x00502af0* g_unk0x0065bcc8; // twin_copies.cpp

static inline CUnk0x00502af0* Options()
{
    if (!g_unk0x0065bcc8) {
        g_unk0x0065bcc8 = new CUnk0x00502af0;
    }
    return g_unk0x0065bcc8;
}

// From which level of detail each thing is done: the settings of UpdateStateSettings.ini. The names come from the keys that
// 0x005162c0 reads (detail_settings.cpp). In the RTTI the class is CVehicleUpdateStateSettings.
struct CUnkDetailSettings {
    // Found by trying: with calls for both sides of this one comparison the registers are those of the original.
    int SkidMarkExisting() const { return m_skidMarkExisting; }

    char m_unk0x00[0x28];
    int m_lighting;         // 0x28
    int m_skidMarkNew;      // 0x2c
    int m_skidMarkExisting; // 0x30
    int m_shadow;           // 0x34
    int m_effects;          // 0x38
    int m_driver;           // 0x3c
    int m_updateLights;     // 0x40
    int m_updateWheels;     // 0x44
    int m_updateDriver;     // 0x48
};

class CUnkStatics0x005161f0 {
public:
    static CDaviRCPtr<CDaviRC> s_unk0x0065bc80; // static_pointers_5161f0.cpp
};

static inline const CUnkDetailSettings* Levels()
{
    return *reinterpret_cast<CUnkDetailSettings**>(&CUnkStatics0x005161f0::s_unk0x0065bc80);
}

class CUnkStepped {
public:
    bool Unk0x00515500(void* p_object); // state_steps_and_releases.cpp
};

// Each state below is 1 when the level of detail has reached that of the setting named with it, and otherwise 0. The
// function that sets it is named too.
class CVehicleUpdateState {
public:
    bool Unk0x00515710(void* p_unused, void* p_to);

    // Found by trying: where a time is kept, the original copies it as a number, which takes this call.
    float Time() const { return m_time; }
    int Detail() const { return m_detail; }

    char m_unk0x00[0x20];
    int m_detail;  // 0x20
    float m_time;  // 0x24
    float m_delta; // 0x28
    char m_unk0x2c[0x38 - 0x2c];
    CUnkUpdateVehicle* m_vehicle; // 0x38
    int m_effectState;  // 0x3c: "Effects" (0x00515680)
    int m_shadowState;  // 0x40: "Shadow" (0x00515640)
    float m_shadowTime; // 0x44
    int m_skidState;    // 0x48: "SkidMarkNew" (0x005155e0)
    float m_skidTime;   // 0x4c
    int m_skidCount;    // 0x50
    int m_lampState;    // 0x54: "UpdateLights" (0x00515610)
    float m_lampTime;   // 0x58
    int m_lightState;   // 0x5c: "Lighting" (0x005154d0)
    float m_lightTime;  // 0x60
    void* m_shadow;     // 0x64: the node "shadowquad" (0x00515500)
    float m_wheelTime;  // 0x68
    float m_unk0x6c;    // 0x6c: kept, but nothing here depends on it
};

static inline bool IsFar(const CUnkGroundPoint& p_from, const CUnkGroundPoint& p_to)
{
    float x = p_to.m_x - p_from.m_x;
    float y = p_to.m_y - p_from.m_y;
    float z = p_to.m_z - p_from.m_z;
    return x * x + y * y + z * z > 40000.0f;
}

// Slot 1 of the vtable of CVehicleUpdateState (0x00615364). The states say which parts are due, the times when each was last
// done; -1 is never. Step by step: the wheels, the light, the skid marks (which go on without being due as long as there are
// any), the lamps, the driver and his steering, the effect of the hull, the animated parts, the shadow and the effects of the
// ground under the wheels 2 and 3. That the light, the marks, the lamps, the wheels, the driver and the shadow are what these
// steps do is STRONGLY SUPPORTED by the settings that switch them (0x005162c0). That the wheels 2 and 3 are the rear ones is
// LIKELY, as in down_force_steering.cpp. A ground point more than 200 away counts as kind 0. Always gives true.
// FUNCTION: KNIGHTRIDER 0x00515710
bool CVehicleUpdateState::Unk0x00515710(void* p_unused, void* p_to)
{
    CUnkUpdateGraphics* graphics = m_vehicle->m_graphics;
    CUnkDriverStep step(m_time, m_delta, m_vehicle->m_level);
    if (reinterpret_cast<CUnk0x004ffb60*>(graphics)->Unk0x004ffb60()) {
        m_vehicle->Node()->Update(-1.0f, true);
    }
    if (m_detail >= Levels()->m_updateWheels && m_time != m_wheelTime) {
        reinterpret_cast<CUnkPartRow*>(graphics)->Unk0x00506830(
            reinterpret_cast<CUnkPartFrame*>(m_vehicle->m_frame), reinterpret_cast<int>(&step));
        m_wheelTime = Time();
    }
    if (m_time != m_unk0x6c) {
        m_unk0x6c = Time();
    }
    if ((m_lightState == 1 && m_time != m_lightTime) || m_lightTime == -1.0f) {
        reinterpret_cast<CUnkPassForwarder*>(graphics)->Unk0x00506990(
            reinterpret_cast<CUnkFollowState*>(m_vehicle->m_place), true, reinterpret_cast<CUnkDrawContext*>(&step));
        m_lightTime = Time();
    }
    if (m_skidState == 1 && m_time != m_skidTime) {
        m_skidCount = m_vehicle->Effects()->Unk0x0050e270(reinterpret_cast<CUnkSkidSource*>(&step),
            reinterpret_cast<CUnkSkiddingVehicle*>(m_vehicle), 2,
            reinterpret_cast<CUnkPairOfValues*>(graphics->m_skidPair));
        m_skidTime = Time();
    }
    else if (m_skidCount > 0) {
        m_skidCount = m_vehicle->Effects()->Unk0x0050e270(reinterpret_cast<CUnkSkidSource*>(&step),
            reinterpret_cast<CUnkSkiddingVehicle*>(m_vehicle), Detail() >= Levels()->SkidMarkExisting(),
            reinterpret_cast<CUnkPairOfValues*>(graphics->m_skidPair));
    }
    if (m_lampState == 1 && m_time != m_lampTime) {
        if (Options()->m_lights) {
            if (graphics->m_unk0x210) {
                reinterpret_cast<CUnk0x00506070*>(graphics)->Unk0x00506070(
                    m_vehicle->m_frame, reinterpret_cast<CUnkPadState*>(m_vehicle->m_controls));
            }
            reinterpret_cast<CUnkLampedVehicle*>(graphics)->Unk0x00506100();
        }
        m_lampTime = Time();
    }
    if (m_detail >= Levels()->m_driver) {
        bool unsteered = true;
        CGraphicalDriver* driver = graphics->Driver().Get();
        if (driver) {
            if (m_detail >= Levels()->m_updateDriver) {
                driver->Unk0x00516f00(&step, reinterpret_cast<CUnkDrivenVehicle*>(m_vehicle));
                unsteered = false;
            }
            reinterpret_cast<CUnkShownPair*>(driver)->Unk0x00517190(&step, m_vehicle, p_to, unsteered);
        }
    }
    m_vehicle->m_hullEffect->Unk0x0050ea20(reinterpret_cast<int>(p_to), reinterpret_cast<int>(&step));
    CDaviRCPtr<CUnkTimedList> parts = m_vehicle->m_graphics->m_parts;
    if (parts.Get()) {
        parts->Unk0x00517720(&step.m_a, reinterpret_cast<int>(m_vehicle));
    }
    if (reinterpret_cast<CUnk0x004ffb60*>(graphics)->Unk0x004ffb60() && m_shadowState == 1 && m_time != m_shadowTime) {
        reinterpret_cast<CUnkStepPart*>(graphics)->Unk0x005068b0(m_vehicle->m_place, true, reinterpret_cast<int>(&step));
        if (m_shadowTime == -1.0f) {
            reinterpret_cast<CUnkStepped*>(this)->Unk0x00515500(m_vehicle->Node());
        }
        m_shadowTime = Time();
    }
    if (Options()->m_ground) {
        CUnkGround* ground = m_vehicle->m_level->m_ground;
        if (ground) {
            CUnk0x00506a20* marks = reinterpret_cast<CUnk0x00506a20*>(graphics);
            marks->Unk0x00506ac0(0);
            marks->Unk0x00506b10(0);
            marks->Unk0x00506a70(0);
            marks->Unk0x00506a20(0);
            int place = m_vehicle->m_place;
            int count = graphics->m_wheelCount;
            for (int i = 0; i < count; i++) {
                // The entry is written out twice for the match: found by trying, a pointer to it gives other code.
                int number = graphics->m_wheels[i].m_number;
                if (number == 2 || number == 3) {
                    CUnkGroundPoint from = graphics->m_wheels[i].m_wheel->m_place;
                    CUnkGroundHit hit;
                    CUnkGroundPoint point;
                    unsigned char kind;
                    ground->Find(from, hit, kind, point, place);
                    if (IsFar(from, point)) {
                        kind = 0;
                    }
                    switch (kind) {
                    case 1:
                        marks->Unk0x00506a40(1, number);
                        break;
                    case 3:
                        marks->Unk0x00506ae0(1, number);
                        break;
                    case 4:
                        marks->Unk0x00506a90(1, number);
                        break;
                    // These do the same as the default, but they have to stay: the jump table of the original
                    // (0x00515bb8) has entries for the kinds 0 to 7.
                    case 0:
                    case 2:
                    case 5:
                    case 6:
                    case 7:
                        marks->Unk0x00506b30(1, number);
                        break;
                    default:
                        marks->Unk0x00506b30(1, number);
                        break;
                    }
                }
            }
        }
    }
    return true;
}

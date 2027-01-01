// The super pursuit mode of KITT: when it begins, what it does to the car, and when it ends. CKittVehicle is the game's name
// (from its RTTI), and so are the texts; the other names are ours. CONFIRMED that it is the super pursuit mode: the texts
// "SUPER PURSUIT MODE ACTIVATED" (0x00635800) and "SUPER PURSUIT MODE DEACTIVATED" (0x006357e0), which are said here.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

float Unk0x004cbad0(float p_value, float p_low, float p_high); // mission_compiler.cpp: keeps a value between two limits

extern const float g_unk0x0060f730; // float_constants.cpp: 0.1

class CUnkNumberedB : public CDaviRC {};

class CUnkRoundRobinOwnerB {
public:
    CDaviRCPtr<CUnkNumberedB> Unk0x004c6f40(int p_number); // round_robin_rows.cpp: the action of this number
};

class CUnkWheelGroups {
public:
    bool Unk0x004c5ff0(); // wheel_group_queries.cpp: whether the action is on
};

class CUnkFormSound {
public:
    void Unk0x004d3590(int p_unk); // voice_controls.cpp: sets the volume
    void Unk0x004d3680(int p_unk); // leaf_methods_two.cpp: starts it
    void Unk0x004d36b0();          // window_button_handlers.cpp: stops it
};

struct CUnkSoundList {
    char m_unk0x00[0x1c];
    CUnkFormSound** m_sounds; // 0x1c
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4; // small_calls.cpp: the sounds

static inline CUnkFormSound* Sound(int p_index)
{
    return reinterpret_cast<CUnkSoundList*>(g_unk0x0065b5f4)->m_sounds[p_index];
}

class CUnkStringList {
public:
    void Unk0x0043b160(const DaviString& p_item); // string_list_appends.cpp: adds a text
};

// kitt_board_computer.cpp describes it.
struct CKittBoardComputer {
    void Say(const DaviString& p_text) { m_said.Unk0x0043b160(p_text); }

    char m_unk0x00[0x08];
    CUnkStringList m_said; // 0x08
};

// The parts of the car that move, each with a name.
class CUnkNameTable {
public:
    void Unk0x00517ca0(int p_value, const DaviString& p_name); // name_table_lookups.cpp: LIKELY starts moving them
    int Unk0x00517d10(const DaviString& p_name);               // the same file: LIKELY 3 when they do not move
};

class CDaviGameState;

// The copy of a counted pointer that the linker kept for all of them, as in camera_collecting.cpp.
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other); // 0x004b4340

    CDaviGameState* m_object; // 0x00
};

// A copy of the pointer to the moving parts. In the first two places the original makes it with a call and releases it with
// a call of DeleteThis, in the last two it has both in place (CUnkPartsInPlace below). LIKELY the source was the same.
struct CUnkPartsByCall {
    CUnkPartsByCall(const CDaviRCPtr<CDaviGameState>& p_other)
    {
        reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(this)->CDaviRCPtr<CDaviGameState>::CDaviRCPtr<CDaviGameState>(
            p_other);
    }
    ~CUnkPartsByCall()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkNameTable* operator->() const { return reinterpret_cast<CUnkNameTable*>(m_object); }

    CDaviRC* m_object; // 0x00
};

class CUnkInPlace : public CDaviRC {
public:
    __forceinline void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }
};

struct CUnkPartsInPlace {
    __forceinline CUnkPartsInPlace(const CDaviRCPtr<CDaviGameState>& p_other)
        : m_object(reinterpret_cast<CUnkInPlace*>(p_other.m_object))
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    __forceinline ~CUnkPartsInPlace()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkNameTable* operator->() const { return reinterpret_cast<CUnkNameTable*>(m_object); }

    CUnkInPlace* m_object; // 0x00
};

struct CUnkVehicleGraphics {
    char m_unk0x00[0x270];
    CDaviRCPtr<CDaviGameState> m_parts; // 0x270
};

// As in kitt_wheel_sounds.cpp.
struct CUnkWheelBody {
    float Speed() const { return m_speed; }
    float Highest() const { return m_highestSpeed; }
    void SetTopSpeed(float p_speed) { m_topSpeed = p_speed < Highest() ? p_speed : Highest(); }

    char m_unk0x00[0x120];
    float m_speed;    // 0x120: in metres per second
    float m_topSpeed; // 0x124: in kilometres per hour
    char m_unk0x128[0x12c - 0x128];
    float m_highestSpeed; // 0x12c: the top speed does not go above it
};

struct CUnkWheelHolder {
    char m_unk0x00[0x14];
    CUnkWheelBody* m_body; // 0x14
};

class CUnk0x0050b950 {
public:
    void Unk0x0050b950(float p_brake); // small_methods2.cpp
};

struct CUnkPursuitDriver {
    void Brake(float p_brake) { m_controls->Unk0x0050b950(p_brake); }

    char m_unk0x00[0xdc];
    CUnk0x0050b950* m_controls; // 0xdc
};

class CUnkThreeFlags {
public:
    bool Unk0x004306e0(int p_index) const; // tiny_methods.cpp: whether KITT has this ability (LIKELY)
};

class CUnkChoiceOfHeld {
public:
    void Unk0x0050a7e0(int p_index); // physics_and_race_steps.cpp: LIKELY chooses one of the bodies of the car
};

class CUnkGearAudio {
public:
    void Unk0x0042eb40(); // leaf_methods_three.cpp: the sound goes with the speed
};

class CUnkSoundPicker {
public:
    // leaf_methods_lookups.cpp: stops the sound SPMStart when it plays, and otherwise starts SPMStop. Then it stops
    // SPMProgress.
    void Unk0x0042ebd0();
};

struct CUnkPursuitSetup {
    char m_unk0x00[0x20a];
    bool m_always; // 0x20a: LIKELY a setting; KITT gets the ability in every step when it is on
};

struct CUnkPursuitApplication {
    char m_unk0x00[0x7c];
    CUnkRoundRobinOwnerB m_actions; // 0x7c
    char m_unk0x7d[0x3ac - 0x7d];
    CUnkPursuitSetup* m_setup; // 0x3ac
};

struct CUnkPursuitStep {
    float Step() const { return m_step; }

    int m_unk0x00;
    float m_step;                          // 0x04
    CUnkPursuitApplication* m_application; // 0x08
};

class CKittVehicle {
public:
    void Unk0x0042ec30(const CUnkPursuitStep* p_step);
    void Unk0x00430710(int p_unk); // mission_compiler.cpp: LIKELY gives KITT an ability

    bool Can(int p_index) const { return reinterpret_cast<const CUnkThreeFlags*>(this)->Unk0x004306e0(p_index); }
    void Choose(int p_body) { reinterpret_cast<CUnkChoiceOfHeld*>(this)->Unk0x0050a7e0(p_body); }

    // What m_mode can be.
    enum { c_off = 0, c_opening = 1, c_on = 2, c_slowing = 3, c_closing = 4 };

    char m_unk0x00[0xc4];
    CUnkWheelHolder* m_holder; // 0xc4
    char m_unk0xc8[0xd0 - 0xc8];
    CUnkVehicleGraphics* m_graphics; // 0xd0
    char m_unk0xd4[0x270 - 0xd4];
    CUnkPursuitDriver* m_driver; // 0x270
    char m_unk0x274[0x3b4 - 0x274];
    int m_mode; // 0x3b4
    int m_unk0x3b8;
    float m_high;      // 0x3bc: the top speed in the mode
    float m_low;       // 0x3c0: the top speed without it
    float m_from;      // 0x3c4: the speed that is needed
    float m_lastSpeed; // 0x3c8
    char m_unk0x3cc[0x3ce - 0x3cc];
    bool m_wasPressed; // 0x3ce
    char m_unk0x3cf[0x428 - 0x3cf];
    int m_spmStartSound;    // 0x428: these three have the names that car_settings.cpp gives the sounds
    int m_spmTickSound;     // 0x42c
    int m_spmProgressSound; // 0x430
    char m_unk0x434[0x494 - 0x434];
    CKittBoardComputer* m_computer; // 0x494
    char m_unk0x498[0x4ec - 0x498];
    float m_pursuitLeft; // 0x4ec: LIKELY what is left of the mode (kitt_dashboard_elements.cpp)
};

// One step of the mode. It begins when the action is on, KITT has the ability, something is left of it and the speed is high
// enough; only at the moment that the action goes on or the speed gets there. First the parts of the car open, then the
// car gets its other body and a higher top speed. It ends when the action goes off or when nothing is left; while the parts
// open also when the speed drops. Then the car brakes until its speed is the lower top speed, and the parts close. While it
// brakes the mode can begin again; the parts are not closed yet then, and it is on at once (0x0042f034).
// The `default` in the switch and the functions Speed, Highest and Step were found by trying.
// Does not match yet: where the sounds of c_off and c_opening start, the original has the sounds in edx and the number of the
// sound in eax; here it is the other way round (0x0042edd8, 0x0042eebb and 0x0042eed4). Other ways to write the sound (local
// variables, inline functions, a row of the game) change nothing, and a class for the number with a copy constructor of its
// own makes a copy on the stack (tried in 0x004fe220). 0x004fe220 and 0x004186f0 differ in the same way.
// FUNCTION: KNIGHTRIDER 0x0042ec30
void CKittVehicle::Unk0x0042ec30(const CUnkPursuitStep* p_step)
{
    CUnkPursuitApplication* application = p_step->m_application;
    CUnkRoundRobinOwnerB* actions = &application->m_actions;
    if (application->m_setup->m_always) {
        Unk0x00430710(0);
    }
    bool pressed = reinterpret_cast<CUnkWheelGroups*>(actions->Unk0x004c6f40(15).Get())->Unk0x004c5ff0();
    float speed = m_holder->m_body->Speed() * 3.6f;
    bool changed = m_wasPressed ^ pressed;
    bool start = pressed && Can(0) && m_pursuitLeft > 0.0f && speed >= m_from && (changed || m_lastSpeed < m_from);
    bool stop = !pressed && changed;
    m_wasPressed = pressed;
    m_lastSpeed = speed;

    switch (m_mode) {
    case c_off:
        if (start) {
            m_computer->Say("SUPER PURSUIT MODE ACTIVATED");
            CUnkPartsByCall(m_graphics->m_parts)->Unk0x00517ca0(0, "SuperPursuitMode");
            Sound(m_spmStartSound)->Unk0x004d3680(0);
            m_mode = c_opening;
        }
        break;
    case c_opening:
        if (!stop && speed >= m_from) {
            bool open = CUnkPartsByCall(m_graphics->m_parts)->Unk0x00517d10("SuperPursuitMode") == 3;
            if (open) {
                Choose(1);
                m_holder->m_body->SetTopSpeed(m_high);
                Sound(m_spmTickSound)->Unk0x004d3680(1);
                CUnkFormSound* sound = Sound(m_spmProgressSound);
                sound->Unk0x004d3590(50);
                sound->Unk0x004d3680(1);
                m_mode = c_on;
            }
        }
        else {
            m_computer->Say("SUPER PURSUIT MODE DEACTIVATED");
            m_holder->m_body->SetTopSpeed(m_low);
            reinterpret_cast<CUnkSoundPicker*>(this)->Unk0x0042ebd0();
            m_mode = c_slowing;
        }
        break;
    case c_on:
        reinterpret_cast<CUnkGearAudio*>(this)->Unk0x0042eb40();
        if (!stop && m_pursuitLeft > 0.0f) {
            m_pursuitLeft -= p_step->Step() * g_unk0x0060f730;
        }
        else {
            m_computer->Say("SUPER PURSUIT MODE DEACTIVATED");
            m_holder->m_body->SetTopSpeed(m_low);
            Sound(m_spmTickSound)->Unk0x004d36b0();
            reinterpret_cast<CUnkSoundPicker*>(this)->Unk0x0042ebd0();
            m_mode = c_slowing;
        }
        break;
    case c_slowing:
        reinterpret_cast<CUnkGearAudio*>(this)->Unk0x0042eb40();
        if (start) {
            m_computer->Say("SUPER PURSUIT MODE ACTIVATED");
            m_driver->Brake(0.0f);
            m_holder->m_body->SetTopSpeed(m_high);
            Sound(m_spmTickSound)->Unk0x004d3680(1);
            Sound(m_spmProgressSound)->Unk0x004d3680(1);
            m_mode = c_on;
        }
        else if (m_holder->m_body->Speed() * 3.6f <= m_low) {
            m_driver->Brake(0.0f);
            CUnkPartsInPlace(m_graphics->m_parts)->Unk0x00517ca0(1, "SuperPursuitMode");
            m_mode = c_closing;
        }
        else {
            m_driver->Brake(1.0f);
        }
        break;
    case c_closing: {
        bool closed = CUnkPartsInPlace(m_graphics->m_parts)->Unk0x00517d10("SuperPursuitMode") == 3;
        if (closed) {
            Choose(0);
            m_mode = c_off;
        }
        break;
    }
    default:
        break;
    }

    if (Can(0)) {
        m_pursuitLeft += p_step->Step() * 0.05f;
    }
    m_pursuitLeft = Unk0x004cbad0(m_pursuitLeft, 0.0f, 1.0f);
}

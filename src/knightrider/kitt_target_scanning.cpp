// KITT scans the target that is chosen for as long as the button is held. CKittVehicle is the game's name (from its RTTI),
// the others are ours. CONFIRMED: 0x0042f930 is a method of CKittVehicle: 0x0042d7f0, slot 1 of its vtable (0x0060f680),
// calls it with its own this pointer.

#define DAVI_RC_CALLS_RELEASE
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

float Unk0x004cbad0(float p_value, float p_low, float p_high); // mission_compiler.cpp: keeps a value between two limits

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkTriple3 operator-(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    float Dot(const CUnkTriple3& p_other) const { return m_x * p_other.m_x + m_y * p_other.m_y + m_z * p_other.m_z; }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkTurn {
    void GetColumn(int p_column, CUnkTriple3& p_values) const
    {
        p_values.m_x = m_entry[0][p_column];
        p_values.m_y = m_entry[1][p_column];
        p_values.m_z = m_entry[2][p_column];
    }

    float m_entry[3][3]; // 0x00
};

class CUnkWheelGroups {
public:
    bool Unk0x004c5ff0(); // wheel_group_queries.cpp: whether the action is on
};

class CUnkNumberedB : public CDaviRC {};

class CUnkRoundRobinOwnerB {
public:
    CDaviRCPtr<CUnkNumberedB> Unk0x004c6f40(int p_number); // round_robin_rows.cpp: the action of this number
};

class CUnk0x00530cd0 {
public:
    int Unk0x00530cd0(); // the number that it holds
};

class CUnkMissionData : public CDaviRC {
public:
    char m_unk0x08[0x24 - 0x08];
    CUnk0x00530cd0* m_scanTime; // 0x24
};

class CUnkMissionRef : public CDaviRCPtr<CUnkMissionData> {};

class CUnk0x0043fc80 {
public:
    CUnkMissionRef Unk0x0043fc80(int p_id); // form_button_texts.cpp
};

// As in leaf_methods_three.cpp, with the buttons of kitt_target_choosing.cpp.
struct CUnkTuneApp {
    char m_unk0x00[0x2c];
    CUnk0x0043fc80* m_missions; // 0x2c
};

struct CUnkTuneState {
    char m_unk0x00[0x7c];
    CUnkRoundRobinOwnerB m_buttons; // 0x7c
    char m_unk0x7d[0x3ac - 0x7d];
    CUnkTuneApp* m_app; // 0x3ac
};

inline CUnk0x0043fc80* Missions(CUnkTuneState* p_state) { return p_state->m_app->m_missions; }

struct CUnkTuneEvent {
    int m_unk0x00;
    float m_elapsed;        // 0x04
    CUnkTuneState* m_state; // 0x08
};

class CUnkTunePlayer {
public:
    void Unk0x0042f7f0(CUnkTuneEvent* p_event, int p_mission); // leaf_methods_three.cpp, as the two below
    void Unk0x0042f750(CUnkTuneEvent* p_event, int p_mission);
    void Unk0x0042f890(CUnkTuneEvent* p_event, int p_mission);
};

struct CUnkBoardSource;

class CUnk0x0042f4e0 {
public:
    void Unk0x0042f4e0(CUnkBoardSource* p_source, bool p_off); // small_methods2.cpp
};

class CUnkPeriod {
public:
    void Unk0x00436d30(); // tiny_methods.cpp: starts the marker's long period
    void Unk0x00436d60(); // tiny_methods.cpp: goes back to the short one
};

struct CUnkPlacedNode {
    char m_unk0x00[0x84];
    CUnkTriple3 m_worldPlace; // 0x84
};

class CLeaf0x00423470 {
public:
    int Unk0x00423470(); // leaf_getters_50.cpp: the node, when there is one
};

struct CUnkScriptTarget {
    CUnkPlacedNode* Node() const
    {
        return reinterpret_cast<CUnkPlacedNode*>(reinterpret_cast<CLeaf0x00423470*>(m_object)->Unk0x00423470());
    }

    void StartMarker()
    {
        if (m_marker) {
            m_marker->Unk0x00436d30();
        }
    }
    void StopMarker()
    {
        if (m_marker) {
            m_marker->Unk0x00436d60();
        }
    }

    char m_unk0x00[0x08];
    void* m_object;       // 0x08
    CUnkPeriod* m_marker; // 0x0c
    DaviString m_name;    // 0x10
    int m_unk0x14;
    int m_mission; // 0x18
    int m_unk0x1c;
    float m_progress; // 0x20
    bool m_scannable; // 0x24
    bool m_active;    // 0x25
    bool m_done;      // 0x26
};

// The offsets are those of mission_compiler.cpp, where the count is unsigned; in kitt_target_choosing.cpp the items and
// the count are a DaviArray.
class CUnkScriptTargets {
public:
    void Unk0x0041d9b0(const DaviString& p_name); // mission_compiler.cpp: the target is no longer active

    char m_unk0x00[0x08];
    CUnkScriptTarget** m_items; // 0x08
    int m_count;                // 0x0c
    char m_unk0x10[0x14 - 0x10];
    int m_current; // 0x14
    int m_scanned; // 0x18: the last one that was scanned
};

enum ScanState {
    ScanState_Idle = 0,
    ScanState_Scanning = 1,
    ScanState_Done = 2
};

class CKittVehicle {
public:
    void Unk0x0042f930(CUnkTuneEvent* p_event);

    CUnkPlacedNode* Node() const { return m_hasNode ? m_node : 0; }
    // STRONGLY SUPPORTED: with true the vehicle is held still. 0x0042f4e0 works on the driver at 0x270, which 0x0042d7f0
    // casts to CHumanVehicleDriver: it clears the driver's 0x198 and 0x199, sets the handbrake, and gives full brake and
    // no gas.
    void HoldVehicle(CUnkTuneEvent* p_event, bool p_held)
    {
        reinterpret_cast<CUnk0x0042f4e0*>(this)->Unk0x0042f4e0(reinterpret_cast<CUnkBoardSource*>(p_event), p_held);
    }
    CUnkTunePlayer* Tunes() { return reinterpret_cast<CUnkTunePlayer*>(this); }

    char m_unk0x00[0x94];
    bool m_hasNode;         // 0x94
    CUnkPlacedNode* m_node; // 0x98
    char m_unk0x9c[0x208 - 0x9c];
    CUnkTurn m_turn; // 0x208: its first column is the direction of the vehicle
    char m_unk0x22c[0x3d8 - 0x22c];
    int m_lastTarget;   // 0x3d8
    bool m_wasDown;     // 0x3dc
    float m_progress;   // 0x3e0
    int m_scanState;    // 0x3e4: ScanState
    float m_scanTime;   // 0x3e8
    int m_unk0x3ec;
    int m_scanTarget;   // 0x3f0
    bool m_held;        // 0x3f4: the vehicle is held still for the scan
    float m_doneTime;   // 0x3f8: "DelayAfterScanning" of section "Scanning" (3.0), read by 0x0042c690
    float m_doneElapsed; // 0x3fc
    char m_unk0x400[0x498 - 0x400];
    CUnkScriptTargets* m_targets; // 0x498
};

static inline bool IsDown(CUnkRoundRobinOwnerB* p_buttons, int p_action)
{
    return reinterpret_cast<CUnkWheelGroups*>(p_buttons->Unk0x004c6f40(p_action).Get())->Unk0x004c5ff0();
}

// The helpers GetColumn, Missions, StartMarker and StopMarker were found by trying variants.
// FUNCTION: KNIGHTRIDER 0x0042f930
void CKittVehicle::Unk0x0042f930(CUnkTuneEvent* p_event)
{
    CUnkTuneState* state = p_event->m_state;
    bool down = IsDown(&state->m_buttons, 0x11);
    CUnkScriptTargets* targets = m_targets;
    bool ahead = false;
    int current = targets->m_current;
    bool chosen = current >= 0;
    bool changed = current != m_lastTarget;
    if (!targets->m_count) {
        m_lastTarget = -1;
    }

    bool scannable = false;
    int mission = -1;
    float scanTime = 0.0f;
    if (chosen && current < targets->m_count) {
        scannable = targets->m_items[current]->m_scannable;
        mission = targets->m_items[current]->m_mission;
        CUnkMissionData* data = Missions(state)->Unk0x0043fc80(mission).Get();
        scanTime = static_cast<float>(data->m_scanTime->Unk0x00530cd0());
        CUnkTriple3 direction;
        m_turn.GetColumn(0, direction);
        CUnkPlacedNode* node = Node();
        if (direction.Dot(targets->m_items[current]->Node()->m_worldPlace - node->m_worldPlace) >= 0.0f) {
            ahead = true;
        }
    }

    int lastMission = -1;
    if (changed && m_lastTarget >= 0 && m_lastTarget < targets->m_count) {
        lastMission = targets->m_items[m_lastTarget]->m_mission;
    }

    switch (m_scanState) {
    case ScanState_Done:
        if (down && m_doneElapsed <= m_doneTime) {
            m_doneElapsed += p_event->m_elapsed;
        }
        else {
            if (m_held) {
                HoldVehicle(p_event, false);
                m_held = false;
            }
            if (m_scanTarget < targets->m_count) {
                m_targets->m_scanned = m_scanTarget;
                m_targets->Unk0x0041d9b0(targets->m_items[m_scanTarget]->m_name);
                m_doneElapsed = 0.0f;
                m_scanState = ScanState_Idle;
            }
            else {
                m_targets->m_scanned = -1;
                m_doneElapsed = 0.0f;
                m_scanState = ScanState_Idle;
            }
        }
        break;
    case ScanState_Scanning:
        if (down && !changed && scannable && ahead) {
            m_progress += p_event->m_elapsed / m_scanTime;
            m_progress = Unk0x004cbad0(m_progress, 0.0f, 1.0f);
            if (current < targets->m_count) {
                targets->m_items[current]->m_progress = m_progress;
            }
            if (m_progress >= g_unk0x0060e420) {
                Tunes()->Unk0x0042f890(p_event, mission);
                m_scanTarget = current;
                m_scanState = ScanState_Done;
                if (current < targets->m_count) {
                    targets->m_items[current]->StopMarker();
                }
            }
        }
        else {
            if (changed) {
                if (m_lastTarget < targets->m_count && m_lastTarget >= 0) {
                    targets->m_items[m_lastTarget]->m_progress = 0.0f;
                    Tunes()->Unk0x0042f7f0(p_event, lastMission);
                    targets->m_items[m_lastTarget]->StopMarker();
                }
            }
            else if (current < targets->m_count) {
                targets->m_items[current]->m_progress = 0.0f;
                Tunes()->Unk0x0042f7f0(p_event, mission);
                targets->m_items[current]->StopMarker();
            }
            if (m_held) {
                HoldVehicle(p_event, false);
                m_held = false;
            }
            m_scanState = ScanState_Idle;
        }
        break;
    case ScanState_Idle:
        if (down && !m_wasDown && scannable && scanTime > 0.0f && ahead) {
            Tunes()->Unk0x0042f750(p_event, mission);
            m_progress = 0.0f;
            m_scanState = ScanState_Scanning;
            m_scanTime = scanTime;
            if (!m_held) {
                HoldVehicle(p_event, true);
                m_held = true;
            }
            if (current < targets->m_count) {
                targets->m_items[current]->StartMarker();
            }
        }
        break;
    }
    m_lastTarget = current;
    m_wasDown = down;
}

// Making a controller of traffic from its settings. CGOCustomTrafficController, CGOCustomTrafficControllerType and
// CDaviGameObjectDummyType are the game's names (from its RTTI), the others are ours. CDaviGameState is the game's too,
// but of another class than the one that has it here, see there. The settings have the game's names.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"
#include "read_value.h"

// The names of the settings.
// GLOBAL: KNIGHTRIDER 0x00631de0
const char* g_settingsSection = "Settings";

// GLOBAL: KNIGHTRIDER 0x00631de4
const char* g_waypointKey = "Waypoint";

// GLOBAL: KNIGHTRIDER 0x00631de8
const char* g_externalDefinitionKey = "ExternalDefinition";

// GLOBAL: KNIGHTRIDER 0x00631dec
const char* g_triggerDistanceKey = "TriggerDistance";

// GLOBAL: KNIGHTRIDER 0x00631df0
const char* g_driveDelayKey = "DriveDelay";

// GLOBAL: KNIGHTRIDER 0x00631df4
const char* g_roadSideKey = "RoadSide";

DaviString Unk0x0048dda0(void* p_node); // small_forwards.cpp: the name of the node

struct CUnkPlacePoint {
    float m_x;
    float m_y;
    float m_z;
};

// The node that the object is made for (STRONGLY SUPPORTED: 0x0048dda0 gives its name, and callers of 0x004bded0, which
// passes it on, make the pointer with 0x00490050, the constructor of CDaviRCPtr<NiNode>). It is no CDaviGameState: that
// is the type that the folded functions of such pointers have in our symbols (game_state_tree.cpp).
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
    char m_unk0x08[0x50 - 0x08];
    CUnkPlacePoint m_place; // 0x50
};

// The linker kept one copy of equal copy constructors, the one of game_state_tree.cpp: it is declared here.
template <>
CDaviRCPtr<CDaviGameState>::CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

class CUnk0x00530cd0 {
public:
    int Unk0x00530cd0(); // trivial_methods.cpp: the member at 0x0c
};

class CUnk0x0043fcc0 {
public:
    void* Unk0x0043fcc0(); // trivial_methods.cpp: the address of the member at 0x0c
};

// An entry of a list with numbers; form_texts.h describes one for the missions.
class CUnkMissionData : public CDaviRC {
public:
    void* Property() const { return m_property; }

    char m_unk0x08[0x1c - 0x08];
    void* m_property; // 0x1c
};

class CUnkMissionRef : public CDaviRCPtr<CUnkMissionData> {};

class CUnk0x0043fc80 {
public:
    CUnkMissionRef Unk0x0043fc80(int p_id); // form_button_texts.cpp

    CUnkMissionData* Find(int p_id) { return Unk0x0043fc80(p_id).Get(); }
};

// What the application knows about the race that is chosen. SPECULATIVE: only the folder "Tracks" below points to it.
struct CUnkRaceChoice {
    char m_unk0x00[0x20];
    CUnk0x0043fc80* m_races; // 0x20
    char m_unk0x24[0x30 - 0x24];
    CUnk0x0043fc80* m_tracks; // 0x30
    char m_unk0x34[0x8c - 0x34];
    int m_race; // 0x8c
};

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp

    char m_unk0x00[0x3ac];
    CUnkRaceChoice* m_choice; // 0x3ac
};

class CUnk0x005323b0 {
public:
    bool Unk0x005323b0(); // trivial_methods.cpp: the member at 0x14
};

struct CUnkRouteOwner {
    char m_unk0x00[0x58];
    CUnk0x005323b0* m_turn; // 0x58
};

class CDaviGameObject {
public:
    CDaviGameObject(void* p_name, void* p_type);
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc4 - 0x04];
};

struct CUnkPlace;

// game_object_constructors.cpp has the constructor. The members are named as in custom_traffic_waiting.cpp, which uses
// them; camera_target_of_kitt.cpp has m_player as m_car, m_waypoint as m_index and m_side as m_kind.
class CGOCustomTrafficController : public CDaviGameObject {
public:
    CGOCustomTrafficController(void* p_name, void* p_type);

    float m_delay;          // 0xc4
    bool m_first;          // 0xc8
    bool m_waiting;         // 0xc9
    CUnkPlacePoint m_point; // 0xcc
    float m_left;           // 0xd8
    int m_distance;         // 0xdc
    void* m_player;         // 0xe0
    void* m_car;            // 0xe4
    int m_waypoint;         // 0xe8
    CUnkPlace* m_place;     // 0xec
    int m_side;             // 0xf0
};

class CDaviGameObjectDummyType {
public:
    void* Unk0x004b99a0(
        CDaviRCPtr<CDaviGameState> p_state, int p_unk0, int p_unk1, int p_unk2); // maker_factory_methods.cpp
};

class CGOCustomTrafficControllerType {
public:
    CGOCustomTrafficController* Unk0x004229d0(
        CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, CUnkRouteOwner* p_level, CUnk0x004844c0* p_application);

    int Number() const { return m_number; }

    char m_unk0x00[0x0c];
    int m_number; // 0x0c
};

// The distance and the delay come from the file of the object itself. Where that has none, they come from the section
// with the name ExternalDefinition in the file of the track, in the folder Tracks; they are added to it, with the
// defaults of the constructor, when they are not there yet. That file is saved also when nothing was added. RoadSide
// comes from the file of the object; its default is the opposite of the bool at 0x14 of what the level has at 0x58.
// The getter Property and the ReadValue were found by trying variants: they give the registers of the original.
// FUNCTION: KNIGHTRIDER 0x004229d0
CGOCustomTrafficController* CGOCustomTrafficControllerType::Unk0x004229d0(
    CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, CUnkRouteOwner* p_level, CUnk0x004844c0* p_application)
{
    reinterpret_cast<CDaviGameObjectDummyType*>(this)->Unk0x004b99a0(
        p_state, reinterpret_cast<int>(p_file), reinterpret_cast<int>(p_level), reinterpret_cast<int>(p_application));
    CUnkRaceChoice* choice = p_application->m_choice;
    int track =
        static_cast<CUnk0x00530cd0*>(choice->m_races->Find(choice->m_race)->Property())->Unk0x00530cd0();
    DaviString path = p_application->Unk0x004844c0(
        *static_cast<DaviString*>(
            static_cast<CUnk0x0043fcc0*>(choice->m_tracks->Find(track)->Property())->Unk0x0043fcc0()),
        "Tracks");
    CDaviIniFile* trackFile = CDaviIniFileSystem::Default()->Open(path);
    DaviString name = DaviString::Format("%s_%d", Unk0x0048dda0(p_state.Get()).Text(), Number());
    CGOCustomTrafficController* controller = new CGOCustomTrafficController(&name, this);
    controller->m_point = p_state->m_place;
    controller->m_waypoint = p_file->GetInt(g_settingsSection, g_waypointKey, -1);
    int distance = static_cast<int>(p_file->GetFloat(g_settingsSection, g_triggerDistanceKey, -1.0f));
    float delay = p_file->GetFloat(g_settingsSection, g_driveDelayKey, -1.0f);
    DaviString section = p_file->ReadString(g_settingsSection, g_externalDefinitionKey, "CTCDefault");
    controller->m_side = !ReadValue(p_level->m_turn)->Unk0x005323b0();
    controller->m_side = p_file->GetInt(g_settingsSection, g_roadSideKey, controller->m_side);
    IniSection* settings = reinterpret_cast<IniSection*>(
        reinterpret_cast<CDaviSettingList*>(trackFile)->Unk0x004dc210(section.Text()));
    if (distance > 0) {
        controller->m_distance = distance;
    }
    else {
        controller->m_distance =
            static_cast<int>(settings->GetFloatOrAdd(g_triggerDistanceKey, static_cast<float>(controller->m_distance)));
        static_cast<CDaviIniDiskFile*>(trackFile)->Save();
    }
    if (delay >= 0.0f) {
        controller->m_delay = delay;
    }
    else {
        controller->m_delay = settings->GetFloatOrAdd(g_driveDelayKey, controller->m_delay);
        static_cast<CDaviIniDiskFile*>(trackFile)->Save();
    }
    return controller;
}

// The level of a mission gets the types of everything that can stand in it, while it is loaded. CONFIRMED: 0x0040eb30 is a
// method of CAppGameStateLoading; 0x0040e8b0 calls it with its own this pointer. The names of the types are the game's (from
// its RTTI), and so are the texts; the CUnk names are ours.
//
// This file does not use loading_state.h: vehicle_making.h, which that includes, has a CVehicleType without the
// constructor. The types are declared only as far as needed to make them: their constructor and their size.

#define DAVI_RC_CALLS_RELEASE
#define DAVI_RC_CALLS_DELETE_THIS

#include "briefing_state.h"
#include "davi_setting.h"
#include "env_map_modifier.h"
#include "ini_file.h"
#include "object_types.h"

class CDaviGameObjectSunType {
public:
    CDaviGameObjectSunType(); // game_object_types.cpp

    char m_unk0x00[0x34];
};

class CDaviGameObjectCoronaType {
public:
    CDaviGameObjectCoronaType(); // game_object_types.cpp

    char m_unk0x00[0x34];
};

class CDaviRaceChunkDelimiterType {
public:
    CDaviRaceChunkDelimiterType(); // named_type_constructors.cpp

    char m_unk0x00[0x34];
};

class CDaviGameObjectWaypointType {
public:
    CDaviGameObjectWaypointType(); // type_constructors_two.cpp

    char m_unk0x00[0x34];
};

class CDaviGameObjectStartPositionType {
public:
    CDaviGameObjectStartPositionType(); // named_constructors.cpp

    char m_unk0x00[0x40];
};

class CVehicleDetectionPhantomObjectType {
public:
    CVehicleDetectionPhantomObjectType(); // leaf_methods_eight.cpp

    char m_unk0x00[0x50];
};

class CDaviGameObjectWithVehiclePhysicsWheelType {
public:
    CDaviGameObjectWithVehiclePhysicsWheelType(); // game_object_types.cpp

    char m_unk0x00[0x34];
};

// The types of vehicles get the address of the string with their name.
class CVehicleType {
public:
    CVehicleType(void* p_name); // vehicle_type.cpp

    char m_unk0x00[0x48];
};

class CKittVehicleType {
public:
    CKittVehicleType(void* p_name); // object_factories.cpp

    char m_unk0x00[0x48];
};

class CGeneralVehicleType {
public:
    CGeneralVehicleType(void* p_name); // object_factories.cpp

    char m_unk0x00[0x48];
};

class CBattleVehicleType {
public:
    CBattleVehicleType(void* p_name); // object_factories2.cpp

    char m_unk0x00[0x48];
};

class CRecordedVehicleType {
public:
    CRecordedVehicleType(void* p_name); // object_factories2.cpp

    char m_unk0x00[0x48];
};

class CPlayedBackVehicleType {
public:
    CPlayedBackVehicleType(void* p_name); // object_factories2.cpp

    char m_unk0x00[0x48];
};

class CDaviGameObjectDummyType : public CDaviGameObjectType {
public:
    CDaviGameObjectDummyType(const DaviString& p_name); // game_object_types.cpp
};

// CONFIRMED: the type information at 0x0060e800 gives this base. The table in this file is not complete: the original has a
// function of its own in slot 0, 0x004229d0 (custom_traffic_making.cpp). batched_deleting_destructors_two.cpp declares the
// same class with less: another base and one virtual function.
// VTABLE: KNIGHTRIDER 0x0060e800
class CGOCustomTrafficControllerType : public CDaviGameObjectDummyType {
public:
    CGOCustomTrafficControllerType() : CDaviGameObjectDummyType("CustomTrafficController") {}
};

class CUnk0x004bcf20 {
public:
    void Unk0x004bcf20(CDaviIniFile* p_file); // effect_settings.cpp: reads the section "SkyBox"
};

class CDaviGameObjectSkyBoxType {
public:
    CDaviGameObjectSkyBoxType(const DaviString& p_file); // game_object_types.cpp

    char m_unk0x00[0x34];
    CUnk0x004bcf20 m_settings; // 0x34
    char m_unk0x35[0x4c - 0x35];
};

class CMovieCameraTriggerType {
public:
    CMovieCameraTriggerType(); // type_constructors_two.cpp

    char m_unk0x00[0x70];
};

class CDaviNiTextureCache;

class CParticleSystemType {
public:
    CParticleSystemType(CDaviNiTextureCache* p_textures); // particle_type_making.cpp

    char m_unk0x00[0xb8];
};

class CUnkParticleSettings {
public:
    void Unk0x004e7af0(CDaviIniDiskFile* p_file); // leaf_methods_three.cpp
};

class CGOLanternType {
public:
    CGOLanternType(); // named_constructors.cpp

    char m_unk0x00[0x40];
};

class CDaviGameObjectSkidMarkType {
public:
    CDaviGameObjectSkidMarkType(); // leaf_methods_six.cpp

    char m_unk0x00[0x50];
};

class CDaviGameObjectWaterType {
public:
    CDaviGameObjectWaterType(); // named_type_constructors.cpp

    char m_unk0x00[0x34];
};

class CDaviRaceGameObjectAnimationType {
public:
    CDaviRaceGameObjectAnimationType(); // named_type_constructors.cpp

    char m_unk0x00[0x34];
};

class CDaviGameObjectSPOStartEndType {
public:
    CDaviGameObjectSPOStartEndType(); // named_type_constructors.cpp

    char m_unk0x00[0x50];
};

// named_type_constructors.cpp has its table.
class CTriggerInformant : public CDaviRC {
public:
    virtual ~CTriggerInformant();
};

class CAppGameObjectDedicatedType {
public:
    CAppGameObjectDedicatedType(CDaviRCPtr<CDaviRC> p_informant); // sibling_shapes.cpp

    void Unk0x0052a490(CDaviIniFile* p_file); // dedicated_modifiers.cpp

    char m_unk0x00[0x78];
};

class CGOTogglePresenceType {
public:
    CGOTogglePresenceType(CDaviRC* p_informant); // leaf_constructors_engine.cpp

    char m_unk0x00[0x78];
};

class CGOTimeControllerAnimationType {
public:
    CGOTimeControllerAnimationType(); // named_type_constructors.cpp

    char m_unk0x00[0x34];
};

class CEnvironmentalSoundTriggerType {
public:
    CEnvironmentalSoundTriggerType(); // named_type_constructors2.cpp

    char m_unk0x00[0x34];
};

class CDaviGameObjectDestinationTriggerType {
public:
    CDaviGameObjectDestinationTriggerType(const DaviString& p_name); // forwarding_constructors.cpp

    char m_unk0x00[0x34];
};

class CDGOTriggerVehicleRespawnType {
public:
    CDGOTriggerVehicleRespawnType(const DaviString& p_name); // object_factories3.cpp

    char m_unk0x00[0x34];
};

class CAICheapTrafficVehicleType {
public:
    CAICheapTrafficVehicleType(); // type_constructors_two.cpp

    char m_unk0x00[0x54];
};

class CGOMineType {
public:
    CGOMineType(); // type_constructors_two.cpp

    char m_unk0x00[0x58];
};

class CGOSpawnerType {
public:
    CGOSpawnerType(); // named_type_constructors.cpp

    char m_unk0x00[0x34];
};

class CGOPopUpMarkerType {
public:
    CGOPopUpMarkerType(); // named_type_constructors.cpp

    char m_unk0x00[0x34];
};

class CDaviGameObjectPlaceHolderType {
public:
    CDaviGameObjectPlaceHolderType(); // game_object_types.cpp

    char m_unk0x00[0x38];
};

class CDaviGameObjectCollisionFilterType {
public:
    CDaviGameObjectCollisionFilterType(); // named_type_constructors2.cpp

    char m_unk0x00[0x50];
};

class CDaviGameObjectIntroCameraAnimationType {
public:
    CDaviGameObjectIntroCameraAnimationType(); // type_constructors_two.cpp

    char m_unk0x00[0x44];
};

struct CUnkRaceContext;

class CDaviGameObjectGraphicalVehicleType {
public:
    CDaviGameObjectGraphicalVehicleType(); // leaf_methods_six.cpp

    void Unk0x005035b0(CDaviIniFile* p_file, CUnkRaceContext* p_context); // graphical_vehicle_env_maps.cpp

    char m_unk0x00[0x40];
    CEnvMapModifier** m_modifiers; // 0x40: a row of counted pointers
    int m_modifierCount;           // 0x44
    int m_modifierCapacity;        // 0x48
};

struct CUnkCinemaMaker;

class CDaviGameObjectCinematicDirectorType {
public:
    CDaviGameObjectCinematicDirectorType(CUnkCinemaMaker* p_maker); // camera_director_type_constructor.cpp

    char m_unk0x00[0x34];
    bool m_usable;                                // 0x34
    CDaviRCPtr<CUnkEnvironmentPicture> m_picture; // 0x38: what the film is drawn on
    void* m_screen;                               // 0x3c
    void* m_surface;                              // 0x40
};

class CUnkItemSink {
public:
    void Unk0x004b5470(int p_item); // game_level_type_adding.cpp
};

void Unk0x004e93b0(CUnkItemSink* p_level); // effect_type_adding.cpp: the types of the effects

class CUnk0x00483ec0 {
public:
    CDaviSettingList* Unk0x00483ec0(); // hundred_byte_methods.cpp: the settings file
};

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp
};

// A row of the table of tracks, as in loading_state.h.
struct CUnkTrackRow {
    char m_unk0x00[0x1c];
    CUnk0x0043fcc0* m_file; // 0x1c: the name of its file in the folder "Tracks"
};

class CAppGameStateLoading;

// What the functions of the level get, as in loading_state.h.
struct CUnkLoadingMoment {
    CUnkLoadingMoment(const CUnkPlayStep& p_step) : m_time(Time(p_step)), m_step(Step(p_step)), m_app(p_step.m_app) {}
    static float Time(const CUnkPlayStep& p_step) { return p_step.m_time; }
    static float Step(const CUnkPlayStep& p_step) { return p_step.m_step; }

    float m_time;       // 0x00
    float m_step;       // 0x04
    CUnkPlayApp* m_app; // 0x08
};

struct CUnkLoadingStart {
    CUnkLoadingStart(const CUnkPlayStep& p_step, CUnkItemSink* p_level, CAppGameStateLoading* p_state)
        : m_moment(p_step), m_level(p_level), m_state(p_state)
    {
    }

    CUnkLoadingMoment m_moment;    // 0x00
    CUnkItemSink* m_level;         // 0x0c
    CAppGameStateLoading* m_state; // 0x10
};

// The pointer to the file of the track is released in place, where the macros above let the others call for it.
template <>
inline CDaviRCPtr<CDaviIniFile>::~CDaviRCPtr()
{
    if (m_object) {
        reinterpret_cast<CUnkReleased*>(m_object)->ReleaseInPlace();
    }
}

// So is this one.
struct CUnkInformantPointer {
    CUnkInformantPointer(CTriggerInformant* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkInformantPointer()
    {
        if (m_object) {
            reinterpret_cast<CUnkReleased*>(m_object)->ReleaseInPlace();
        }
    }

    CTriggerInformant* m_object; // 0x00
};

// The part of the class in loading_state.h that is needed here.
class CAppGameStateLoading : public CAppGameState {
public:
    void Unk0x0040eb30(CUnkPlayStep* p_step);

    CDaviRCPtr<CDaviGameState> ParentCopy() const { return m_parent; }
    CAppGameStateGame* Game()
    {
        if (!m_game) {
            m_game = dynamic_cast<CAppGameStateGame*>(ParentCopy().Get());
        }
        return m_game;
    }

    int m_unk0x2c;
    int m_unk0x30;
    CAppGameStateGame* m_game; // 0x34
};

// This is a function only for the match, found by trying: with the member itself in its place the registers after it differ.
static inline CUnkCinemaMaker* Maker(CUnkPlayStep* p_step)
{
    return reinterpret_cast<CUnkCinemaMaker*>(p_step->m_app);
}

// The types of vehicles get their name as a void*. Through a reference, the address is taken after the string is made.
static inline void* Name(const DaviString& p_name)
{
    return const_cast<DaviString*>(&p_name);
}

// The row of the track of a mission. STRONGLY SUPPORTED: the property at 0x1c of the row of the mission points to it.
// 0x004db2f0 returns what that property holds at 0x14, and the name at 0x1c of that is then opened in "Tracks", as 0x0040e8b0
// does by way of the table. SectionCount is the name that 0x004db2f0 has in our symbols, because the linker folded the two.
static inline CUnkTrackRow* TrackOf(CUnkTables& p_tables, int p_mission)
{
    CUnkMissionRow* row =
        static_cast<CUnkMissionRow*>(CUnkRowOf<CUnkPointerByDeleteThis>::Get(p_tables.m_missions, p_mission));
    return reinterpret_cast<CUnkTrackRow*>((*reinterpret_cast<CDaviIniFile**>(row->m_unk0x1c))->SectionCount());
}

// Three of the types read the file of the track, and that of the dedicated objects reads the settings of the game. At the
// end it goes through the changes of environment maps that the type of the graphical vehicles has read. Where 0x24 of the
// new picture is set, the picture of the director of films comes in its place; when that one cannot be used, the change
// loses its flag at 0x1d.
// FUNCTION: KNIGHTRIDER 0x0040eb30
void CAppGameStateLoading::Unk0x0040eb30(CUnkPlayStep* p_step)
{
    CUnkItemSink* level = reinterpret_cast<CUnkItemSink*>(Game()->m_triggers);
    CUnkPlayApp* app = p_step->m_app;
    CUnkTables& tables = app->m_setup->m_tables;
    int mission = *reinterpret_cast<const int*>(&app->m_setup->m_unk0x6c[0x8c - 0x6c]);
    DaviString path(*static_cast<DaviString*>(TrackOf(tables, mission)->m_file->Unk0x0043fcc0()));
    path = reinterpret_cast<CUnk0x004844c0*>(app)->Unk0x004844c0(path, "Tracks");
    CDaviRCPtr<CDaviIniFile> file = CDaviIniFileSystem::Default()->OpenCounted(path);
    level->Unk0x004b5470(reinterpret_cast<int>(new CDaviGameObjectSunType));
    level->Unk0x004b5470(reinterpret_cast<int>(new CDaviGameObjectCoronaType));
    level->Unk0x004b5470(reinterpret_cast<int>(new CDaviRaceChunkDelimiterType));
    level->Unk0x004b5470(reinterpret_cast<int>(new CDaviGameObjectWaypointType));
    level->Unk0x004b5470(reinterpret_cast<int>(new CDaviGameObjectWithPhysicsType));
    level->Unk0x004b5470(reinterpret_cast<int>(new CDaviGameObjectStartPositionType));
    level->Unk0x004b5470(reinterpret_cast<int>(new CVehicleDetectionPhantomObjectType));
    level->Unk0x004b5470(reinterpret_cast<int>(new CDaviGameObjectWithVehiclePhysicsWheelType));
    level->Unk0x004b5470(reinterpret_cast<int>(new CKittVehicleType(Name("CKittVehicle"))));
    level->Unk0x004b5470(reinterpret_cast<int>(new CGeneralVehicleType(Name("CGeneralVehicle"))));
    level->Unk0x004b5470(reinterpret_cast<int>(new CDaviGameObjectDummyType("VehicleDriverType")));
    Unk0x004e93b0(level);
    DaviString sky = reinterpret_cast<CDaviSettingList*>(file.Get())
                         ->Unk0x004dc210("SkyBox")
                         ->Unk0x004dca10("Filename", "Skybox_track01.nif")
                         ->Unk0x004dd850();
    CDaviGameObjectSkyBoxType* skyBox = new CDaviGameObjectSkyBoxType(sky);
    skyBox->m_settings.Unk0x004bcf20(file.Get());
    level->Unk0x004b5470(reinterpret_cast<int>(skyBox));
    level->Unk0x004b5470(reinterpret_cast<int>(new CGOTargetType));
    level->Unk0x004b5470(reinterpret_cast<int>(new CStaticCameraTargetType));
    level->Unk0x004b5470(reinterpret_cast<int>(new CStaticCameraType));
    level->Unk0x004b5470(reinterpret_cast<int>(new CMovieCameraTriggerType));
    CParticleSystemType* particles = new CParticleSystemType(0);
    reinterpret_cast<CUnkParticleSettings*>(particles)->Unk0x004e7af0(reinterpret_cast<CDaviIniDiskFile*>(file.Get()));
    level->Unk0x004b5470(reinterpret_cast<int>(particles));
    level->Unk0x004b5470(reinterpret_cast<int>(new CVehicleType(Name("Vehicle"))));
    level->Unk0x004b5470(reinterpret_cast<int>(new CGOLanternType));
    level->Unk0x004b5470(reinterpret_cast<int>(new CDaviGameObjectSkidMarkType));
    level->Unk0x004b5470(reinterpret_cast<int>(new CDaviGameObjectWaterType));
    level->Unk0x004b5470(reinterpret_cast<int>(new CDaviGameObjectTriggerType("Trigger")));
    level->Unk0x004b5470(reinterpret_cast<int>(new CDaviRaceGameObjectAnimationType));
    level->Unk0x004b5470(reinterpret_cast<int>(new CDaviGameObjectSPOStartEndType));
    level->Unk0x004b5470(reinterpret_cast<int>(new CDaviGameObjectSPOSimWaitType));
    CUnkInformantPointer informant(new CTriggerInformant);
    CAppGameObjectDedicatedType* dedicated = new CAppGameObjectDedicatedType(informant.m_object);
    dedicated->Unk0x0052a490(
        reinterpret_cast<CDaviIniFile*>(reinterpret_cast<CUnk0x00483ec0*>(p_step->m_app)->Unk0x00483ec0()));
    level->Unk0x004b5470(reinterpret_cast<int>(dedicated));
    level->Unk0x004b5470(reinterpret_cast<int>(new CGOTogglePresenceType(informant.m_object)));
    level->Unk0x004b5470(reinterpret_cast<int>(new CGOHullType));
    level->Unk0x004b5470(reinterpret_cast<int>(new CGOTimeControllerAnimationType));
    level->Unk0x004b5470(reinterpret_cast<int>(new CEnvironmentalSoundTriggerType));
    level->Unk0x004b5470(reinterpret_cast<int>(new CDaviGameObjectPlayerTriggerType("PlayerTrigger")));
    level->Unk0x004b5470(reinterpret_cast<int>(new CDaviGameObjectDestinationTriggerType("DestinationTrigger")));
    level->Unk0x004b5470(reinterpret_cast<int>(new CGOSpecialZoneTriggerType));
    level->Unk0x004b5470(reinterpret_cast<int>(new CGOSoundTriggerType));
    level->Unk0x004b5470(reinterpret_cast<int>(new CDGOTriggerVehicleRespawnType("TriggerVehicleRespawn")));
    level->Unk0x004b5470(reinterpret_cast<int>(new CGOSafepointTriggerType));
    level->Unk0x004b5470(reinterpret_cast<int>(new CAICheapTrafficVehicleType));
    level->Unk0x004b5470(reinterpret_cast<int>(new CGOCustomTrafficControllerType));
    level->Unk0x004b5470(reinterpret_cast<int>(new CGOMineType));
    level->Unk0x004b5470(reinterpret_cast<int>(new CGOSpawnerType));
    level->Unk0x004b5470(reinterpret_cast<int>(new CGOPopUpMarkerType));
    level->Unk0x004b5470(reinterpret_cast<int>(new CDaviGameObjectPlaceHolderType));
    level->Unk0x004b5470(reinterpret_cast<int>(new CGOControllerType));
    level->Unk0x004b5470(reinterpret_cast<int>(new CDaviGameObjectCollisionFilterType));
    level->Unk0x004b5470(reinterpret_cast<int>(new CGOControllerChopperType));
    level->Unk0x004b5470(reinterpret_cast<int>(new CBattleVehicleType(Name("CBattleVehicle"))));
    level->Unk0x004b5470(reinterpret_cast<int>(new CRecordedVehicleType(Name("CRecordedVehicle"))));
    level->Unk0x004b5470(reinterpret_cast<int>(new CPlayedBackVehicleType(Name("CPlayedBackVehicle"))));
    level->Unk0x004b5470(reinterpret_cast<int>(new CDaviGameObjectIntroCameraAnimationType));
    CDaviGameObjectGraphicalVehicleType* graphics = new CDaviGameObjectGraphicalVehicleType;
    CUnkLoadingStart start(*p_step, level, this);
    graphics->Unk0x005035b0(
        file.Get(), reinterpret_cast<CUnkRaceContext*>(&start));
    level->Unk0x004b5470(reinterpret_cast<int>(graphics));
    CDaviGameObjectCinematicDirectorType* director =
        new CDaviGameObjectCinematicDirectorType(Maker(p_step));
    level->Unk0x004b5470(reinterpret_cast<int>(director));
    for (int i = 0; i < graphics->m_modifierCount; i++) {
        CEnvMapModifier* modifier = graphics->m_modifiers[i];
        if (modifier->m_picture->m_unk0x24) {
            if (director->m_usable) {
                // Get() was found by trying: with the pointer itself the registers of the whole function are others.
                modifier->m_picture = director->m_picture.Get();
            }
            else {
                modifier->m_unk0x1d = false;
            }
        }
    }
}

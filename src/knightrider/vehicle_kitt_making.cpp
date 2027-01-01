// Making KITT. CONFIRMED: 0x0042c690 is at 0x34 of the vtable of CKittVehicleType (0x0060f63c), where CGeneralVehicleType has
// 0x00421f80 (vehicle_general_making.cpp), and it casts the vehicle to CKittVehicle. CKittVehicleType, CKittVehicle,
// CVehicleType, its CCreateArgs, CVehicle, CAppTargetTracker, CKittBoardComputer, CAppMissionCompiler and Daemon::CArgument are
// the game's names (from its RTTI), and the words of the settings are its texts; the other names are ours.
// This file has to be linked after davi_menu_animation.cpp and mission_compiler.cpp, for the reason that
// vehicle_general_making.cpp gives, and after array_member_destructors.cpp (see CAppTargetTracker below), so its name has to
// sort after theirs.

#define DAVI_RC_CALLS_RELEASE
#define DAVI_RC_CALLS_DELETE_THIS
#define DAVI_RC_CALLS_BASE_CONSTRUCTOR
#include "davi_array.h"
#include "davi_memory.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "mission_compiler.h"

// As in vehicle_general_making.cpp. Found by trying: with 2 the placement new of the sounds is a call.
#pragma inline_depth(3)

class CDaviIniFile;

// Counted in the engine's own way: it goes when the last pointer goes.
class CDaviGameState {
public:
    virtual ~CDaviGameState();

    // Returns the count: the original tests a copy of it (0x0042d221 and on). Found by trying, as in
    // effect_collect_and_labels.cpp.
    int Drop() { return --m_refs; }
    void Release()
    {
        if (Drop() == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// The node that the vehicle is made for.
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other); // 0x004b4340, game_state_tree.cpp
    ~CDaviRCPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CDaviGameState* m_object; // 0x00
};

// What a script is called with: here a number.
namespace Daemon {
class CArgument : public CDaviRC {
public:
    CArgument(float p_value) : m_unk0x08(3) { m_unk0x10 = p_value; }
    virtual ~CArgument(); // 0x00556730

    int m_unk0x08;        // 0x08: the kind
    DaviString m_unk0x0c; // 0x0c
    float m_unk0x10;      // 0x10
};
}

class CUnkScriptCompilerBox {
public:
    void Unk0x00556910(const Daemon::CArgument& p_argument); // mission_compiler.cpp: sets the value
};

// A value that the scripts can read.
class CUnkScript : public CDaviRC {
public:
    int m_unk0x08;
    CUnkScriptCompilerBox m_value; // 0x0c
};

// The same as CDaviRC::Release, put in place.
class CUnkReleasedHere : public CDaviRC {
public:
    void ReleaseInPlace()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }
};

// A counted pointer that releases what it held in place.
template <class T>
class CUnkHeld {
public:
    void operator=(T* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            static_cast<CUnkReleasedHere*>(static_cast<CDaviRC*>(m_object))->ReleaseInPlace();
        }
        m_object = p_object;
    }
    T* operator->() const { return m_object; }

    T* m_object; // 0x00
};

class CUnkChunkScripts {
public:
    CUnkScript* Unk0x005560b0(void* p_object, void* p_list, const DaviString& p_key); // played_back_vehicle_factory.cpp
};

class CUnkMarked;

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_value); // leaf_methods_assignments.cpp: holds it
};

// A number of the mission for each difficulty, as in mission_difficulty.cpp.
struct CUnkScriptValueFormula {
    float Unk0x004665b0();
};

class CUnk0x0043fcc0 {
public:
    void* Unk0x0043fcc0(); // trivial_methods.cpp
};

struct CUnkScriptDifficulty {
    char m_unk0x00[0x18];
    CUnkScriptValueFormula* m_easy;   // 0x18
    CUnkScriptValueFormula* m_medium; // 0x1c
    CUnkScriptValueFormula* m_hard;   // 0x20
    CUnk0x0043fcc0* m_name;           // 0x24
};

class CFixedProperty : public CDaviRC {};

class CUnkPropertyRef1 : public CDaviRCPtr<CFixedProperty> {};

class CUnk0x0043fc60 {
public:
    CUnkPropertyRef1 Unk0x0043fc60(int p_index); // form_player_list.cpp: the row at that place

    unsigned int Count()
    {
        return static_cast<unsigned int*>(reinterpret_cast<CUnk0x0043fcc0*>(this)->Unk0x0043fcc0())[1];
    }
};

struct CUnkTuneApp {
    char m_unk0x00[0x70];
    CUnk0x0043fc60* m_numbers; // 0x70
    char m_unk0x74[0x90 - 0x74];
    int m_difficulty; // 0x90
};

class CUnk0x00483ec0 {
public:
    CDaviSettingList* Unk0x00483ec0(); // hundred_byte_methods.cpp

    // As in vehicle_general_making.cpp.
    __forceinline CUnkChunkScripts* Compiler()
    {
        if (!m_compiler) {
            reinterpret_cast<CUnk0x004c5b50*>(&m_compiler)
                ->Unk0x004c5b50(reinterpret_cast<CUnkMarked*>(new CAppMissionCompiler));
            bool messages = Unk0x00483ec0()
                                ->Unk0x004dc210("DaemonCompiler")
                                ->Unk0x004dca10("GenerateEventMessages", "0")
                                ->Unk0x004dd850()
                                .ToBool();
            if (messages) {
                reinterpret_cast<char*>(m_compiler)[0x74] = 1;
            }
            else {
                reinterpret_cast<char*>(m_compiler)[0x74] = 0;
            }
        }
        return reinterpret_cast<CUnkChunkScripts*>(m_compiler);
    }

    char m_unk0x00[0x3ac];
    CUnkTuneApp* m_app;  // 0x3ac
    CDaviRC* m_compiler; // 0x3b0: a CAppMissionCompiler, a counted pointer
};

// Makes or finds the value of this name for the scripts. Found by trying: as a function, so that both texts are made before the
// compiler is looked up, the key first (0x0042c90f).
static __forceinline CUnkScript* ScriptValue(
    CUnk0x00483ec0* p_application, void* p_object, const DaviString& p_owner, const DaviString& p_key)
{
    return p_application->Compiler()->Unk0x005560b0(p_object, const_cast<DaviString*>(&p_owner), p_key);
}

struct CUnkRaceContext {
    // A function only for the match, as in vehicle_general_making.cpp.
    CUnk0x00483ec0* Application() const { return m_application; }

    char m_unk0x00[0x08];
    CUnk0x00483ec0* m_application; // 0x08
};

struct IniUse;
struct IniEntry;
struct IniSection;

// The linker kept one copy of equal constructors, the one of ini_statistics.cpp (0x004a8570): it is declared here.
template <>
DaviArray<IniUse*>::DaviArray();

// So are the growing of a row of four bytes (0x0043bd00) and the number of places it then gets (0x0052ef10), both of
// ini_file.cpp. Only with the whole class declared the compiler calls them.
template <>
class DaviArray<IniEntry*> {
public:
    void Reserve(int p_capacity);
};

template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const;
};

// The targets that KITT can look at: CUnkScriptTargets of mission_compiler.cpp, and CAppTargetTracker of briefing_targets.cpp.
// 0x20 bytes: CONFIRMED by the `push 0x20` at 0x0042c86a, before its constructor in place.
// The destructor that the compiler writes for it here does not release the targets, and the original's (0x004efd90) does. The
// linker keeps the one of array_member_destructors.cpp, because that file comes first.
// VTABLE: KNIGHTRIDER 0x0060f678
class CAppTargetTracker : public CDaviRC {
public:
    CAppTargetTracker() : m_current(-1), m_scanned(-1), m_unk0x1c(0) {}

    DaviArray<IniUse*> m_targets; // 0x08: counted pointers to CTarget in briefing_targets.cpp
    int m_current;                // 0x14
    int m_scanned;                // 0x18: the last one that was scanned
    int m_unk0x1c;
};

class CKittBoardComputer : public CDaviRC {
public:
    CKittBoardComputer(); // kitt_board_computer.cpp

    char m_unk0x08[0x5c - 0x08];
};

struct CUnkSoundHandle {
    CUnkSoundHandle() {}
    CUnkSoundHandle(const CUnkSoundHandle& p_other) : m_sound(p_other.m_sound) {}

    void* m_sound;
};

class CUnk0x004cbf90 {
public:
    CUnk0x004cbf90(void* p_value); // table_lookups.cpp

    void* m_value;
};

class CUnk0x004d2870 {
public:
    CUnkSoundHandle Unk0x004d2ba0(const DaviString& p_name, void* p_owner, int p_unk); // sound_settings.cpp
};

extern CUnk0x004d2870* g_unk0x0065b5f4; // small_calls.cpp: the sounds

// The sounds of one wheel. The original grows it through the code of the rows of the ini file, which the linker shares between
// types of the same size.
class CUnkWheelSounds {
public:
    __forceinline void Add(const CUnkSoundHandle& p_sound)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<IniEntry*>*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        new (m_items + m_count) CUnkSoundHandle(p_sound);
        m_count++;
    }
    __forceinline void AddNamed(const DaviString& p_name)
    {
        CUnk0x004d2870* sounds = g_unk0x0065b5f4;
        Add(sounds->Unk0x004d2ba0(p_name, CUnk0x004cbf90(0).m_value, 0));
    }

    CUnkSoundHandle* m_items; // 0x00
    int m_count;              // 0x04
    int m_capacity;           // 0x08
};

extern int g_unk0x0065cc48; // node_fading.cpp: the type of the property

struct CUnkNiType {
    const char* m_name;
    const CUnkNiType* m_base;
};

// As in node_fading.cpp: LIKELY how see-through a node is.
class CUnkFadeProperty {
public:
    virtual ~CUnkFadeProperty();
    virtual const CUnkNiType* V04() const;

    CUnkFadeProperty();
    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }
    bool IsKindOf(const void* p_type) const
    {
        for (const CUnkNiType* type = V04(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }
    void SetValue(float p_value)
    {
        m_value = p_value;
        m_changes++;
    }

    int m_refs; // 0x04
    char m_unk0x08[0x50 - 0x08];
    float m_value; // 0x50
    int m_changes; // 0x54
    int m_unk0x58;
};

inline CUnkFadeProperty* Cast(const void* p_type, CUnkFadeProperty* p_object)
{
    return p_object ? (p_object->IsKindOf(p_type) ? p_object : 0) : 0;
}

class CUnkFadePointer {
public:
    CUnkFadePointer(const CUnkFadePointer& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    void operator=(CUnkFadeProperty* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_object;
    }

    CUnkFadeProperty* m_object; // 0x00
};

class CUnkPlainCounted {
public:
    virtual ~CUnkPlainCounted();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkCarriedSet {
public:
    void Unk0x0043b270(CDaviRCPtr<CUnkPlainCounted> p_value); // leaf_methods_three.cpp: adds it

    void* m_item;
    void* m_next;
};

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b1f0();
};

struct CUnkWalkControl;

class CUnkWalkThing {
public:
    CUnkWalkControl* Unk0x0056ae80(int p_kind);
};

class CUnkFadedNode : public CUnkPlainCounted {
public:
    CUnkFadeProperty* Property(int p_kind)
    {
        return reinterpret_cast<CUnkFadeProperty*>(reinterpret_cast<CUnkWalkThing*>(this)->Unk0x0056ae80(p_kind));
    }

    char m_unk0x08[0xbc - 0x08];
    CUnkCarriedSet m_set; // 0xbc
};

class CUnk0x00430020 {
public:
    void Unk0x00430020(int p_unk); // trivial_methods.cpp
};

class CUnk0x00430030 {
public:
    void Unk0x00430030(int p_unk); // trivial_methods.cpp
};

class CUnkCar {
public:
    void Unk0x0042d6a0(); // car_systems_setup.cpp: the ski mode, the down force and the turbo boost
};

struct CUnkWheelBody {
    // A function only for the match: the original reads 0x12c again after the comparison.
    float MaxSpeed() const { return m_maxSpeed; }
    void SetTopSpeed(float p_speed) { m_topSpeed = p_speed < MaxSpeed() ? p_speed : MaxSpeed(); }

    char m_unk0x00[0x124];
    float m_topSpeed; // 0x124
    char m_unk0x128[0x12c - 0x128];
    float m_maxSpeed; // 0x12c
    char m_unk0x130[0x160 - 0x130];
    float m_unk0x160;
    char m_unk0x164[0x1c0 - 0x164];
    float m_unk0x1c0;
};

struct CUnkWheelHolder {
    char m_unk0x00[0x14];
    CUnkWheelBody* m_body; // 0x14
};

// The game's name (RTTI): 0x0050fa90 keeps at 0x274 what the vehicle makes at 0x68 of its table, for KITT 0x0050fcc0.
class CVehicleCollisionHandler {
public:
    char m_unk0x00[0x25c];
    float m_damageFactor; // 0x25c: the strength of a hit times this is added to the damage (0x0050b4b0)
};

class CVehicle {
public:
    virtual ~CVehicle();
};

class CKittVehicle : public CVehicle {
public:
    typedef void (CUnk0x00430020::*SetFirst)(float p_value);
    typedef void (CUnk0x00430030::*SetSecond)(float p_value);

    CUnkFadedNode* Node() const { return m_hasNode ? m_node : 0; }
    void ScaleDamage(CUnkScriptValueFormula* p_scale) { m_collisions->m_damageFactor *= p_scale->Unk0x004665b0(); }
    void SetDamage(float p_damage) { m_damage->m_value.Unk0x00556910(Daemon::CArgument(p_damage)); }
    // The two functions are declared with a whole number where they are written, but get a fraction here.
    void SetUnk0x580(float p_value)
    {
        (reinterpret_cast<CUnk0x00430020*>(this)->*reinterpret_cast<SetFirst>(&CUnk0x00430020::Unk0x00430020))(p_value);
    }
    void SetUnk0x584(float p_value)
    {
        (reinterpret_cast<CUnk0x00430030*>(this)->*reinterpret_cast<SetSecond>(&CUnk0x00430030::Unk0x00430030))(p_value);
    }

    char m_unk0x04[0x94 - 0x04];
    bool m_hasNode;        // 0x94
    CUnkFadedNode* m_node; // 0x98
    char m_unk0x9c[0xc4 - 0x9c];
    CUnkWheelHolder* m_holder; // 0xc4
    char m_unk0xc8[0x274 - 0xc8];
    CVehicleCollisionHandler* m_collisions; // 0x274
    char m_unk0x278[0x3b8 - 0x278];
    float m_limitRatio;   // 0x3b8
    float m_fullTopSpeed; // 0x3bc: the top speed in super pursuit mode
    float m_limitedSpeed; // 0x3c0: and without it
    char m_unk0x3c4[0x3f8 - 0x3c4];
    float m_doneTime; // 0x3f8
    char m_unk0x3fc[0x490 - 0x3fc];
    CUnkFadePointer m_fading;                     // 0x490
    CUnkHeld<CKittBoardComputer> m_boardComputer; // 0x494
    CUnkHeld<CAppTargetTracker> m_targets;        // 0x498
    char m_unk0x49c[0x508 - 0x49c];
    float m_roadSteps; // 0x508
    float m_nearChunk; // 0x50c
    int m_stepsAhead;  // 0x510
    CUnkWheelSounds m_wheelSounds[4]; // 0x514: for each wheel, one sound for each kind of ground
    char m_unk0x544[0x554 - 0x544];
    CUnkHeld<CUnkScript> m_lastNamedZone; // 0x554
    CUnkHeld<CUnkScript> m_location;      // 0x558
    CUnkHeld<CUnkScript> m_damage;        // 0x55c
};

// Holds a node for as long as it is used.
class CUnkNodePointer {
public:
    CUnkNodePointer(CUnkFadedNode* p_node) : m_object(p_node)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkNodePointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkFadedNode* m_object; // 0x00
};

struct CUnkVehicleSettings;
class CUnkMadeVehicle;

class CVehicleType {
public:
    class CCreateArgs;

    // vehicle_factory.cpp
    CUnkMadeVehicle* Unk0x0050f350(
        CUnkVehicleSettings* p_settings, CUnkRaceContext* p_context, CDaviRCPtr<CDaviGameState> p_state, int p_unk);
};

class CKittVehicleType : public CVehicleType {
public:
    CVehicle* Unk0x0042c690(CVehicleType::CCreateArgs* p_args, CUnkRaceContext* p_context, CDaviRCPtr<CDaviGameState> p_state,
        CDaviIniFile* p_settings);
};

// Makes the vehicle and what only KITT has: the limit of its speed, the systems of 0x0042d6a0, the targets, the board computer,
// the three values that the mission scripts can read, and the sounds of its wheels. The damage starts at 0. When the table at
// 0x70 has a row "KittDamageTolerance", its number for the difficulty multiplies what a hit counts for. So the setting is called
// tolerance, but a higher number gives more damage (0x0050b4b0).
// As in the original, the cast is not tested, and neither is the node at the end: both are used at once.
// FUNCTION: KNIGHTRIDER 0x0042c690
CVehicle* CKittVehicleType::Unk0x0042c690(CVehicleType::CCreateArgs* p_args, CUnkRaceContext* p_context,
    CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_settings)
{
    CKittVehicle* vehicle = dynamic_cast<CKittVehicle*>(
        reinterpret_cast<CVehicle*>(Unk0x0050f350(reinterpret_cast<CUnkVehicleSettings*>(p_args), p_context, p_state,
            reinterpret_cast<int>(p_settings))));
    vehicle->m_limitRatio = p_context->Application()->Unk0x00483ec0()
                                ->Unk0x004dc210("SuperPursuitMode")
                                ->Unk0x004dca10("LimitRatio", "0.8")
                                ->Unk0x004dd850()
                                .ToFloat();
    vehicle->m_doneTime = p_context->Application()->Unk0x00483ec0()
                              ->Unk0x004dc210("Scanning")
                              ->Unk0x004dca10("DelayAfterScanning", "3.0")
                              ->Unk0x004dd850()
                              .ToFloat();
    reinterpret_cast<CUnkCar*>(vehicle)->Unk0x0042d6a0();
    vehicle->m_fullTopSpeed = vehicle->m_holder->m_body->m_topSpeed;
    vehicle->m_limitedSpeed = vehicle->m_fullTopSpeed * vehicle->m_limitRatio;
    vehicle->m_holder->m_body->SetTopSpeed(vehicle->m_limitedSpeed);

    CUnk0x00483ec0* application = p_context->Application();
    CUnkTuneApp* app = application->m_app;
    int difficulty = app->m_difficulty;
    for (unsigned int i = 0; i < app->m_numbers->Count(); i++) {
        CUnkScriptDifficulty* number =
            reinterpret_cast<CUnkScriptDifficulty*>(app->m_numbers->Unk0x0043fc60(i).Get());
        if (strcmpi(static_cast<DaviString*>(number->m_name->Unk0x0043fcc0())->Text(), "KittDamageTolerance") == 0) {
            switch (difficulty) {
            case 0:
                vehicle->ScaleDamage(number->m_easy);
                break;
            case 1:
                vehicle->ScaleDamage(number->m_medium);
                break;
            case 2:
                vehicle->ScaleDamage(number->m_hard);
                break;
            }
            break;
        }
    }

    vehicle->m_targets = new CAppTargetTracker;
    vehicle->m_boardComputer = new CKittBoardComputer;
    vehicle->m_lastNamedZone = ScriptValue(application, vehicle, "Kitt", "lastNamedZone");
    vehicle->m_location = ScriptValue(application, vehicle, "Kitt", "location");
    vehicle->m_damage = ScriptValue(application, vehicle, "Kitt", "damage");
    vehicle->SetDamage(0.0f);
    vehicle->SetUnk0x580(vehicle->m_holder->m_body->m_unk0x160);
    vehicle->SetUnk0x584(vehicle->m_holder->m_body->m_unk0x1c0);

    for (int wheel = 0; wheel < 4; wheel++) {
        vehicle->m_wheelSounds[wheel].AddNamed("SDMAT0");
        vehicle->m_wheelSounds[wheel].AddNamed("SDMAT1");
        vehicle->m_wheelSounds[wheel].AddNamed("SDMAT2");
        vehicle->m_wheelSounds[wheel].AddNamed("SDMAT3");
        vehicle->m_wheelSounds[wheel].AddNamed("SDMAT4");
        vehicle->m_wheelSounds[wheel].AddNamed("SDMAT5");
        vehicle->m_wheelSounds[wheel].AddNamed("SDMAT6");
        vehicle->m_wheelSounds[wheel].AddNamed("SDMAT7");
    }

    vehicle->m_roadSteps = static_cast<float>(p_context->Application()->Unk0x00483ec0()
                                                  ->Unk0x004dc210("HUD_TargetView")
                                                  ->Unk0x004dca10("ChunkIndexDistanceTreshold", "10")
                                                  ->Unk0x004dd850()
                                                  .ToInt());
    vehicle->m_nearChunk = p_context->Application()->Unk0x00483ec0()
                               ->Unk0x004dc210("HUD_TargetView")
                               ->Unk0x004dca10("RoadDistanceTreshold", "250")
                               ->Unk0x004dd850()
                               .ToFloat();
    vehicle->m_stepsAhead = p_context->Application()->Unk0x00483ec0()
                                ->Unk0x004dc210("HUD_TargetView")
                                ->Unk0x004dca10("NrOfChunksToLookFurther", "5")
                                ->Unk0x004dd850()
                                .ToInt();

    CUnkNodePointer node(vehicle->Node());
    vehicle->m_fading = Cast(&g_unk0x0065cc48, node.m_object->Property(3));
    if (!vehicle->m_fading.m_object) {
        vehicle->m_fading = new CUnkFadeProperty;
    }
    vehicle->m_fading.m_object->SetValue(1.0f);
    node.m_object->m_set.Unk0x0043b270(reinterpret_cast<CDaviRCPtr<CUnkPlainCounted>&>(vehicle->m_fading));
    reinterpret_cast<CUnkSceneNodeTimer*>(node.m_object)->Unk0x0056b1f0();
    return vehicle;
}

// Making a vehicle that the mission scripts can ask about. CGeneralVehicleType, CGeneralVehicle, CVehicleType, their
// CCreateArgs, CVehicle, CAppMissionCompiler and Daemon::CArgument are the game's names (from its RTTI), and the names of the
// values are its texts; the other names are ours.
// This file has to be linked after davi_menu_animation.cpp and mission_compiler.cpp, so its name has to sort after theirs:
// the linker keeps the first constructor of CDaviRC (0x00422330) and the first deleting destructor of CArgument
// (0x00422340), and those made here differ. That of the original frees through DaviMemory (0x004dde40).

#define DAVI_RC_CALLS_RELEASE
#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "mission_compiler.h"

// Found by trying, together with SetDamage below: with this depth the constructor of CDaviRC is a call, as in the original.
#pragma inline_depth(2)

// GLOBAL: KNIGHTRIDER 0x00633410
// ??_R0?AVCCreateArgs@CGeneralVehicleType@@@8

// GLOBAL: KNIGHTRIDER 0x006333e8
// ??_R0?AVCCreateArgs@CVehicleType@@@8

// GLOBAL: KNIGHTRIDER 0x006347e8
// ??_R0?AVCGeneralVehicle@@@8

class CDaviGameState;
class CDaviIniFile;

// The release that the linker kept for this kind of pointer (target_settings.cpp).
class CUnkHullPartPtr {
public:
    ~CUnkHullPartPtr(); // 0x00490a00

    void* m_object;
};

// The node that the vehicle is made for.
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other); // 0x004b4340, game_state_tree.cpp
    ~CDaviRCPtr() { reinterpret_cast<CUnkHullPartPtr*>(this)->~CUnkHullPartPtr(); }

    CDaviGameState* m_object; // 0x00
};

// What a script is called with: here a number. The others are in mission_compiler.cpp and static_pointers_552ea0.cpp.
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
    // The same as CDaviRC::Release, put in place.
    void ReleaseInPlace()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }

    int m_unk0x08;
    CUnkScriptCompilerBox m_value; // 0x0c
};

// The original releases the old value in place for the first of the four, and with a call for the others.
class CUnkScriptPtr {
public:
    void SetInPlace(CUnkScript* p_script)
    {
        if (p_script) {
            p_script->AddRef();
        }
        if (m_object) {
            m_object->ReleaseInPlace();
        }
        m_object = p_script;
    }
    void Set(CUnkScript* p_script)
    {
        if (p_script) {
            p_script->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_script;
    }

    CUnkScript* m_object; // 0x00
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

class CUnk0x00483ec0 {
public:
    CDaviSettingList* Unk0x00483ec0(); // render_options.cpp
    CDaviRC* Unk0x00422370();          // mission_compiler_getter.cpp: the same as Compiler

    // As in played_back_vehicle_factory.cpp.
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

    char m_unk0x00[0x3b0];
    CDaviRC* m_compiler; // 0x3b0: a CAppMissionCompiler, a counted pointer
};

struct CUnkRaceContext {
    // A function only for the match, as in vehicle_making.h: with the member itself the last call below differs.
    CUnk0x00483ec0* Application() const { return m_application; }

    char m_unk0x00[0x08];
    CUnk0x00483ec0* m_application; // 0x08
};

class CUnkDownForceUser {
public:
    void Unk0x00422560(); // leaf_methods_three.cpp
};

class CVehicle {
public:
    virtual ~CVehicle();
};

class CGeneralVehicle : public CVehicle {
public:
    void SetDamage(float p_damage) { m_damage.m_object->m_value.Unk0x00556910(Daemon::CArgument(p_damage)); }

    char m_unk0x04[0x3b8 - 0x04];
    CUnkScriptPtr m_lastNamedZone; // 0x3b8
    CUnkScriptPtr m_location;      // 0x3bc
    CUnkScriptPtr m_damage;        // 0x3c0
    CUnkScriptPtr m_lapCount;      // 0x3c4
};

struct CUnkVehicleSettings;
class CUnkMadeVehicle;

class CVehicleType {
public:
    class CCreateArgs {
    public:
        virtual ~CCreateArgs();

        char m_unk0x04[0x64 - 0x04];
    };

    // vehicle_factory.cpp
    CUnkMadeVehicle* Unk0x0050f350(
        CUnkVehicleSettings* p_settings, CUnkRaceContext* p_context, CDaviRCPtr<CDaviGameState> p_state, int p_unk);
};

class CGeneralVehicleType : public CVehicleType {
public:
    class CCreateArgs : public CVehicleType::CCreateArgs {
    public:
        DaviString m_unk0x64; // 0x64: LIKELY the name that the scripts give the vehicle (0x005560b0 gets it)
    };

    CVehicle* Unk0x00421f80(CVehicleType::CCreateArgs* p_args, CUnkRaceContext* p_context, CDaviRCPtr<CDaviGameState> p_state,
        CDaviIniFile* p_settings);
};

// Makes the vehicle and the four values of it that the scripts can read. The damage starts at 0.
// As in the original, neither cast is tested: the name is read at 0x64 of its result, and the vehicle is used at once.
// FUNCTION: KNIGHTRIDER 0x00421f80
CVehicle* CGeneralVehicleType::Unk0x00421f80(CVehicleType::CCreateArgs* p_args, CUnkRaceContext* p_context,
    CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_settings)
{
    DaviString* name = &dynamic_cast<CCreateArgs*>(p_args)->m_unk0x64;
    CGeneralVehicle* vehicle = dynamic_cast<CGeneralVehicle*>(
        reinterpret_cast<CVehicle*>(Unk0x0050f350(reinterpret_cast<CUnkVehicleSettings*>(p_args), p_context, p_state,
            reinterpret_cast<int>(p_settings))));
    reinterpret_cast<CUnkDownForceUser*>(vehicle)->Unk0x00422560();
    vehicle->m_lastNamedZone.SetInPlace(
        p_context->Application()->Compiler()->Unk0x005560b0(vehicle, name, "lastNamedZone"));
    vehicle->m_location.Set(p_context->Application()->Compiler()->Unk0x005560b0(vehicle, name, "location"));
    vehicle->m_damage.Set(p_context->Application()->Compiler()->Unk0x005560b0(vehicle, name, "damage"));
    vehicle->SetDamage(0.0f);
    vehicle->m_lapCount.Set(reinterpret_cast<CUnkChunkScripts*>(p_context->Application()->Unk0x00422370())
                                ->Unk0x005560b0(vehicle, name, "lapCount"));
    return vehicle;
}

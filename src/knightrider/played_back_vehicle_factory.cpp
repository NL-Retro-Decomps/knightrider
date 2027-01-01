// What makes a car that plays back a recorded drive, and ties its mission script to it. CPlayedBackVehicle,
// CVehicle and CAppMissionCompiler are the game's names (from its RTTI); the other names are ours.

#define DAVI_RC_CALLS_RELEASE
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "mission_compiler.h"

// GLOBAL: KNIGHTRIDER 0x00632468
// ??_R0?AVCVehicle@@@8

// GLOBAL: KNIGHTRIDER 0x00633118
// ??_R0?AVCPlayedBackVehicle@@@8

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

// The linker kept one copy of equal copy constructors, the one of game_state_tree.cpp: it is declared here.
template <>
CDaviRCPtr<CDaviGameState>::CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

// What the car holds is counted as a CDaviRC, but this release is in place where that of the compiler is a call.
class CUnkScript {
public:
    virtual ~CUnkScript();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CVehicle {
public:
    virtual ~CVehicle();
};

class CPlayedBackVehicle : public CVehicle {
public:
    char m_unk0x04[0x414 - 0x04];
    CDaviRCPtr<CUnkScript> m_script;  // 0x414
};

class CDaviIniFile;
struct CUnkRaceContext;

class CVehicleType {
public:
    class CCreateArgs;
};

// The function at 0x00421f80, in vehicle_general_making.cpp.
class CGeneralVehicleType : public CVehicleType {
public:
    CVehicle* Unk0x00421f80(CVehicleType::CCreateArgs* p_args, CUnkRaceContext* p_context, CDaviRCPtr<CDaviGameState> p_state,
        CDaviIniFile* p_settings);
};

class CUnkChunkScripts {
public:
    CUnkScript* Unk0x005560b0(void* p_object, void* p_list, const DaviString& p_key);
};

class CUnk0x00483ec0 {
public:
    CDaviSettingList* Unk0x00483ec0(); // render_options.cpp

    // As Unk0x00422370 in mission_compiler_getter.cpp.
    CDaviRC* Compiler()
    {
        if (!m_compiler.Get()) {
            m_compiler = reinterpret_cast<CDaviRC*>(new CAppMissionCompiler);
            bool messages = Unk0x00483ec0()
                                ->Unk0x004dc210("DaemonCompiler")
                                ->Unk0x004dca10("GenerateEventMessages", "0")
                                ->Unk0x004dd850()
                                .ToBool();
            if (messages) {
                reinterpret_cast<char*>(m_compiler.Get())[0x74] = 1;
            }
            else {
                reinterpret_cast<char*>(m_compiler.Get())[0x74] = 0;
            }
        }
        return m_compiler.Get();
    }

    char m_unk0x00[0x3b0];
    CDaviRCPtr<CDaviRC> m_compiler; // 0x3b0: a CAppMissionCompiler, held as what is counted
};

struct CUnkScriptSource {
    char m_unk0x00[0x0c];
    char m_unk0x0c[1]; // 0x0c
};

struct CUnkRaceContext {
    char m_unk0x00[0x08];
    CUnk0x00483ec0* m_application; // 0x08
};

class CPlayedBackVehicleType {
public:
    CPlayedBackVehicle* Unk0x0043a3b0(CUnkScriptSource* p_source, CUnkRaceContext* p_context,
        const CDaviRCPtr<CDaviGameState> p_state, int p_last);
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x005560b0
CUnkScript* CUnkChunkScripts::Unk0x005560b0(void* p_object, void* p_list, const DaviString& p_key)
{
    return 0;
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0043a3b0
CPlayedBackVehicle* CPlayedBackVehicleType::Unk0x0043a3b0(CUnkScriptSource* p_source, CUnkRaceContext* p_context,
    const CDaviRCPtr<CDaviGameState> p_state, int p_last)
{
    CPlayedBackVehicle* vehicle = dynamic_cast<CPlayedBackVehicle*>(
        reinterpret_cast<CGeneralVehicleType*>(this)->Unk0x00421f80(
            reinterpret_cast<CVehicleType::CCreateArgs*>(p_source),
            p_context,
            p_state,
            reinterpret_cast<CDaviIniFile*>(p_last)));
    vehicle->m_script = reinterpret_cast<CUnkChunkScripts*>(p_context->m_application->Compiler())
                            ->Unk0x005560b0(vehicle, p_source->m_unk0x0c, "chunkNr");
    return vehicle;
}

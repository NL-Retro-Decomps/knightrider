// The mission compiler's script commands. The class name is the game's (from its RTTI) and so are the
// names of the commands; the other names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "mission_compiler.h"

#include <string.h>

// What a script question answers with.
namespace Daemon {
class CArgument : public CDaviRC {
public:
    static CDaviRCPtr<CArgument> s_unk0x0065c4a8; // false
    static CDaviRCPtr<CArgument> s_unk0x0065c4ac; // true
};
}

class CUnkScriptValue {
public:
    float Unk0x00556b80();
    const DaviString& Unk0x00556bf0();
    bool Unk0x00556ab0();
    int Unk0x00556b20();
};

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
};

class CGOTogglePresence : public CDaviGameObject {
public:
    void Unk0x004363e0();
    void Unk0x00436400();
};

class CGOController : public CDaviGameObject {
public:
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
    virtual void Unk0x3c(bool p_unk);

    void Unk0x0052df60(float p_time);

    char m_unk0x04[0xcc - 0x04];
    bool m_unk0xcc; // 0xcc
};

class CUnkScriptObjective {
public:
    char m_unk0x00[0x10];
    DaviString m_unk0x10; // 0x10
};

class CUnkScriptObjectives {
public:
    char m_unk0x00[0x8];
    CUnkScriptObjective** m_unk0x08; // 0x08
    char m_unk0x0c[0x18 - 0x0c];
    int m_unk0x18; // 0x18: the one at work, or below zero
};

class CUnkScriptClock {
public:
    char m_unk0x00[0x3c];
    float m_unk0x3c; // 0x3c
};

class CVehicle {
public:
    virtual ~CVehicle();
};

class CKittVehicle : public CVehicle {
public:
    char m_unk0x04[0x494 - 0x04];
    CUnkScriptClock* m_unk0x494;      // 0x494
    CUnkScriptObjectives* m_unk0x498; // 0x498
};

class CUnkScriptPlayer {
public:
    CDaviGameObject* Unk0x004b56b0(const DaviString& p_name);

    char m_unk0x00[0xcc];
    CVehicle* m_unk0xcc; // 0xcc
};

class CUnkScriptWorld {
public:
    char m_unk0x00[0x78];
    CUnkScriptPlayer* m_unk0x78; // 0x78
};

static inline CVehicle* ScriptVehicle()
{
    return reinterpret_cast<CUnkScriptWorld*>(g_unk0x00659464)->m_unk0x78->m_unk0xcc;
}

static inline CKittVehicle* ScriptKitt()
{
    return dynamic_cast<CKittVehicle*>(ScriptVehicle());
}

// the stubs below must stay calls
#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x00556b80
float CUnkScriptValue::Unk0x00556b80()
{
    return 0.0f;
}

// STUB: KNIGHTRIDER 0x00556bf0
const DaviString& CUnkScriptValue::Unk0x00556bf0()
{
    return *reinterpret_cast<const DaviString*>(this);
}

// STUB: KNIGHTRIDER 0x00556ab0
bool CUnkScriptValue::Unk0x00556ab0()
{
    return false;
}

// STUB: KNIGHTRIDER 0x00556b20
int CUnkScriptValue::Unk0x00556b20()
{
    return 0;
}

// STUB: KNIGHTRIDER 0x004b56b0
CDaviGameObject* CUnkScriptPlayer::Unk0x004b56b0(const DaviString& p_name)
{
    return 0;
}

// STUB: KNIGHTRIDER 0x004363e0
void CGOTogglePresence::Unk0x004363e0()
{
}

// STUB: KNIGHTRIDER 0x00436400
void CGOTogglePresence::Unk0x00436400()
{
}

// STUB: KNIGHTRIDER 0x0052df60
void CGOController::Unk0x0052df60(float p_time)
{
}

// STUB: KNIGHTRIDER 0x00437ac0
int MissionCommand0x00437ac0()
{
    return 0x437ac0;
}

// STUB: KNIGHTRIDER 0x00437ae0
int MissionCommand0x00437ae0()
{
    return 0x437ae0;
}

// GLOBAL: KNIGHTRIDER 0x00635fa0
// ??_R0?AVCGOController@@@8

// FUNCTION: KNIGHTRIDER 0x00437b60
int MissionCommand0x00437b60(int p_first, int p_second, CUnkScriptValue*** p_arguments)
{
    CUnkScriptPlayer* player = reinterpret_cast<CUnkScriptWorld*>(g_unk0x00659464)->m_unk0x78;
    DaviString name = (*p_arguments)[0]->Unk0x00556bf0();
    int time = (*p_arguments)[1]->Unk0x00556b20();
    CGOController* controller = dynamic_cast<CGOController*>(player->Unk0x004b56b0(name));
    if (controller) {
        controller->Unk0x0052df60(time * 0.01f);
        controller->m_unk0xcc = true;
        controller->Unk0x3c(true);
    }
    return 0;
}

// STUB: KNIGHTRIDER 0x00437bf0
int MissionCommand0x00437bf0()
{
    return 0x437bf0;
}

// GLOBAL: KNIGHTRIDER 0x00636030
// ??_R0?AVCGOTogglePresence@@@8

// FUNCTION: KNIGHTRIDER 0x00437c90
int MissionCommand0x00437c90(int p_first, int p_second, CUnkScriptValue*** p_arguments)
{
    CUnkScriptPlayer* player = reinterpret_cast<CUnkScriptWorld*>(g_unk0x00659464)->m_unk0x78;
    DaviString name = (*p_arguments)[0]->Unk0x00556bf0();
    bool on = (*p_arguments)[1]->Unk0x00556ab0();
    CGOTogglePresence* toggle = dynamic_cast<CGOTogglePresence*>(player->Unk0x004b56b0(name));
    if (toggle) {
        if (on) {
            toggle->Unk0x004363e0();
        }
        else {
            toggle->Unk0x00436400();
        }
    }
    return 0;
}

// STUB: KNIGHTRIDER 0x00437d20
int MissionCommand0x00437d20()
{
    return 0x437d20;
}

// STUB: KNIGHTRIDER 0x00437d40
int MissionCommand0x00437d40()
{
    return 0x437d40;
}

// STUB: KNIGHTRIDER 0x00437de0
int MissionCommand0x00437de0()
{
    return 0x437de0;
}

// STUB: KNIGHTRIDER 0x00437e10
int MissionCommand0x00437e10()
{
    return 0x437e10;
}

// STUB: KNIGHTRIDER 0x00437e40
int MissionCommand0x00437e40()
{
    return 0x437e40;
}

// STUB: KNIGHTRIDER 0x00437e70
int MissionCommand0x00437e70()
{
    return 0x437e70;
}

// STUB: KNIGHTRIDER 0x00437ea0
int MissionCommand0x00437ea0()
{
    return 0x437ea0;
}

// STUB: KNIGHTRIDER 0x00437ef0
int MissionCommand0x00437ef0()
{
    return 0x437ef0;
}

// STUB: KNIGHTRIDER 0x00437f40
int MissionCommand0x00437f40()
{
    return 0x437f40;
}

// STUB: KNIGHTRIDER 0x00437f90
int MissionCommand0x00437f90()
{
    return 0x437f90;
}

// STUB: KNIGHTRIDER 0x00437fe0
int MissionCommand0x00437fe0()
{
    return 0x437fe0;
}

// STUB: KNIGHTRIDER 0x00438050
int MissionCommand0x00438050()
{
    return 0x438050;
}

// STUB: KNIGHTRIDER 0x004381a0
int MissionCommand0x004381a0()
{
    return 0x4381a0;
}

// STUB: KNIGHTRIDER 0x00438200
int MissionCommand0x00438200()
{
    return 0x438200;
}

// STUB: KNIGHTRIDER 0x004382b0
int MissionCommand0x004382b0()
{
    return 0x4382b0;
}

// STUB: KNIGHTRIDER 0x00438320
int MissionCommand0x00438320()
{
    return 0x438320;
}

// STUB: KNIGHTRIDER 0x00438350
int MissionCommand0x00438350()
{
    return 0x438350;
}

// STUB: KNIGHTRIDER 0x004383f0
int MissionCommand0x004383f0()
{
    return 0x4383f0;
}

// STUB: KNIGHTRIDER 0x00438490
int MissionCommand0x00438490()
{
    return 0x438490;
}

// STUB: KNIGHTRIDER 0x004385b0
int MissionCommand0x004385b0()
{
    return 0x4385b0;
}

// STUB: KNIGHTRIDER 0x004385f0
int MissionCommand0x004385f0()
{
    return 0x4385f0;
}

// STUB: KNIGHTRIDER 0x00438680
int MissionCommand0x00438680()
{
    return 0x438680;
}

// STUB: KNIGHTRIDER 0x00438710
int MissionCommand0x00438710()
{
    return 0x438710;
}

// STUB: KNIGHTRIDER 0x00438790
int MissionCommand0x00438790()
{
    return 0x438790;
}

// STUB: KNIGHTRIDER 0x00438810
int MissionCommand0x00438810()
{
    return 0x438810;
}

// STUB: KNIGHTRIDER 0x00438900
int MissionCommand0x00438900()
{
    return 0x438900;
}

// STUB: KNIGHTRIDER 0x004389b0
int MissionCommand0x004389b0()
{
    return 0x4389b0;
}

// STUB: KNIGHTRIDER 0x004389e0
int MissionCommand0x004389e0()
{
    return 0x4389e0;
}

// STUB: KNIGHTRIDER 0x00438a10
int MissionCommand0x00438a10()
{
    return 0x438a10;
}

// STUB: KNIGHTRIDER 0x00438aa0
int MissionCommand0x00438aa0()
{
    return 0x438aa0;
}

// STUB: KNIGHTRIDER 0x00438b10
int MissionCommand0x00438b10()
{
    return 0x438b10;
}

// FUNCTION: KNIGHTRIDER 0x00438b80
Daemon::CArgument* MissionCommand0x00438b80(int p_first, int p_second, CUnkScriptValue*** p_arguments)
{
    float time = ScriptKitt()->m_unk0x494->m_unk0x3c;
    return (**p_arguments)->Unk0x00556b80() <= time ? Daemon::CArgument::s_unk0x0065c4ac.Get()
                                                   : Daemon::CArgument::s_unk0x0065c4a8.Get();
}

// Does not match yet: a few registers differ.
// FUNCTION: KNIGHTRIDER 0x00438be0
Daemon::CArgument* MissionCommand0x00438be0(int p_first, int p_second, CUnkScriptValue*** p_arguments)
{
    CUnkScriptObjectives* objectives = ScriptKitt()->m_unk0x498;
    if (objectives->m_unk0x18 >= 0) {
        CUnkScriptObjective* objective = objectives->m_unk0x08[objectives->m_unk0x18];
        if (!_strcmpi(objective->m_unk0x10.Text(), (**p_arguments)->Unk0x00556bf0().Text())) {
            return Daemon::CArgument::s_unk0x0065c4ac.Get();
        }
    }
    return Daemon::CArgument::s_unk0x0065c4a8.Get();
}

// STUB: KNIGHTRIDER 0x00438c50
int MissionCommand0x00438c50()
{
    return 0x438c50;
}

// STUB: KNIGHTRIDER 0x00438c80
int MissionCommand0x00438c80()
{
    return 0x438c80;
}

// STUB: KNIGHTRIDER 0x00438cd0
int MissionCommand0x00438cd0()
{
    return 0x438cd0;
}

// STUB: KNIGHTRIDER 0x00553010
CUnkScriptCompiler::CUnkScriptCompiler()
{
}

// STUB: KNIGHTRIDER 0x005563b0
void CUnkScriptCompiler::Unk0x005563b0(const DaviString& p_name, MissionCommand p_command)
{
}

// GLOBAL: KNIGHTRIDER 0x00659464
CAppMissionCompiler* g_unk0x00659464;

// FUNCTION: KNIGHTRIDER 0x00436d90
CAppMissionCompiler::CAppMissionCompiler()
{
    g_unk0x00659464 = this;
    Unk0x005563b0("submission_success", MissionCommand0x00437ac0);
    Unk0x005563b0("submission_fail", MissionCommand0x00437ae0);
    Unk0x005563b0("start_go_controller", reinterpret_cast<int (*)()>(MissionCommand0x00437b60));
    Unk0x005563b0("disable_kitt", MissionCommand0x00437bf0);
    Unk0x005563b0("toggle_presence", reinterpret_cast<int (*)()>(MissionCommand0x00437c90));
    Unk0x005563b0("set_timer", MissionCommand0x00437d20);
    Unk0x005563b0("start_physics_sim", MissionCommand0x00437d40);
    Unk0x005563b0("enable_spm", MissionCommand0x00437de0);
    Unk0x005563b0("disable_spm", MissionCommand0x00437e10);
    Unk0x005563b0("enable_turbo_boost", MissionCommand0x00437e40);
    Unk0x005563b0("disable_turbo_boost", MissionCommand0x00437e70);
    Unk0x005563b0("enable_target", MissionCommand0x00437ea0);
    Unk0x005563b0("disable_target", MissionCommand0x00437ef0);
    Unk0x005563b0("display_laps", MissionCommand0x00437fe0);
    Unk0x005563b0("display_time", MissionCommand0x00438050);
    Unk0x005563b0("set_damage_kitt", MissionCommand0x004381a0);
    Unk0x005563b0("interpolate", MissionCommand0x00438200);
    Unk0x005563b0("set_scan_progress", MissionCommand0x004382b0);
    Unk0x005563b0("reset_kitt_race", MissionCommand0x00438320);
    Unk0x005563b0("move_target_to", MissionCommand0x00438350);
    Unk0x005563b0("reset_last_zone", MissionCommand0x004383f0);
    Unk0x005563b0("get_difficulty_value", MissionCommand0x00438490);
    Unk0x005563b0("kitt_say", MissionCommand0x004385b0);
    Unk0x005563b0("enable_mct", MissionCommand0x004385f0);
    Unk0x005563b0("disable_mct", MissionCommand0x00438680);
    Unk0x005563b0("play_sound", MissionCommand0x00438710);
    Unk0x005563b0("send_trigger_event", MissionCommand0x00438790);
    Unk0x005563b0("show_target", MissionCommand0x00437f40);
    Unk0x005563b0("hide_target", MissionCommand0x00437f90);
    Unk0x005563b0("set_target_search_method", MissionCommand0x00438810);
    Unk0x005563b0("stop_animation", MissionCommand0x00438900);
    Unk0x005563b0("enable_ski_mode", MissionCommand0x004389b0);
    Unk0x005563b0("disable_ski_mode", MissionCommand0x004389e0);
    Unk0x005563b0("enable_sound_trigger", MissionCommand0x00438a10);
    Unk0x005563b0("distance_exceeds", MissionCommand0x00438aa0);
    Unk0x005563b0("distance_within", MissionCommand0x00438b10);
    Unk0x005563b0("time_elapsed", reinterpret_cast<int (*)()>(MissionCommand0x00438b80));
    Unk0x005563b0("target_scanned", reinterpret_cast<int (*)()>(MissionCommand0x00438be0));
    Unk0x005563b0("timer_reached_zero", MissionCommand0x00438c50);
    Unk0x005563b0("finished_n_laps", MissionCommand0x00438c80);
    Unk0x005563b0("animation_is_finished", MissionCommand0x00438cd0);
}

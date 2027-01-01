// The step of a car that drives a recorded route. CPlayedBackVehicle, CBattleVehicle, CVehicleMotionRecorder and
// Daemon::CArgument are the game's names (from its RTTI), the others are ours. That it adapts its speed to the player
// is LIKELY.

#define DAVI_RC_CALLS_BASE_CONSTRUCTOR
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

namespace Daemon
{
    class CArgument : public CDaviRC {
    public:
        CArgument(int p_value) : m_unk0x08(2) { m_unk0x10 = p_value; }

        virtual ~CArgument();

        int m_unk0x08;
        DaviString m_unk0x0c;
        int m_unk0x10;
    };
}

class CUnkScriptCompilerBox {
public:
    void Unk0x00556910(const Daemon::CArgument& p_argument);
};

class CBattleVehicle {
public:
    void* Unk0x004225f0(void* p_unk);
};

struct CUnkLapDriver {
    int m_unk0x00[2];
    int m_place; // 0x08
};

struct CUnkOtherVehicle {
    char m_unk0x00[0x254];
    CUnkLapDriver* m_driver; // 0x254
};

struct CUnkStepLevel {
    char m_unk0x00[0xcc];
    CUnkOtherVehicle* m_player; // 0xcc
};

struct CUnkStepTime {
    float m_time; // 0x00: read by vehicle_motion_recording.cpp
    int m_unk0x04[2];
    CUnkStepLevel* m_level; // 0x0c
};

struct CUnkRecordedVehicle;

class CVehicleMotionRecorder {
public:
    virtual ~CVehicleMotionRecorder();
    virtual void Unk0x00439470(const CUnkStepTime* p_time, CUnkRecordedVehicle* p_vehicle); // leaf_methods_three.cpp
};

class CPlayedBackVehicle {
public:
    void Unk0x0043a6d0(CUnkStepTime* p_time);

    char m_unk0x00[0x254];
    CUnkLapDriver* m_driver; // 0x254
    char m_unk0x258[0x3cc - 0x258];
    CVehicleMotionRecorder m_recorder; // 0x3cc
    char m_unk0x3d0[0x404 - 0x3d0];
    float m_speed; // 0x404
    int m_from; // 0x408
    int m_to; // 0x40c
    bool m_follows; // 0x410
    char* m_script; // 0x414
};

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0
#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004225f0
void* CBattleVehicle::Unk0x004225f0(void* p_unk)
{
    return 0;
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0043a6d0
void CPlayedBackVehicle::Unk0x0043a6d0(CUnkStepTime* p_time)
{
    reinterpret_cast<CBattleVehicle*>(this)->Unk0x004225f0(p_time);
    if (m_driver) {
        reinterpret_cast<CUnkScriptCompilerBox*>(m_script + 0xc) ->Unk0x00556910(Daemon::CArgument(m_driver->m_place));
    }
    float speed = g_unk0x0060e420;
    if (m_follows) {
        CUnkOtherVehicle* player = p_time->m_level->m_player;
        if (m_driver && player && player->m_driver) {
            int ahead = m_driver->m_place - player->m_driver->m_place;
            if (ahead <= m_from) {
                ahead = m_from + 1;
            }
            speed = (float) (m_to - m_from) / (ahead - m_from);
            m_speed = speed;
        }
    }
    m_speed = speed;
    CVehicleMotionRecorder* recorder = &m_recorder;
    recorder->Unk0x00439470(p_time, reinterpret_cast<CUnkRecordedVehicle*>(this));
}

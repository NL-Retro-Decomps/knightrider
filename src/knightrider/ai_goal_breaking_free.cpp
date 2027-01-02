// The driver that breaks free: it backs up, then drives on, when it is stuck. CAIGoalBreakFree is the game's name (from
// its RTTI), the others are ours; the members that the ini file sets are named after its keys (0x00523220 in
// ai_goal_settings.cpp).

#include "ai_goal_driver.h"

// The driver. The class and the parameters are named wrongly: they stay because the symbol has to be the same as in
// leaf_methods_three.cpp. The function has nothing to do with an engine or a sound: it drives on along the road (it
// takes the next waypoints and ends in the driver's slot 0x64, which steers). By its code (0x0051adf0) the parameters
// are: p_owner the tick, p_sound the kind of waypoint (for the search 0x004b1690; any kind when it has none of this
// one), p_id flags (bit 6 is tested at 0x0051b1b0), p_volume and p_pitch factors within 0.5 to 2 and 0 to 2, p_range
// the highest speed. p_a goes on to slot 0x64 and p_b to 0x0051b5e0.
class CUnkEngineUser {
public:
    void Unk0x0051adf0(void* p_owner, void* p_sound, int p_id, bool p_a, float p_volume, float p_pitch, float p_range,
        int p_b); // leaf_methods_three.cpp
};

class CAIGoalBreakFree {
public:
    void Unk0x00523760(CUnkGoalTick* p_tick); // vtable+0x24

    enum { c_backing = 1, c_driving = 2, c_respawning = 3, c_waiting = 4 };

    int m_unk0x00[3];           // the vtable and CAIGoal, see ai_goal_driver.h
    CUnkAIDriver* m_driver;     // 0x0c
    int m_unk0x10[2];           // 0x10: MinTimeInRange and MaxTimeInRange, not used here
    float m_attemptTime;        // 0x18: AttemptTime
    float m_breakFreeSpeed;     // 0x1c: BreakFreeSpeed
    bool m_useRespawn;          // 0x20: UseRespawn
    int m_respawnChunksAhead;   // 0x24: RespawnChunksAhead
    int m_respawnChunksBehind;  // 0x28: RespawnChunksBehind
    float m_respawnTimeAhead;   // 0x2c: RespawnTimeAhead
    float m_respawnTimeInRange; // 0x30: RespawnTimeInRange
    float m_respawnTimeBehind;  // 0x34: RespawnTimeBehind
    float m_passed;             // 0x38: of this attempt
    float m_total;              // 0x3c: of all attempts
    int m_unk0x40;
    int m_state; // 0x44
};

// Backs up for the first half of an attempt and drives on for the second. When the attempts have taken too long
// together, puts the car on the road again. How long is too long depends on whether the car is far ahead of the
// player's, far behind it or in between.
// FUNCTION: KNIGHTRIDER 0x00523760
void CAIGoalBreakFree::Unk0x00523760(CUnkGoalTick* p_tick)
{
    m_passed += p_tick->Step();
    switch (m_state) {
    case c_backing:
        if (m_passed > m_attemptTime * 0.5f) {
            m_state = c_driving;
        }
        break;
    case c_driving:
        if (m_passed >= m_attemptTime) {
            m_state = c_waiting;
        }
        break;
    case c_waiting:
        m_state = c_backing;
        m_passed = 0.0f;
        break;
    }
    if (m_useRespawn) {
        m_total += p_tick->Step();
        CUnkAIDriver* driver = m_driver;
        int own = Unk0x0051e060(driver);
        CUnkChain51e070* chain = reinterpret_cast<CUnkChain51e070*>(p_tick->m_level); // the same object
        int other = Unk0x0051e060(reinterpret_cast<void*>(Unk0x0051e070(chain)));
        int lead = Unk0x0051e080(reinterpret_cast<void*>(own), reinterpret_cast<void*>(other));
        if ((lead >= m_respawnChunksAhead && m_total >= m_respawnTimeAhead)
            || (lead <= -m_respawnChunksBehind && m_total >= m_respawnTimeBehind)
            || (lead > -m_respawnChunksBehind && lead < m_respawnChunksAhead && m_total >= m_respawnTimeInRange)) {
            m_state = c_respawning;
        }
    }
    switch (m_state) {
    case c_backing: {
        CUnkVector offset(0.0f, -100.0f, 0.0f);
        CUnkBody* body = m_driver->m_holder->m_body;
        CUnkVector place = body->m_turn.Unk0x005b2e00(offset) + body->m_place;
        CUnkVector ahead;
        m_driver->m_holder->m_body->m_turn.Column(ahead);
        m_driver->V64(p_tick, place, ahead, m_driver->m_holder->m_body->Speed(), m_breakFreeSpeed, false, true);
        break;
    }
    case c_driving:
        reinterpret_cast<CUnkEngineUser*>(m_driver)->Unk0x0051adf0(
            p_tick, reinterpret_cast<void*>(1), 0x250, 0, 1.0f, 1.0f, 10000.0f, 1);
        break;
    case c_respawning:
        // LIKELY the respawn of the ini keys: slot 0x7c of CVehicle, 0x00510330, puts the car on the road.
        m_driver->m_holder->m_body->V7c(-1, 1, 1);
        m_driver->Stop();
        m_state = c_waiting;
        break;
    }
}

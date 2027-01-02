// The step of a dedicated object, and how it goes away. CAppGameObjectDedicated is the game's name (from its RTTI); the
// other names are ours.

#include "checked_list.h"
#include "dedicated_object_parts.h"

// Whether dedicated objects take their steps at all. Only 0x00529800 uses it, so in the original it is always set.
// GLOBAL: KNIGHTRIDER 0x00643478
bool g_unk0x00643478 = true;

// The value is at the end of the file: the original reads it from memory, and where the compiler knows it, it does not.
extern const float c_fadeTime;

struct CUnkMineEvent;

class CUnkMinePart {
public:
    void Unk0x004b7510(CUnkMineEvent* p_event); // mine_states.cpp: the step of an object

    char m_unk0x00[0x160];
    CUnkEntityTurn m_turn; // 0x160
};

struct CUnkPlace;

class CUnkPlaced {
public:
    void Unk0x004e7ab0(const CUnkPlace& p_place); // small_tables.cpp: puts the particle system somewhere
};

class CUnkTreeNode {
public:
    void Unk0x004b7a60(); // leaf_methods_ten.cpp: has the object and what is below it removed
};

class CUnkPitched {
public:
    void Unk0x00529e10(float p_value); // leaf_methods_three.cpp: how much of the node is shown
};

class CUnkBlinking {
public:
    void Unk0x00529f10(); // sibling_shapes.cpp: starts going away
};

class CLeaf0x004a8580 {
public:
    int Unk0x004a8580(); // leaf_getters_100d.cpp: the object of a pointer
};

struct CUnkPiece;

class CUnkPieceSink {
public:
    void Unk0x004b6d90(CUnkPiece* p_piece); // tiny_calls2.cpp
};

class CUnkPlacedSound {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void SetPlace(const CUnkEntityPoint* p_place); // vtable+0x30
};

struct CUnkPlacedSounds {
    char m_unk0x00[0x1c];
    CheckedList<CUnkPlacedSound*> m_sounds; // 0x1c
    char m_unk0x24[0x38 - 0x24];
    bool m_ready; // 0x38: name guessed
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4; // small_calls.cpp: the sound system

inline CUnkPlacedSounds* Sounds()
{
    return reinterpret_cast<CUnkPlacedSounds*>(g_unk0x0065b5f4);
}

// CUnkMineEvent is the same structure as CUnkEntityStep, under the name that mine_states.cpp gives it.
inline void StepPart(CUnkMinePart* p_part, const CUnkEntityStep* p_step)
{
    p_part->Unk0x004b7510(reinterpret_cast<CUnkMineEvent*>(const_cast<CUnkEntityStep*>(p_step)));
}

// Phase 1 waits, phase 2 fades the node and then has the object removed. 0x00529f10 starts phase 1 when there is a
// DelayBeforeFade (0xe0), else phase 2 when there is a FadeTime (0xe4), and else has the object removed at once.
// A quirk of the original: after phase 1 the fading always takes three seconds (0x005297be), whatever FadeTime says. The
// same step of an effect, 0x004efec0, does use its FadeTime.
#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x00529640
void CAppGameObjectDedicated::Unk0x00529640(const CUnkEntityStep* p_step)
{
    switch (m_phase) {
    case 1:
        if (!m_countdown.Step(p_step->m_now)) {
            m_countdown.Start(c_fadeTime);
            m_phase = 2;
        }
        break;
    case 2:
        if (m_countdown.Step(p_step->m_now)) {
            reinterpret_cast<CUnkPitched*>(this)->Unk0x00529e10(m_countdown.Left());
        }
        else {
            reinterpret_cast<CUnkTreeNode*>(this)->Unk0x004b7a60();
        }
        break;
    }
}
#pragma auto_inline(on)

// The forms of the last steps were found by trying variants.
// FUNCTION: KNIGHTRIDER 0x00529800
void CAppGameObjectDedicated::Step(const CUnkEntityStep* p_step)
{
    if (g_unk0x00643478) {
        float limit = m_maxTime;
        if (limit > 0.0f && m_startTime != -1.0f && p_step->m_now - m_startTime > limit) {
            reinterpret_cast<CUnkBlinking*>(this)->Unk0x00529f10();
        }
        limit = m_maxSinceHit;
        if (limit > 0.0f && m_firstHit != -1.0f && p_step->m_now - m_firstHit > limit) {
            reinterpret_cast<CUnkBlinking*>(this)->Unk0x00529f10();
        }
        Unk0x00529640(p_step);
        if (reinterpret_cast<CLeaf0x004a8580*>(&m_particles)->Unk0x004a8580()) {
            reinterpret_cast<CUnkPlaced*>(m_particles.Object())
                ->Unk0x004e7ab0(reinterpret_cast<const CUnkPlace&>(Node()->m_worldPlace));
            m_particles.Object()->m_turn = Node()->m_worldTurn;
            StepPart(m_particles.Object(), p_step);
        }
        if (m_water.Get()) {
            StepPart(m_water.Object(), p_step);
        }
        if (m_trigger.Get()) {
            StepPart(m_trigger.Object(), p_step);
        }
        if (m_animation.Get()) {
            StepPart(m_animation.Object(), p_step);
        }
        if (Sounds()->m_ready && m_soundIndex != -1) {
            CUnkEntityPoint place = Node()->m_worldPlace;
            ToSoundPlace(place);
            Sounds()->m_sounds[m_soundIndex]->SetPlace(&place);
        }
        CRaceGameObjectEntity::Step(p_step);
        if (m_sink) {
            reinterpret_cast<CUnkPieceSink*>(m_sink)->Unk0x004b6d90(reinterpret_cast<CUnkPiece*>(this));
        }
    }
}

// GLOBAL: KNIGHTRIDER 0x00615fa4
const float c_fadeTime = 3.0f;

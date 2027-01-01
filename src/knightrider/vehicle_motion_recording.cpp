// Recording where a vehicle is and how it is turned at equal steps of time, and playing that back.
// CVehicleMotionRecorder and CVehicleMotionBuffer are the game's names (from its RTTI), the others are ours.

#include "davi_array.h"
#include "davi_list.h"

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

struct CUnkVec0x00439850 {
    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

class CUnk0x00439850 {
public:
    void Unk0x00439850(float p_part, const CUnkVec0x00439850& p_from, CUnkVec0x00439850& p_to); // small_vector_math.cpp
};

// The product and the turn back are written in rotation_results.cpp.
struct CUnkTurn {
    CUnkTurn() {}

    CUnkTurn Unk0x005b2c70(const CUnkTurn& p_other) const; // the product
    CUnkTurn Unk0x005b2ff0() const;                        // the turn back

    float m_entry[3][3]; // 0x00
};

struct CUnkMatrix33;
extern CUnkMatrix33 g_unk0x0065cee0; // small_vectors.cpp: no rotation

// A turn as four numbers.
class CUnkFourTurn {
public:
    CUnkFourTurn() {}
    CUnkFourTurn(const CUnkTurn& p_turn) { Unk0x00590750(p_turn); }

    void Unk0x00590750(const CUnkTurn& p_turn); // the engine's
    CUnkFourTurn Unk0x005901f0() const;         // the engine's: all four with the other sign

    float Dot(const CUnkFourTurn& p_other) const
    {
        // The brackets and the order of the factors were found by trying.
        return p_other.m_w * m_w + (p_other.m_x * m_x + (p_other.m_y * m_y + p_other.m_z * m_z));
    }

    // That the entries are stored directly was found by trying: a function that sets one entry gives other code.
    void ToTurn(CUnkTurn& p_turn) const
    {
        float x2 = m_x + m_x;
        float y2 = m_y + m_y;
        float z2 = m_z + m_z;
        float wx = m_w * x2;
        float wy = m_w * y2;
        float wz = m_w * z2;
        float xx = m_x * x2;
        float xy = m_x * y2;
        float xz = m_x * z2;
        float yy = m_y * y2;
        float yz = m_y * z2;
        float zz = m_z * z2;
        p_turn.m_entry[0][0] = g_unk0x0060e420 - (yy + zz);
        p_turn.m_entry[1][0] = xy + wz;
        p_turn.m_entry[2][0] = xz - wy;
        p_turn.m_entry[0][1] = xy - wz;
        p_turn.m_entry[1][1] = g_unk0x0060e420 - (xx + zz);
        p_turn.m_entry[2][1] = yz + wx;
        p_turn.m_entry[0][2] = xz + wy;
        p_turn.m_entry[1][2] = yz - wx;
        p_turn.m_entry[2][2] = g_unk0x0060e420 - (xx + yy);
    }

    float m_w; // 0x00
    float m_x; // 0x04
    float m_y; // 0x08
    float m_z; // 0x0c
};

// The engine's: what lies a part of the way from one turn to another.
CUnkFourTurn Unk0x005b2720(float p_part, const CUnkFourTurn& p_from, const CUnkFourTurn& p_to);

// Empty: the bodies of these three are the engine's. They are here only to give the calls of them a name.
#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x00590750
// CUnkFourTurn::Unk0x00590750

void CUnkFourTurn::Unk0x00590750(const CUnkTurn& p_turn)
{
}

// LIBRARY: KNIGHTRIDER 0x005901f0
// CUnkFourTurn::Unk0x005901f0

CUnkFourTurn CUnkFourTurn::Unk0x005901f0() const
{
    return *this;
}

// LIBRARY: KNIGHTRIDER 0x005b2720
// Unk0x005b2720

CUnkFourTurn Unk0x005b2720(float p_part, const CUnkFourTurn& p_from, const CUnkFourTurn& p_to)
{
    return p_from;
}
#pragma auto_inline(on)

struct CUnkWorldState {
    char m_unk0x00[0x98];
    int m_step; // 0x98
};

class CUnkFollowedBody {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void SetPlace(const CUnkVec0x00439850& p_place, const CUnkTurn& p_turn); // vtable+0x14
    void Unk0x004ccf60();                                                           // body_refresh.cpp

    void BringUpToDate()
    {
        if (m_step != m_world->m_step) {
            Unk0x004ccf60();
        }
    }
    const CUnkTurn& Turn()
    {
        BringUpToDate();
        return m_turn;
    }
    const CUnkVec0x00439850& Place()
    {
        BringUpToDate();
        return m_place;
    }

    char m_unk0x04[0x68 - 0x04];
    CUnkTurn m_turn;           // 0x68
    CUnkVec0x00439850 m_place; // 0x8c
    char m_unk0x98[0xa4 - 0x98];
    int m_step; // 0xa4
    char m_unk0xa8[0xc0 - 0xa8];
    CUnkWorldState* m_world; // 0xc0
};

struct CUnkBodyHolder {
    char m_unk0x00[0x14];
    CUnkFollowedBody* m_body; // 0x14
};

struct CUnkRecordedVehicle {
    char m_unk0x00[0xc4];
    CUnkBodyHolder* m_holder; // 0xc4
};

struct CUnkStepLevel;

// What a step of the game gives to everything that moves (played_back_vehicle_step.cpp has the level).
struct CUnkStepTime {
    float m_time; // 0x00
    int m_unk0x04[2];
    CUnkStepLevel* m_level; // 0x0c
};

class CUnkPose {
public:
    CUnkPose(const CUnkVec0x00439850& p_place, const CUnkTurn& p_turn) : m_place(p_place), m_matrix(p_turn) {}

    CUnkVec0x00439850 m_place; // 0x00
    CUnkTurn m_matrix;         // 0x0c
};

class CUnkPlainItemA;

class CUnkPlainRowOwnerA {
public:
    void Unk0x00439bd0(CUnkPlainItemA* p_item); // round_robin_rows.cpp
};

class CVehicleMotionBuffer {
public:
    virtual ~CVehicleMotionBuffer();

    void Add(CUnkPose* p_pose)
    {
        reinterpret_cast<CUnkPlainRowOwnerA*>(this)->Unk0x00439bd0(reinterpret_cast<CUnkPlainItemA*>(p_pose));
    }
    CUnkPose* Pose(int p_index)
    {
        return static_cast<CUnkPose*>(reinterpret_cast<CUnk0x00439c70*>(this)->Unk0x00439c70(p_index));
    }
    int Count() const { return m_samples.Count(); }
    float Interval() const { return m_interval; }

    int m_refs;                     // 0x04: of CDaviRC, which the RTTI of 0x0060fba0 gives as its base
    DaviArray<CUnkPose*> m_samples; // 0x08
    int m_unk0x14;
    float m_interval; // 0x18: the time between two samples
};

class CVehicleMotionRecorder {
public:
    virtual ~CVehicleMotionRecorder();
    virtual void Unk0x00439470(const CUnkStepTime* p_time, CUnkRecordedVehicle* p_vehicle); // leaf_methods_three.cpp
    virtual void Unk0x004394b0(const CUnkStepTime* p_time, CUnkRecordedVehicle* p_vehicle);
    virtual void Unk0x004396e0(const CUnkStepTime* p_time, CUnkRecordedVehicle* p_vehicle);

    void Unk0x004398a0(float p_part, const CUnkTurn& p_from, CUnkTurn& p_to);
    void MovePlace(float p_part, const CUnkVec0x00439850& p_from, CUnkVec0x00439850& p_to)
    {
        reinterpret_cast<CUnk0x00439850*>(this)->Unk0x00439850(p_part, p_from, p_to);
    }

    bool m_recording;              // 0x04
    bool m_playing;                // 0x05
    CVehicleMotionBuffer m_buffer; // 0x08
    float m_recordedAt;            // 0x24: the time of the last call
    float m_recordTime;            // 0x28: how long the recording takes so far
    float m_playedAt;              // 0x2c: the same two for playing back
    float m_playTime;              // 0x30
    bool m_recordStart;            // 0x34
    bool m_playStart;              // 0x35
    float m_playSpeed;             // 0x38
};

// Adds a pose for every step of time that went by. What lies between the last pose and the one of now is worked out.
// FUNCTION: KNIGHTRIDER 0x004394b0
void CVehicleMotionRecorder::Unk0x004394b0(const CUnkStepTime* p_time, CUnkRecordedVehicle* p_vehicle)
{
    CUnkVec0x00439850 place = p_vehicle->m_holder->m_body->Place();
    CUnkTurn turn = p_vehicle->m_holder->m_body->Turn();
    float time = p_time->m_time;
    if (m_recordStart) {
        m_buffer.Add(new CUnkPose(place, turn));
        m_recordedAt = time;
        m_recordTime = 0.0f;
        m_recordStart = false;
    }
    m_recordTime += time - m_recordedAt;
    m_recordedAt = time;
    float steps = m_recordTime / m_buffer.Interval();
    for (int i = m_buffer.Count(); i <= steps; i++) {
        CUnkVec0x00439850 placeThen = place;
        CUnkTurn turnThen = turn;
        int last = m_buffer.Count() - 1;
        CUnkVec0x00439850 placeBefore = m_buffer.Pose(last)->m_place;
        CUnkTurn turnBefore = m_buffer.Pose(last)->m_matrix;
        float part = g_unk0x0060e420 / (steps - last);
        Unk0x004398a0(part, turnBefore, turnThen);
        MovePlace(part, placeBefore, placeThen);
        m_buffer.Add(new CUnkPose(placeThen, turnThen));
    }
}

// Puts the vehicle where it was at this time of the recording; past the end, where it was last. With only one pose the
// index becomes -1, so that the original reads before the start of the row.
// FUNCTION: KNIGHTRIDER 0x004396e0
void CVehicleMotionRecorder::Unk0x004396e0(const CUnkStepTime* p_time, CUnkRecordedVehicle* p_vehicle)
{
    float time = p_time->m_time;
    if (m_playStart) {
        m_playedAt = time;
        m_playTime = 0.0f;
        m_playStart = false;
    }
    m_playTime += (time - m_playedAt) * m_playSpeed;
    m_playedAt = time;
    float at = m_playTime / m_buffer.Interval();
    int index = static_cast<int>(at);
    float part;
    if (index < m_buffer.Count() - 1) {
        part = at - index;
    }
    else {
        index = m_buffer.Count() - 2;
        part = 1.0f;
    }
    CUnkPose* before = m_buffer.Pose(index);
    CUnkPose* after = m_buffer.Pose(index + 1);
    CUnkVec0x00439850 place = after->m_place;
    CUnkTurn turn = after->m_matrix;
    MovePlace(part, before->m_place, place);
    Unk0x004398a0(part, before->m_matrix, turn);
    p_vehicle->m_holder->m_body->SetPlace(place, turn);
}

// Changes the second turn into what lies a part of the way from the first to it.
// FUNCTION: KNIGHTRIDER 0x004398a0
void CVehicleMotionRecorder::Unk0x004398a0(float p_part, const CUnkTurn& p_from, CUnkTurn& p_to)
{
    CUnkTurn back = p_from.Unk0x005b2ff0();
    CUnkFourTurn none(reinterpret_cast<const CUnkTurn&>(g_unk0x0065cee0));
    CUnkFourTurn whole(p_to.Unk0x005b2c70(back));
    if (whole.Dot(none) < 0.0f) {
        none = none.Unk0x005901f0();
    }
    if (p_part < 0.0f) {
        p_part = 0.0f;
    }
    else if (p_part > g_unk0x0060e420) {
        p_part = 1.0f;
    }
    CUnkFourTurn way = Unk0x005b2720(p_part, none, whole);
    way.ToTurn(p_to);
    p_to = p_to.Unk0x005b2c70(p_from);
}

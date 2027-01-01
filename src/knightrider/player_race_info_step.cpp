// Where the player's car is on the track, and whether it drives the wrong way. CPlayerRaceInfo is the game's name (from
// its RTTI), the others are ours.

#include <math.h>

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

struct CUnkVector {
    CUnkVector() {}
    CUnkVector(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float SquaredLength() const { return m_x * m_x + m_y * m_y + m_z * m_z; }
    void Normalize()
    {
        float length = (float) sqrt(m_x * m_x + m_y * m_y + m_z * m_z);
        if (length > 1e-06f) {
            float scale = g_unk0x0060e420 / length;
            m_x *= scale;
            m_y *= scale;
            m_z *= scale;
        }
        else {
            m_x = 0.0f;
            m_y = 0.0f;
            m_z = 0.0f;
        }
    }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

inline CUnkVector operator-(const CUnkVector& p_first, const CUnkVector& p_second)
{
    return CUnkVector(p_first.m_x - p_second.m_x, p_first.m_y - p_second.m_y, p_first.m_z - p_second.m_z);
}

struct CUnkTurn {
    // How much of a direction is straight ahead.
    float Ahead(const CUnkVector& p_way) const
    {
        return m_entry[0][1] * p_way.m_x + m_entry[1][1] * p_way.m_y + m_entry[2][1] * p_way.m_z;
    }

    float m_entry[3][3]; // 0x00
};

// What the car keeps from 0xf8 on.
struct CUnkCarPlace {
    float Speed() const { return m_speed; }

    char m_unk0x00[0x100];
    CUnkVector m_place; // 0x100
    CUnkTurn m_turn;    // 0x10c
    char m_unk0x130[0x148 - 0x130];
    float m_speed; // 0x148
};

// A piece of the road.
struct CUnkRoadPiece {
    char m_unk0x00[0x08];
    CUnkVector m_place; // 0x08
};

struct CUnkRoadPieces {
    char m_unk0x00[0x08];
    CUnkRoadPiece** m_items; // 0x08
    int m_count;             // 0x0c
};

struct CUnkRaceTrack {
    char m_unk0x00[0x14];
    CUnkRoadPieces* m_pieces; // 0x14
};

struct CUnkRaceOptions {
    char m_unk0x00[0x15];
    bool m_reversed; // 0x15: the race goes the other way round
};

struct CUnkRaceLevel {
    char m_unk0x00[0x58];
    CUnkRaceOptions* m_options; // 0x58
    char m_unk0x5c[0x64 - 0x5c];
    CUnkRaceTrack* m_track; // 0x64
};

struct CUnkRaceStep {
    char m_unk0x00[0x0c];
    CUnkRaceLevel* m_level; // 0x0c
};

struct CUnkWaypoint {
    char m_unk0x00[0x08];
    int m_number; // 0x08: of the piece of the road
};

class CUnkStartedFrom;

class CUnkStartedOnce {
public:
    void Unk0x00508da0(CUnkStartedFrom* p_from); // driver_and_wheel_methods.cpp
};

struct CUnkSpinArgument;

class CUnkSpinner {
public:
    // small_defaults.cpp: keeps the new number and counts the pieces that the car has passed
    void Unk0x00509640(const CUnkSpinArgument* p_argument, int p_value);
};

// The same object is described in parts in other files: CUnkStartedOnce (driver_and_wheel_methods.cpp), CUnkSpinner and
// CUnkRecord (small_defaults.cpp: the constructor 0x00508c40, with this class's vtable 0x00614f04) and CUnk0x00509280
// (leaf_methods_values.cpp). m_piece is m_value in the first two.
class CPlayerRaceInfo {
public:
    virtual void Unk0x00508dd0(CUnkRaceStep* p_step, const CUnkWaypoint* p_waypoint, const CUnkCarPlace* p_car);

    char m_unk0x04[0x34 - 0x04];
    bool m_started; // 0x34
    char m_unk0x35[0x48 - 0x35];
    int m_piece;           // 0x48: the piece of the road where the car is
    float m_toNext;        // 0x4c: the square of the distance to the next piece
    bool m_wrongWay;       // 0x50: LIKELY, from how 0x00508dd0 compares the car with the road
    float m_speed;         // 0x54
};

// FUNCTION: KNIGHTRIDER 0x00508dd0
void CPlayerRaceInfo::Unk0x00508dd0(
    CUnkRaceStep* p_step, const CUnkWaypoint* p_waypoint, const CUnkCarPlace* p_car)
{
    if (!m_started) {
        reinterpret_cast<CUnkStartedOnce*>(this)->Unk0x00508da0(reinterpret_cast<CUnkStartedFrom*>(p_step->m_level));
    }
    if (p_waypoint) {
        reinterpret_cast<CUnkSpinner*>(this)->Unk0x00509640(
            reinterpret_cast<const CUnkSpinArgument*>(p_step), p_waypoint->m_number);
    }
    CUnkRaceTrack* track = p_step->m_level->m_track;
    if (track) {
        int next = m_piece == track->m_pieces->m_count - 1 ? 0 : m_piece + 1;
        CUnkVector to = track->m_pieces->m_items[next]->m_place;
        m_toNext = (to - p_car->m_place).SquaredLength();
        CUnkTurn turn = p_car->m_turn;
        CUnkVector from = track->m_pieces->m_items[m_piece]->m_place;
        CUnkVector way = to - from;
        way.Normalize();
        bool wrong = turn.Ahead(way) >= 0.0f;
        if (!p_step->m_level->m_options->m_reversed) {
            wrong = !wrong;
        }
        m_wrongWay = wrong;
        m_speed = p_car->Speed();
    }
}

// The director of a cinematic puts the ears where the camera is. CDaviGameObjectCinematicDirector is the game's name (from
// its RTTI), the others are ours.

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

static inline float Inverse(float p_value)
{
    return g_unk0x0060e420 / p_value;
}

struct CUnkHeardVector {
    CUnkHeardVector() {}
    CUnkHeardVector(float p_x, float p_y, float p_z) : x(p_x), y(p_y), z(p_z) {}

    CUnkHeardVector operator*(float p_scale) const { return CUnkHeardVector(x * p_scale, y * p_scale, z * p_scale); }
    CUnkHeardVector operator/(float p_scale) const
    {
        float scale = Inverse(p_scale);
        return CUnkHeardVector(x * scale, y * scale, z * scale);
    }
    CUnkHeardVector operator-(const CUnkHeardVector& p_other) const
    {
        return CUnkHeardVector(x - p_other.x, y - p_other.y, z - p_other.z);
    }

    float x;
    float y;
    float z;
};

// The sounds have the second and the third direction the other way round.
static inline CUnkHeardVector ForSound(const CUnkHeardVector& p_vector)
{
    return CUnkHeardVector(p_vector.x, p_vector.z, p_vector.y);
}

struct CUnkHeardTurn {
    // In the order of the sounds.
    CUnkHeardVector Column(int p_column) const
    {
        return CUnkHeardVector(m_rows[0][p_column], m_rows[2][p_column], m_rows[1][p_column]);
    }

    float m_rows[3][3];
};

class CUnkListenerPlaces {
public:
    void Unk0x004d2a30( // listener_keeping.cpp
        const CUnkHeardVector& p_front,
        const CUnkHeardVector& p_up,
        const CUnkHeardVector& p_position,
        const CUnkHeardVector& p_velocity,
        int p_index);
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4; // small_calls.cpp: the sounds

struct CUnkEarNode {
    char m_unk0x00[0x60];
    CUnkHeardTurn m_turn;    // 0x60
    CUnkHeardVector m_place; // 0x84
};

struct CUnkEarCamera {
    char m_unk0x00[0x08];
    CUnkEarNode* m_node; // 0x08
};

class CLeaf0x00485c40 {
public:
    int Unk0x00485c40(); // leaf_getters_50.cpp: the camera in use

    int m_unk0x00[3];
};

struct CUnkEarLevel {
    char m_unk0x00[0x0c];
    CUnkEarNode* Node() { return reinterpret_cast<CUnkEarCamera*>(m_cameras.Unk0x00485c40())->m_node; }

    CLeaf0x00485c40 m_cameras; // 0x0c
    char m_unk0x18[0x28 - 0x18];
    float m_unitsPerMeter; // 0x28
};

struct CUnkEarHolder {
    char m_unk0x00[0x60];
    CUnkEarLevel* m_level; // 0x60
};

struct CUnkOwner {
    int m_unk0x00;
    float m_time; // 0x04
    int m_unk0x08;
    CUnkEarHolder* m_holder; // 0x0c
};

class CDaviGameObjectCinematicDirector {
public:
    void Unk0x004206e0(CUnkOwner* p_owner);

    char m_unk0x00[0xe4];
    int m_listener;         // 0xe4: none when below zero
    CUnkHeardVector m_last; // 0xe8
};

// FUNCTION: KNIGHTRIDER 0x004206e0
void CDaviGameObjectCinematicDirector::Unk0x004206e0(CUnkOwner* p_owner)
{
    if (m_listener >= 0) {
        CUnkEarNode* node = p_owner->m_holder->m_level->Node();
        float scale = g_unk0x0060e420 / p_owner->m_holder->m_level->m_unitsPerMeter;
        CUnkHeardVector place = node->m_place;
        place = ForSound(place) * scale;
        CUnkHeardVector velocity = (place - m_last) / p_owner->m_time;
        m_last = place;
        CUnkHeardTurn turn = node->m_turn;
        CUnkHeardVector front = turn.Column(1);
        CUnkHeardVector up = turn.Column(2);
        reinterpret_cast<CUnkListenerPlaces*>(g_unk0x0065b5f4)->Unk0x004d2a30(front, up, place, velocity, m_listener);
    }
}

// The sounds of a vehicle in one step: they are switched on or off, and go where the vehicle is. CVehicle and CAudibleVehicle
// are the game's names (from its RTTI), the others are ours.

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

struct CUnkTriple3 {
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

static inline CUnkTriple3 operator*(const CUnkTriple3& p_vector, float p_scale)
{
    return CUnkTriple3(p_vector.m_x * p_scale, p_vector.m_y * p_scale, p_vector.m_z * p_scale);
}

// The sounds have the second and the third direction the other way round.
static inline CUnkTriple3 ForSound(const CUnkTriple3& p_vector)
{
    return CUnkTriple3(p_vector.m_x, p_vector.m_z, p_vector.m_y);
}

struct CUnkStepScale {
    char m_unk0x00[0x28];
    float m_unitsPerMeter; // 0x28
};

struct CUnkStepLevel {
    char m_unk0x00[0x60];
    CUnkStepScale* m_scale; // 0x60
};

// The step that the whole vehicle gets: 0x0050a400 passes it on as a pointer to its time.
struct CUnkVehicleTick {
    char m_unk0x00[0x0c];
    CUnkStepLevel* m_level; // 0x0c
};

class CDaviSettingList;

class CAudibleVehicle {
public:
    virtual void Unk0x004fbc30(CDaviSettingList* p_file, void** p_owner); // audible_vehicle_reading.cpp
    virtual void Unk0x004fc730(const CUnkVehicleTick* p_tick);            // audible_vehicle_step.cpp: the step of the sounds
    virtual void Unk0x004fcc20(const CUnkTriple3* p_place);               // audible_vehicle_update.cpp
    virtual void Unk0x004fcd80(const CUnkTriple3* p_velocity);            // audible_vehicle_update.cpp, where it is an int
};

// The same object under the names that the files of these methods give it.
class CUnkVehicleSounds {
public:
    void Unk0x004fd0c0();          // vehicle_sound_switches.cpp: starts the sound at 0x174 (audible_vehicle_end.cpp: the turbo)
    void Unk0x004fd150(bool p_on); // sound_pause_and_blink.cpp: switches all sounds on or off
};

class CUnkSirenSounds {
public:
    void Unk0x004fd100(); // sibling_shapes.cpp: stops the sound at 0x174
};

struct CUnkBodyClock {
    char m_unk0x00[0x98];
    int m_tick; // 0x98
};

class CUnkFollowedBody {
public:
    void Unk0x004ccf60(); // body_refresh.cpp: takes over the place, the turn and the velocity

    const CUnkTriple3& Velocity()
    {
        if (m_tick != m_clock->m_tick) {
            Unk0x004ccf60();
        }
        return m_velocity;
    }

    char m_unk0x00[0x98];
    CUnkTriple3 m_velocity; // 0x98
    int m_tick;             // 0xa4
    char m_unk0xa8[0xc0 - 0xa8];
    CUnkBodyClock* m_clock; // 0xc0
};

struct CUnkBodyHolder {
    char m_unk0x00[0x14];
    CUnkFollowedBody* m_body; // 0x14
};

struct CUnkPlacedNode {
    char m_unk0x00[0x84];
    CUnkTriple3 m_place; // 0x84: in the world
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4; // the sounds, of car_settings.cpp

struct CUnkSoundSwitch {
    char m_unk0x00[0x38];
    bool m_on; // 0x38
};

class CVehicle {
public:
    void Unk0x0050eb50(bool p_heard, const CUnkVehicleTick* p_tick);

    CUnkPlacedNode* Node() { return m_hasNode ? m_node : 0; }

    char m_unk0x00[0x94];
    bool m_hasNode;         // 0x94
    CUnkPlacedNode* m_node; // 0x98: not to be used without m_hasNode
    char m_unk0x9c[0xc4 - 0x9c];
    CUnkBodyHolder* m_holder; // 0xc4
    char m_unk0xc8[0xe8 - 0xc8];
    bool m_unk0xe8; // m_unk0x14 of the CUnkDriverInput in physvehicle_driving.cpp: LIKELY the turbo, whose sound it starts
    char m_unk0xe9[0x278 - 0xe9];
    CAudibleVehicle* m_sounds; // 0x278
    char m_unk0x27c[0x315 - 0x27c];
    bool m_unk0x315; // the m_unk0xe8 that the sounds know of
};

// FUNCTION: KNIGHTRIDER 0x0050eb50
void CVehicle::Unk0x0050eb50(bool p_heard, const CUnkVehicleTick* p_tick)
{
    if (!reinterpret_cast<CUnkSoundSwitch*>(g_unk0x0065b5f4)->m_on) {
        return;
    }
    if (!p_heard) {
        reinterpret_cast<CUnkVehicleSounds*>(m_sounds)->Unk0x004fd150(false);
        return;
    }
    reinterpret_cast<CUnkVehicleSounds*>(m_sounds)->Unk0x004fd150(true);

    CUnkPlacedNode* node = Node();
    float scale = g_unk0x0060e420 / p_tick->m_level->m_scale->m_unitsPerMeter;
    CUnkTriple3 place = node->m_place;
    place = ForSound(place) * scale;
    CUnkTriple3 velocity = m_holder->m_body->Velocity();
    velocity = ForSound(velocity) * scale;
    m_sounds->Unk0x004fcc20(&place);
    m_sounds->Unk0x004fcd80(&velocity);

    if (!m_unk0xe8 && m_unk0x315) {
        m_unk0x315 = false;
        reinterpret_cast<CUnkSirenSounds*>(m_sounds)->Unk0x004fd100();
    }
    else if (m_unk0xe8 && !m_unk0x315) {
        m_unk0x315 = true;
        reinterpret_cast<CUnkVehicleSounds*>(m_sounds)->Unk0x004fd0c0();
    }
    m_sounds->Unk0x004fc730(p_tick);
}

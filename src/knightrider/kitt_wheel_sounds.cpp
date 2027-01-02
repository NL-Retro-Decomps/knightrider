// The sounds of the wheels of KITT on the ground. CONFIRMED: 0x00430e40 is a method of CKittVehicle: 0x0042d7f0,
// slot 1 of its vtable (0x0060f680), calls it with its own this pointer. CKittVehicle and CDaviGameLevelVizMgr are the
// game's names (from its RTTI), the others are ours.

#include "checked_list.h"
#include "davi_array.h"

float Unk0x004cbad0(float p_value, float p_low, float p_high); // mission_compiler.cpp: keeps a value between two limits

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float SquaredLength() const { return m_x * m_x + m_y * m_y + m_z * m_z; }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

static inline CUnkTriple3 operator-(const CUnkTriple3& p_first, const CUnkTriple3& p_second)
{
    return CUnkTriple3(p_first.m_x - p_second.m_x, p_first.m_y - p_second.m_y, p_first.m_z - p_second.m_z);
}

static inline CUnkTriple3 operator*(const CUnkTriple3& p_vector, float p_scale)
{
    return CUnkTriple3(p_vector.m_x * p_scale, p_vector.m_y * p_scale, p_vector.m_z * p_scale);
}

static inline void Swap(float& p_a, float& p_b)
{
    float a = p_a;
    p_a = p_b;
    p_b = a;
}

struct CUnkColour4 {
    CUnkColour4() : m_r(0.0f), m_g(0.0f), m_b(0.0f), m_a(0.0f) {}

    float m_r;
    float m_g;
    float m_b;
    float m_a;
};

extern CUnkTriple3 g_unk0x0065ce60; // the zero vector, defined in small_vectors.cpp

struct CUnkFollowState;

// vtable+0x4c as in vehicle_lighting.h: finds the ground near a place. What it calls a flag is a number here: the kind of
// the ground, which chooses one of eight sounds.
class CDaviGameLevelVizMgr {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48();
    virtual void Unk0x4c(const CUnkTriple3* p_place, CUnkColour4* p_colour, unsigned char* p_kind, CUnkTriple3* p_ground,
        const CUnkFollowState* p_state);
};

struct CUnkLevelScale {
    char m_unk0x00[0x28];
    float m_unitsPerMeter; // 0x28
};

struct CUnkWheelLevel {
    char m_unk0x00[0x60];
    CUnkLevelScale* m_scale;        // 0x60
    CDaviGameLevelVizMgr* m_vizMgr; // 0x64
};

class CUnkFormSound {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void SetPlace(const CUnkTriple3& p_place); // vtable+0x30
    virtual void V34(); virtual void V38();
    virtual void SetVelocity(const CUnkTriple3& p_velocity); // vtable+0x3c

    void Unk0x004d3590(int p_unk); // voice_controls.cpp: sets the volume
    void Unk0x004d3680(bool p_unk); // leaf_methods_two.cpp: starts it
    void Unk0x004d36b0();          // window_button_handlers.cpp: stops it
};

class CUnkBankUser {
public:
    bool Unk0x004d3700(); // tiny_methods2.cpp: does it still sound
};

struct CUnkSoundList {
    char m_unk0x00[0x1c];
    CheckedList<CUnkFormSound*> m_sounds; // 0x1c
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4; // small_calls.cpp: the sounds

class CUnkWheelContact {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual bool OnGround(); // vtable+0x14: LIKELY, the sound of a wheel is heard only when this is true
};

struct CUnkWheelBody {
    float Speed() const { return m_speed; }
    float TopSpeed() const { return m_topSpeed; }

    char m_unk0x00[0xd8];
    CUnkWheelContact* m_wheels[4]; // 0xd8
    char m_unk0xe8[0x120 - 0xe8];
    float m_speed;    // 0x120: in metres per second
    float m_topSpeed; // 0x124: in kilometres per hour
};

struct CUnkWheelHolder {
    char m_unk0x00[0x14];
    CUnkWheelBody* m_body; // 0x14
};

struct CUnkWheelNode {
    char m_unk0x00[0x84];
    CUnkTriple3 m_place; // 0x84: in the world
};

// The wheel of graphical_object_wheels.cpp, which keeps the row at the same place (0x100 of the graphical vehicle).
struct CUnkTrailStart {
    CUnkWheelNode* m_part; // 0x00
    char m_unk0x04[0x60 - 0x04];
};

struct CUnkShownWheels {
    char m_unk0x00[0x0c];
    CUnkTrailStart* m_items; // 0x0c
    int m_count;             // 0x10
};

struct CUnkWheelGraphics {
    char m_unk0x00[0xf4];
    CUnkShownWheels m_wheels; // 0xf4
};

typedef DaviArray<int> CUnkSoundNumbers;

class CKittVehicle {
public:
    void Unk0x00430e40();

    char m_unk0x00[0x34];
    CUnkWheelLevel* m_level; // 0x34
    char m_unk0x38[0x40 - 0x38];
    const CUnkFollowState* m_groundState; // 0x40
    char m_unk0x44[0xc4 - 0x44];
    CUnkWheelHolder* m_holder; // 0xc4
    char m_unk0xc8[0xd0 - 0xc8];
    CUnkWheelGraphics* m_graphics; // 0xd0
    char m_unk0xd4[0x514 - 0xd4];
    CUnkSoundNumbers m_wheelSounds[4]; // 0x514: for each wheel, one sound for each kind of ground
};

// For each wheel: the sound of the kind of ground it is on goes where the wheel is, as loud as the vehicle is fast, and
// the other seven stop.
// Does not match yet: the original keeps the pointer to the row of sounds in ebx and the two offsets of the loop on the
// stack, here the offset of the wheel is in ebx; much of the rest differs only in the choice of registers. A reference or
// a pointer to the row, and inline functions for the wheel, the place and the sound, change nothing in that. Found by trying
// variants: with Swap(heard.m_y, heard.m_z) the stores of the swap come in the order of the original, but the whole is
// further from it (65.0%).
// FUNCTION: KNIGHTRIDER 0x00430e40
void CKittVehicle::Unk0x00430e40()
{
    CDaviGameLevelVizMgr* vizMgr = m_level->m_vizMgr;
    if (!vizMgr) {
        return;
    }
    float scale = 1.0f / m_level->m_scale->m_unitsPerMeter;
    CUnkShownWheels* wheels = &m_graphics->m_wheels;
    const CUnkFollowState* state = m_groundState;
    int count = wheels->m_count;
    for (int i = 0; i < count; i++) {
        bool onGround = m_holder->m_body->m_wheels[i]->OnGround();
        CUnkTriple3 place = wheels->m_items[i].m_part->m_place;
        CUnkColour4 colour;
        unsigned char kind;
        CUnkTriple3 ground;
        vizMgr->Unk0x4c(&place, &colour, &kind, &ground, state);
        if ((ground - place).SquaredLength() > 40000.0f) {
            kind = 0;
        }
        for (int j = 0; j < 8; j++) {
            // Without the test of the index: with it, this function is further from the original.
            CUnkFormSound* sound =
                reinterpret_cast<CUnkSoundList*>(g_unk0x0065b5f4)->m_sounds.m_items[m_wheelSounds[i][j]];
            if (j == kind && onGround) {
                if (!reinterpret_cast<CUnkBankUser*>(sound)->Unk0x004d3700()) {
                    sound->Unk0x004d3680(1);
                }
                // The sounds have the second and the third direction the other way round.
                CUnkTriple3 heard = place * scale;
                Swap(heard.m_z, heard.m_y);
                sound->SetPlace(heard);
                float speed = m_holder->m_body->Speed();
                sound->SetVelocity(g_unk0x0065ce60);
                float topSpeed = m_holder->m_body->TopSpeed();
                sound->Unk0x004d3590((int) (Unk0x004cbad0(speed * 3.6f / topSpeed, 0.0f, 1.0f) * 100.0f));
            }
            else if (reinterpret_cast<CUnkBankUser*>(sound)->Unk0x004d3700()) {
                sound->Unk0x004d36b0();
            }
        }
    }
}

// Turning a rotating picture of a menu, making the object of a wheel, and the reset of KITT. CDaviMenuRotator,
// CDaviGameObject, CDaviGameObjectWithVehiclePhysicsWheel, CKittVehicle and CVehicle are the game's names (from its
// RTTI), the others are ours.

#include <math.h>

#include "davi_rc_ptr.h"
#include "davi_string.h"

struct CUnkTurn {
    CUnkTurn() {}

    CUnkTurn Unk0x005b2c70(const CUnkTurn& p_other) const;       // rotation_results.cpp
    void Unk0x005b2a80(float p_angle, float p_x, float p_y, float p_z);

    float m_entry[3][3]; // 0x00
};

class CUnkSceneNode {
public:
    void Unk0x0056af70(float p_time, bool p_unk); // phantom_follow.cpp

    char m_unk0x00[0x2c];
    CUnkTurn m_turn; // 0x2c
};

class CDaviGameObjectGraphicalVehicle {
public:
    void Unk0x004b74a0(void* p_unk); // leaf_methods_three.cpp
};

// GLOBAL: KNIGHTRIDER 0x0065cc44
float g_unk0x0065cc44;

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x005b2a80
// CUnkTurn::Unk0x005b2a80

void CUnkTurn::Unk0x005b2a80(float p_angle, float p_x, float p_y, float p_z)
{
}
#pragma auto_inline(on)

class CDaviMenuRotator {
public:
    CUnkSceneNode* Object() const { return m_loaded ? m_node : 0; }
    void Unk0x004a2340(const float* p_time);

    char m_unk0x00[0x94];
    bool m_loaded;         // 0x94
    CUnkSceneNode* m_node; // 0x98
    char m_unk0x9c[0xc8 - 0x9c];
    CUnkTurn m_start;      // 0xc8
    float m_period;        // 0xec
    float m_axisX;         // 0xf0
    float m_axisY;         // 0xf4
    float m_axisZ;         // 0xf8
};

// Turns the object from its first place, as far as the time says.
// FUNCTION: KNIGHTRIDER 0x004a2340
void CDaviMenuRotator::Unk0x004a2340(const float* p_time)
{
    if (m_period > 0.0f) {
        CUnkTurn turn;
        float time = *p_time;
        turn.Unk0x005b2a80(time * g_unk0x0065cc44 / m_period, m_axisX, m_axisY, m_axisZ);
        Object()->Unk0x0056af70(0.0f, true);
        Object()->m_turn = turn.Unk0x005b2c70(m_start);
        Object()->Unk0x0056af70(0.0f, true);
    }
    reinterpret_cast<CDaviGameObjectGraphicalVehicle*>(this)->Unk0x004b74a0(const_cast<float*>(p_time));
}

// GLOBAL: KNIGHTRIDER 0x00638378
float g_unk0x00638378 = 1.0f;

// GLOBAL: KNIGHTRIDER 0x0063837c
float g_unk0x0063837c = 5000.0f;

extern const float g_unk0x00610d6c;

// What a camera sees at first.
class CUnkFirstView {
public:
    CUnkFirstView();

    float m_near;   // 0x00
    float m_far;    // 0x04
    float m_aspect; // 0x08
    float m_angle;  // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x00485820
CUnkFirstView::CUnkFirstView()
    : m_near(g_unk0x00638378), m_far(g_unk0x0063837c), m_aspect(g_unk0x00610d6c),
      m_angle((float) atan2(fabs(1.0), 2.0) * 114.59155f)
{
}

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

DaviString Unk0x0048dda0(void* p_node); // small_forwards.cpp

class CNode;

class CLeaf0x004c5830 {
public:
    void Unk0x004c5830(CNode* p_unk); // leaf_getters_100c.cpp
};

struct CUnkWheelHolder {
    char m_unk0x00[0x30];
    CLeaf0x004c5830 m_list; // 0x30
};

class CDaviGameObjectSPOSimWait {
public:
    void Unk0x004b7820(CDaviGameState* p_node, int p_unk); // effect_factory_methods.cpp
};

class CDaviGameObject {
public:
    CDaviGameObject(void* p_name, void* p_type); // game_object_constructor.cpp
    virtual ~CDaviGameObject();

    // As 0x004b7b40, for taking it out of the list only.
    void Hide()
    {
        if (m_listed) {
            m_listed = false;
            if (m_holder) {
                m_holder->m_list.Unk0x004c5830(reinterpret_cast<CNode*>(m_unk0x48));
            }
            else if (m_fallback) {
                m_fallback->m_list.Unk0x004c5830(reinterpret_cast<CNode*>(m_unk0x48));
            }
        }
    }

    char m_unk0x04[0x34 - 0x04];
    CUnkWheelHolder* m_fallback; // 0x34
    char m_unk0x38[0x48 - 0x38];
    char m_unk0x48[0xa0 - 0x48];
    CUnkWheelHolder* m_holder; // 0xa0
    char m_unk0xa4[0xac - 0xa4];
    bool m_listed; // 0xac
    char m_unk0xad[0xc4 - 0xad];
};

// VTABLE: KNIGHTRIDER 0x006132d8
class CDaviGameObjectWithVehiclePhysicsWheel : public CDaviGameObject {
public:
    CDaviGameObjectWithVehiclePhysicsWheel(void* p_name, void* p_type) : CDaviGameObject(p_name, p_type) {}
};

class CDaviGameObjectWithVehiclePhysicsWheelType {
public:
    CDaviGameObject* Unk0x004be600(CDaviRCPtr<CDaviGameState> p_state, int p_a, int p_b, int p_c);

    int Number() const { return m_number; }

    char m_unk0x00[0x0c];
    int m_number; // 0x0c
};

// Does not match yet: where the holder is not set, the original takes the list before it passes the node.
// FUNCTION: KNIGHTRIDER 0x004be600
CDaviGameObject* CDaviGameObjectWithVehiclePhysicsWheelType::Unk0x004be600(
    CDaviRCPtr<CDaviGameState> p_state, int p_a, int p_b, int p_c)
{
    DaviString name = DaviString::Format("%s%d", Unk0x0048dda0(p_state.Get()).Text(), Number());
    CDaviGameObject* wheel = new CDaviGameObjectWithVehiclePhysicsWheel(&name, this);
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(wheel)->Unk0x004b7820(p_state.Get(), 0);
    wheel->Hide();
    return wheel;
}

class CUnkIdler {
public:
    void Unk0x004297c0(); // leaf_methods_three.cpp
};

struct CUnkKittPoint {
    CUnkKittPoint(float p_x, float p_y, float p_z) : x(p_x), y(p_y), z(p_z) {}

    float x;
    float y;
    float z;
};

struct CUnkKittTurn {
    float m_unk0x00[4];
};

class CUnkKittBody {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void Place(const CUnkKittPoint& p_point, const CUnkKittTurn& p_turn); // vtable+0x14
};

struct CUnkKittPhysics {
    char m_unk0x00[0x14];
    CUnkKittBody* m_body; // 0x14
};

struct CUnkKittTerrain {
    char m_unk0x00[0x28];
    float m_height; // 0x28
};

struct CUnkKittLevel {
    char m_unk0x00[0x60];
    CUnkKittTerrain* m_terrain; // 0x60
};

extern const float g_unk0x00613b5c;

// GLOBAL: KNIGHTRIDER 0x00640b50
float g_unk0x00640b50 = 2.0f;

struct CUnkKittClock {
    void SetLeft(float p_value) { m_left = p_value; }
    void Restart()
    {
        SetLeft(m_length);
        m_end = g_unk0x00613b5c;
        m_rate = 1.0f;
        m_runs = true;
    }

    float m_length; // 0x00
    float m_left;   // 0x04
    float m_end;    // 0x08
    float m_rate;   // 0x0c
    bool m_runs;    // 0x10
};

class CVehicle {
public:
    void Unk0x00510330(int p_unk0, bool p_unk1, int p_unk2);

    char m_unk0x00[0x34];
    CUnkKittLevel* m_level; // 0x34
    char m_unk0x38[0xc4 - 0x38];
    CUnkKittPhysics* m_physics; // 0xc4
    char m_unk0xc8[0x448 - 0xc8];
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x00510330
void CVehicle::Unk0x00510330(int p_unk0, bool p_unk1, int p_unk2)
{
}
#pragma auto_inline(on)

class CKittVehicle : public CVehicle {
public:
    void Unk0x00430600(int p_unk0, int p_unk1, int p_unk2);

    CUnkKittClock m_clock; // 0x448
    bool m_locked;         // 0x45c
    bool m_hasPlace;       // 0x45d
    CUnkKittPoint m_place; // 0x460
    CUnkKittTurn m_turn;   // 0x46c
    char m_unk0x47c[0x544 - 0x47c];
    int m_unk0x544; // 0x544
    char m_unk0x548[0x570 - 0x548];
    bool m_unk0x570; // 0x570
    char m_unk0x571[0x57c - 0x571];
    CUnkIdler* m_idler; // 0x57c
};

// Puts KITT back on the road: at the kept place, or where the vehicle finds one.
// Does not match yet: the original works out the height before it copies the place.
// FUNCTION: KNIGHTRIDER 0x00430600
void CKittVehicle::Unk0x00430600(int p_unk0, int p_unk1, int p_unk2)
{
    if (m_locked) {
        return;
    }
    m_idler->Unk0x004297c0();
    m_clock.Restart();
    if (m_hasPlace) {
        CUnkKittPoint place =
            CUnkKittPoint(m_place.x, m_place.y, m_level->m_terrain->m_height * g_unk0x00640b50 + m_place.z);
        m_physics->m_body->Place(place, m_turn);
    }
    else {
        m_unk0x544 = 0;
        Unk0x00510330(p_unk0, m_unk0x570, p_unk2);
    }
}

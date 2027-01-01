// One step of a vehicle: its state, its effects, its place in the scene and its sounds. CVehicle and CVehicleBase are the
// game's names (from its RTTI), the others are ours.

struct CUnkVector {
    CUnkVector() {}
    CUnkVector(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

inline CUnkVector operator-(const CUnkVector& p_first, const CUnkVector& p_second)
{
    return CUnkVector(p_first.m_x - p_second.m_x, p_first.m_y - p_second.m_y, p_first.m_z - p_second.m_z);
}

inline CUnkVector operator+(const CUnkVector& p_first, const CUnkVector& p_second)
{
    return CUnkVector(p_first.m_x + p_second.m_x, p_first.m_y + p_second.m_y, p_first.m_z + p_second.m_z);
}

struct CUnkPlacing {
    float m_turn[9];    // 0x00
    CUnkVector m_place; // 0x24
    float m_scale;      // 0x30
};

struct CUnkBall {
    CUnkVector m_middle; // 0x00
    float m_radius;      // 0x0c
};

// A node of the scene.
class CUnkPlacedNode {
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
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5c();
    virtual void Unk0x60(float p_time, bool p_unk); // vtable+0x60

    char m_unk0x04[0x1c - 0x04];
    CUnkBall m_bound;    // 0x1c
    CUnkPlacing m_own;   // 0x2c
    CUnkPlacing m_world; // 0x60: 0x00485c60 makes it from that of the parent and its own
};

void Unk0x00485c60(CUnkPlacedNode* p_node, bool p_below);

class CUnk0x00502af0 {
public:
    CUnk0x00502af0(); // leaf_methods_three.cpp

    bool m_recalcNormals; // 0x00
    bool m_lights;        // 0x01
    bool m_particles;     // 0x02
    bool m_morphing;      // 0x03
    char m_unk0x04[4];
    bool m_unk0x08;
    char m_unk0x09[0x1c - 0x09];
};

extern CUnk0x00502af0* g_unk0x0065bcc8; // twin_copies.cpp
CUnk0x00502af0* Unk0x0050a600();        // twin_copies.cpp

static inline CUnk0x00502af0* Options()
{
    if (!g_unk0x0065bcc8) {
        g_unk0x0065bcc8 = new CUnk0x00502af0;
    }
    return g_unk0x0065bcc8;
}

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4; // the sounds, of car_settings.cpp

struct CUnkSoundSwitch {
    char m_unk0x00[0x38];
    bool m_on; // 0x38
};

struct CUnkArgs0x0050af30;

class CUnkVehicleSlots {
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
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5c();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6c();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void Unk0x7c(int p_unk0, bool p_unk1, bool p_unk2); // vtable+0x7c: 0x00510330
};

class CVehicleBase : public CUnkVehicleSlots {
public:
    void Unk0x0050af30(CUnkArgs0x0050af30* p_args); // leaf_constructors_sounds.cpp
};

class CUnkShownEngine;

class CUnkEngineEffects {
public:
    void Unk0x0050e1f0(int p_unused, CUnkShownEngine* p_engine); // leaf_methods_three.cpp
};

class CUnkThrice {
public:
    void Unk0x005069c0(float p_value); // leaf_methods_three.cpp
};

class CUnk0x004ffb60 {
public:
    bool Unk0x004ffb60(); // leaf_methods_searches.cpp
};

struct CUnkPiece;

class CUnkPieceSink {
public:
    void Unk0x004b6d90(CUnkPiece* p_piece); // tiny_calls2.cpp
};

class CDaviGameObjectGraphicalVehicle {
public:
    void Unk0x004b74a0(void* p_unk); // leaf_methods_three.cpp
};

class CUnk0x005161a0 {
public:
    void Unk0x005161a0(const float* p_point); // leaf_methods_one.cpp
};

struct CUnkShownKind {
    char m_unk0x00[0x0d];
    bool m_shown; // 0x0d
};

struct CUnkVehicleTick; // vehicle_sounds_step.cpp: what p_time points to

class CVehicle : public CVehicleBase {
public:
    void Unk0x0050a400(float* p_time);
    void Unk0x0050eb50(bool p_heard, const CUnkVehicleTick* p_tick); // vehicle_sounds_step.cpp

    CUnkPlacedNode* Node() { return m_hasNode ? m_node : 0; }

    char m_unk0x004[0x38 - 0x04];
    CUnkPieceSink* m_sink; // 0x38
    char m_unk0x3c[0x44 - 0x3c];
    CUnkShownKind* m_kind; // 0x44
    char m_unk0x48[0x94 - 0x48];
    bool m_hasNode;         // 0x94
    CUnkPlacedNode* m_node; // 0x98: not to be used without m_hasNode
    char m_unk0x09c[0xd0 - 0x9c];
    CUnkThrice* m_shape; // 0xd0
    char m_unk0x0d4[0x27c - 0xd4];
    CUnkEngineEffects* m_effects; // 0x27c
    CUnk0x005161a0* m_unk0x280;
    char m_unk0x284[0x308 - 0x284];
    bool m_unk0x308; // 0x005105c0 (leaf_getters_100c.cpp) sets it and the next two
    int m_unk0x30c;
    bool m_unk0x310;
};

static inline float Value(const float* p_value)
{
    return *p_value;
}

// FUNCTION: KNIGHTRIDER 0x0050a400
void CVehicle::Unk0x0050a400(float* p_time)
{
    CUnkVector before = Node()->m_own.m_place;
    if (m_unk0x308) {
        Unk0x7c(m_unk0x30c, m_unk0x310, true);
        m_unk0x308 = false;
    }
    Unk0x0050af30(reinterpret_cast<CUnkArgs0x0050af30*>(p_time));
    if (m_effects) {
        m_effects->Unk0x0050e1f0(reinterpret_cast<int>(p_time), reinterpret_cast<CUnkShownEngine*>(this));
    }
    if (Unk0x0050a600()->m_morphing) {
        m_shape->Unk0x005069c0(Value(p_time));
    }
    if (reinterpret_cast<CUnk0x004ffb60*>(m_shape)->Unk0x004ffb60()) {
        CUnkPlacedNode* node = Node();
        node->m_world = node->m_own;
        CUnkVector moved = node->m_own.m_place - before;
        CUnkBall bound = node->m_bound;
        bound.m_middle = bound.m_middle + moved;
        node->m_bound = bound;
    }
    else if (Options()->m_unk0x08) {
        Unk0x00485c60(Node(), true);
    }
    else {
        Node()->Unk0x60(-1.0f, true);
    }
    if (m_sink) {
        m_sink->Unk0x004b6d90(reinterpret_cast<CUnkPiece*>(this));
    }
    if (reinterpret_cast<CUnkSoundSwitch*>(g_unk0x0065b5f4)->m_on) {
        Unk0x0050eb50(m_kind->m_shown, reinterpret_cast<const CUnkVehicleTick*>(p_time));
    }
    reinterpret_cast<CDaviGameObjectGraphicalVehicle*>(this)->Unk0x004b74a0(p_time);
    m_unk0x280->Unk0x005161a0(p_time);
}

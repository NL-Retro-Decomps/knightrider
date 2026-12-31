// The controller that drives a vehicle on skis starts out. All names but those of the classes are ours.

struct CUnkTriple3 {
    float x;
    float y;
    float z;
};

extern CUnkTriple3 g_unk0x0065ce60; // the zero vector, defined in small_vectors.cpp

// What no motion is larger than.
// GLOBAL: KNIGHTRIDER 0x00613568
extern const float g_unk0x00613568 = 1000000.0f;

struct CUnkMotionTemplate;

class CUnkIpionMember {
public:
    CUnkIpionMember(); // 0x00441270

    char m_unk0x00[0x24];
};

class CUnk0x004cc150 : public CUnkIpionMember {
public:
    CUnk0x004cc150(); // twin_copies.cpp
    const CUnkMotionTemplate* Template() const { return reinterpret_cast<const CUnkMotionTemplate*>(this); }
};

struct CUnkSize {
    void Set(float p_x, float p_y, float p_z)
    {
        m_x = p_x;
        m_y = p_y;
        m_z = p_z;
    }

    float m_x;
    float m_y;
    float m_z;
};

class CPhysicalControllerMotion {
public:
    CPhysicalControllerMotion(void* p_object, const CUnkMotionTemplate* p_template); // 0x004cc160
    virtual ~CPhysicalControllerMotion();

    char m_unk0x04[0x34 - 0x04];
    CUnkSize m_size; // 0x34
    char m_unk0x40[0x64 - 0x40];
};

struct CUnkSkiVehicle {
    char m_unk0x00[0x0c];
    void* m_body; // 0x0c
    char m_unk0x10[0x1b4 - 0x10];
    int m_wheelCount; // 0x1b4
    void* Body() const { return m_body; }
};

struct CUnkSkiWheel {
    float m_unk0x00;
    float m_unk0x04;
    float m_unk0x08;
    float m_unk0x0c;

    void Reset()
    {
        m_unk0x00 = 0.0f;
        m_unk0x04 = 0.0f;
        m_unk0x08 = -1.0f;
    }
};

// The vtable is annotated in deleting_destructors3.cpp.
class CSkiModeController : public CPhysicalControllerMotion {
public:
    CSkiModeController(CUnkSkiVehicle* p_vehicle);
    virtual ~CSkiModeController();

    float m_unk0x64;
    float m_unk0x68;
    float m_unk0x6c;
    float m_unk0x70;
    float m_unk0x74;
    float m_unk0x78;
    float m_unk0x7c;
    float m_unk0x80;
    float m_unk0x84;
    float m_unk0x88;
    int m_unk0x8c;
    float m_unk0x90;
    float m_unk0x94;
    float m_unk0x98;
    CUnkSkiVehicle* m_vehicle; // 0x9c
    int m_unk0xa0;
    int m_unk0xa4;
    int m_unk0xa8;
    float m_unk0xac[4];
    int m_unk0xbc;
    bool m_unk0xc0;
    bool m_unk0xc1;
    int m_unk0xc4;
    int m_unk0xc8;
    int m_unk0xcc;
    CUnkSkiWheel m_wheels[4]; // 0xd0
    CUnkTriple3 m_unk0x110;
    CUnkTriple3 m_unk0x11c;
    CUnkTriple3 m_unk0x128[6];
};

// FUNCTION: KNIGHTRIDER 0x00428640
CSkiModeController::CSkiModeController(CUnkSkiVehicle* p_vehicle)
    : CPhysicalControllerMotion(p_vehicle->Body(), reinterpret_cast<const CUnkMotionTemplate*>(&CUnk0x004cc150())),
      m_unk0x64(0.95f), m_unk0x68(6.0f), m_unk0x6c(1.0f), m_unk0x70(0.0f), m_unk0x74(5.0f), m_unk0x78(1.0f),
      m_unk0x7c(1.0f), m_unk0x80(0.5f), m_unk0x84(2.5f), m_unk0x88(0.5f), m_unk0x8c(2), m_unk0x90(0.6f),
      m_unk0x94(10.0f), m_unk0x98(0.5f), m_vehicle(p_vehicle), m_unk0xa0(0), m_unk0xa4(0), m_unk0xa8(0),
      m_unk0xbc(0), m_unk0xc0(false), m_unk0xc1(false), m_unk0xc4(0), m_unk0xc8(0), m_unk0xcc(0),
      m_unk0x110(g_unk0x0065ce60), m_unk0x11c(g_unk0x0065ce60)
{
    m_size.Set(g_unk0x00613568, g_unk0x00613568, g_unk0x00613568);
    for (int i = 0; i < m_vehicle->m_wheelCount; i++) {
        m_wheels[i].Reset();
    }
    m_unk0xac[0] = -1.0f;
    m_unk0xac[1] = -1.0f;
    m_unk0xac[2] = -1.0f;
    m_unk0xac[3] = -1.0f;
    m_unk0x128[0] = g_unk0x0065ce60;
    m_unk0x128[1] = g_unk0x0065ce60;
    m_unk0x128[2] = g_unk0x0065ce60;
    m_unk0x128[3] = g_unk0x0065ce60;
    m_unk0x128[4] = g_unk0x0065ce60;
    m_unk0x128[5] = g_unk0x0065ce60;
}

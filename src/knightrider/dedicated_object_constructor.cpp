// The constructor of CAppGameObjectDedicated. The class names are the game's (from its RTTI); the member names are
// ours.

extern const float g_unk0x00613b5c; // -1.0

class CAppGameObjectDedicatedType;

class CDaviGameObjectEntity {
public:
    CDaviGameObjectEntity(void* p_unk, void* p_type);
    virtual ~CDaviGameObjectEntity();

    char m_unk0x04[0xc8];
};

class CRaceGameObjectEntity : public CDaviGameObjectEntity {
public:
    CRaceGameObjectEntity(void* p_unk, void* p_type); // forwarding_constructors_two.cpp
    virtual ~CRaceGameObjectEntity();

    int m_unk0xcc;
};

struct CUnkLampState {
    CUnkLampState(); // tiny_methods3.cpp

    bool m_unk0x00;
    bool m_unk0x01;
    float m_unk0x04[5];
};

class CUnk0x0052a030 {
public:
    CUnk0x0052a030(); // small_methods2.cpp

    int m_unk0x00;
};

// VTABLE: KNIGHTRIDER 0x00615fe8
class CAppGameObjectDedicated : public CRaceGameObjectEntity {
public:
    CAppGameObjectDedicated(void* p_unk, CAppGameObjectDedicatedType* p_type);
    virtual ~CAppGameObjectDedicated(); // dedicated_object_end.cpp

    bool m_unk0xd0;
    bool m_unk0xd1;
    CUnkLampState m_lamps;       // 0xd4
    CUnk0x0052a030 m_unk0xec;    // 0xec
    int m_unk0xf0;
    int m_unk0xf4;
    int m_unk0xf8;
    int m_unk0xfc;
    int m_unk0x100;
    int m_unk0x104;
    int m_unk0x108;
    int m_unk0x10c;
    float m_unk0x110;
    float m_unk0x114;
    float m_unk0x118;
    bool m_unk0x11c;
    bool m_unk0x11d;
    bool m_unk0x11e;
    bool m_unk0x11f;
    float m_unk0x120;
    float m_unk0x124;
    float m_unk0x128;
    float m_unk0x12c;
    bool m_unk0x130;
    int m_unk0x134;
};

// FUNCTION: KNIGHTRIDER 0x00529240
CAppGameObjectDedicated::CAppGameObjectDedicated(void* p_unk, CAppGameObjectDedicatedType* p_type)
    : CRaceGameObjectEntity(p_unk, p_type), m_unk0xd0(false), m_unk0xd1(false), m_unk0xf0(-1), m_unk0xf4(0),
      m_unk0xf8(0), m_unk0xfc(0), m_unk0x100(0), m_unk0x104(0), m_unk0x108(0), m_unk0x110(-1.0f),
      m_unk0x114(-1.0f), m_unk0x118(-1.0f), m_unk0x11c(false), m_unk0x11e(true), m_unk0x11f(false),
      m_unk0x120(1.0f), m_unk0x124(g_unk0x00613b5c), m_unk0x128(g_unk0x00613b5c), m_unk0x12c(1.0f),
      m_unk0x130(true), m_unk0x134(0)
{
}

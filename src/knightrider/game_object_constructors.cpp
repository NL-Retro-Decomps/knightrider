// Constructors of game objects. The class names are the game's (from its RTTI); the member names are ours.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CDaviGameObject {
public:
    CDaviGameObject(void* p_name, void* p_type); // game_object_constructor.cpp
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc0];
};

// VTABLE: KNIGHTRIDER 0x0060f190
class CGOMine : public CDaviGameObject {
public:
    CGOMine(void* p_name, void* p_type);

    bool m_unk0xc4;
    int m_unk0xc8;
    int m_unk0xcc;
    int m_unk0xd0;
    int m_unk0xd4;
    int m_unk0xd8;
    int m_unk0xdc;
    int m_unk0xe0;
    int m_unk0xe4;
    int m_unk0xe8;
    int m_unk0xec;
    int m_unk0xf0;
    int m_unk0xf4;
    int m_unk0xf8;
    float m_unk0xfc;
    bool m_unk0x100;
    int m_unk0x104;
    int m_unk0x108;
    int m_unk0x10c;
    int m_unk0x110;
    int m_unk0x114;
    int m_unk0x118;
    int m_unk0x11c;
    int m_unk0x120;
    int m_unk0x124;
    int m_unk0x128;
    int m_unk0x12c;
    int m_unk0x130;
};

// FUNCTION: KNIGHTRIDER 0x00423b00
CGOMine::CGOMine(void* p_name, void* p_type)
    : CDaviGameObject(p_name, p_type), m_unk0xc4(true), m_unk0xc8(0), m_unk0xcc(0), m_unk0xd0(0), m_unk0xd4(0),
      m_unk0xd8(0), m_unk0xdc(0), m_unk0xe0(0), m_unk0xe4(0), m_unk0xe8(0), m_unk0xf0(-1), m_unk0xf4(0),
      m_unk0xf8(0), m_unk0xfc(0.1f), m_unk0x100(true), m_unk0x104(0), m_unk0x108(0), m_unk0x10c(0), m_unk0x110(0),
      m_unk0x114(0), m_unk0x118(0), m_unk0x11c(0), m_unk0x120(0), m_unk0x124(0), m_unk0x128(0), m_unk0x12c(0),
      m_unk0x130(0)
{
}

// VTABLE: KNIGHTRIDER 0x0060f118
class CGOCustomTrafficController : public CDaviGameObject {
public:
    CGOCustomTrafficController(void* p_name, void* p_type);

    float m_unk0xc4;
    bool m_unk0xc8;
    bool m_unk0xc9;
    char m_unk0xca[0xd8 - 0xca];
    int m_unk0xd8;
    int m_unk0xdc;
    CDaviRCPtr<CDaviRC> m_unk0xe0;
    CDaviRCPtr<CDaviRC> m_unk0xe4;
    int m_unk0xe8;
    int m_unk0xec;
    int m_unk0xf0;
};

// FUNCTION: KNIGHTRIDER 0x00422cd0
CGOCustomTrafficController::CGOCustomTrafficController(void* p_name, void* p_type)
    : CDaviGameObject(p_name, p_type), m_unk0xc4(5.0f), m_unk0xc8(true), m_unk0xc9(false), m_unk0xd8(0),
      m_unk0xdc(10), m_unk0xe8(-1), m_unk0xf0(1)
{
    m_unk0xe0 = 0;
    m_unk0xe4 = 0;
}

// The constructors of the mouse and joystick devices. The class names are the game's (from its RTTI); the member
// names are ours. The base constructor is a stub in object_constructors_two.cpp.

class CDaviDirectInputDevice {
public:
    CDaviDirectInputDevice();
    virtual ~CDaviDirectInputDevice();

    char m_unk0x04[0x7c];
};

// The two ends of an axis.
struct CUnkAxisRange {
    CUnkAxisRange(int p_min, int p_max) : m_min(p_min), m_max(p_max) {}

    int m_min;
    int m_max;
};

// The same, set from the other end.
struct CUnkAxisRangeBack {
    CUnkAxisRangeBack(int p_min, int p_max)
    {
        m_max = p_max;
        m_min = p_min;
    }

    int m_min;
    int m_max;
};

class CDaviMouseDevice : public CDaviDirectInputDevice {
public:
    CDaviMouseDevice();

    int m_unk0x80;
    int m_unk0x84;
    char m_unk0x88[0x10];
    int m_unk0x98;
    int m_unk0x9c;
    int m_unk0xa0;
    int m_unk0xa4;
    int m_unk0xa8;
    int m_unk0xac;
    CUnkAxisRange m_unk0xb0;
    CUnkAxisRangeBack m_unk0xb8;
    float m_unk0xc0;
};

class CDaviJoystickDevice : public CDaviDirectInputDevice {
public:
    CDaviJoystickDevice();

    int m_unk0x80;
    int m_unk0x84;
    char m_unk0x88[0x50];
    CUnkAxisRange m_unk0xd8;
    CUnkAxisRange m_unk0xe0;
    CUnkAxisRange m_unk0xe8;
    int m_unk0xf0;
    int m_unk0xf4;
    int m_unk0xf8;
    int m_unk0xfc;
    int m_unk0x100;
    int m_unk0x104;
    float m_unk0x108;
    float m_unk0x10c;
};

// FUNCTION: KNIGHTRIDER 0x004c8c70
CDaviMouseDevice::CDaviMouseDevice()
    : m_unk0x80(0), m_unk0x84(0), m_unk0x98(0), m_unk0x9c(0), m_unk0xa0(0), m_unk0xa4(0), m_unk0xa8(0), m_unk0xac(0), m_unk0xb0(-500, 500), m_unk0xb8(-500, 500), m_unk0xc0(0.5f)
{
}

// FUNCTION: KNIGHTRIDER 0x004c78a0
CDaviJoystickDevice::CDaviJoystickDevice()
    : m_unk0x80(0), m_unk0x84(0), m_unk0xf0(0), m_unk0xf4(0), m_unk0xf8(0), m_unk0xfc(0), m_unk0x100(0), m_unk0x104(0), m_unk0xd8(-1000, 1000), m_unk0xe0(-1000, 1000),
      m_unk0xe8(-1000, 1000), m_unk0x108(0.9f), m_unk0x10c(0.5f)
{
}

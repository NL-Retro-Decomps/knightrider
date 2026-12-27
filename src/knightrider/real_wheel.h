#ifndef REAL_WHEEL_H
#define REAL_WHEEL_H

// The names in this file are ours.

struct WheelBody;

class RealWheel {
public:
    bool Unk0x004cd380();

    char m_unk0x00[0x0c];
    WheelBody* m_unk0x0c;
    char m_unk0x10[0x18];
    int m_unk0x28;
    int m_unk0x2c;
    int m_unk0x30;
    char m_unk0x34[0x80];
    int m_unk0xb4;
};

#endif

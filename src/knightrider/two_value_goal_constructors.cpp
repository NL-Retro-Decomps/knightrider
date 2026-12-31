// The constructors of five goals of the computer drivers that take two or three values. The class names are the game's
// (from its RTTI); members and method names are ours.

#include "zeroed.h"

class CAIGoalComponent {
public:
    virtual ~CAIGoalComponent();
};

class CAIGoal : public CAIGoalComponent {
public:
    CAIGoal(void* p_unk);

    void* m_unk0x04;
    bool m_unk0x08;
    bool m_unk0x09;
};

class CAIGoalSettings522050 {
public:
    void Unk0x00522050();
};

// VTABLE: KNIGHTRIDER 0x00615bec
class CAIGoalBackup : public CAIGoal {
public:
    CAIGoalBackup(int p_first, int p_second);

    CUnkPreset<int> m_unk0x0c;
    float m_unk0x10;
    float m_unk0x14;
    float m_unk0x18;
    float m_unk0x1c;
    bool m_unk0x20;
    int m_unk0x24;
    int m_unk0x28;
    float m_unk0x2c;
    float m_unk0x30;
    CUnkPreset<int> m_unk0x34;
    int m_unk0x38;
    int m_unk0x3c;
    int m_unk0x40;
    int m_unk0x44;
};

// FUNCTION: KNIGHTRIDER 0x00521fd0
CAIGoalBackup::CAIGoalBackup(int p_first, int p_second)
    : CAIGoal(reinterpret_cast<void*>(p_first)), m_unk0x0c(p_second), m_unk0x10(5.0f), m_unk0x14(10.0f), m_unk0x18(6.0f), m_unk0x1c(30.0f), m_unk0x20(true),
      m_unk0x24(15), m_unk0x28(13), m_unk0x2c(15.0f), m_unk0x30(10.0f), m_unk0x34(0), m_unk0x38(0), m_unk0x3c(0),
      m_unk0x40(0), m_unk0x44(0)
{
    reinterpret_cast<CAIGoalSettings522050*>(this)->Unk0x00522050();
}

class CAIGoalSettings523220 {
public:
    void Unk0x00523220();
};

// VTABLE: KNIGHTRIDER 0x00615c98
class CAIGoalBreakFree : public CAIGoal {
public:
    CAIGoalBreakFree(int p_first, int p_second);

    CUnkPreset<int> m_unk0x0c;
    float m_unk0x10;
    float m_unk0x14;
    float m_unk0x18;
    float m_unk0x1c;
    bool m_unk0x20;
    int m_unk0x24;
    int m_unk0x28;
    float m_unk0x2c;
    float m_unk0x30;
    CUnkPreset<int> m_unk0x34;
    int m_unk0x38;
    int m_unk0x3c;
    int m_unk0x40;
    int m_unk0x44;
};

// FUNCTION: KNIGHTRIDER 0x005231a0
CAIGoalBreakFree::CAIGoalBreakFree(int p_first, int p_second)
    : CAIGoal(reinterpret_cast<void*>(p_first)), m_unk0x0c(p_second), m_unk0x10(5.0f), m_unk0x14(10.0f), m_unk0x18(6.0f), m_unk0x1c(30.0f), m_unk0x20(true),
      m_unk0x24(15), m_unk0x28(13), m_unk0x2c(15.0f), m_unk0x30(10.0f), m_unk0x34(0), m_unk0x38(0), m_unk0x3c(0),
      m_unk0x40(0), m_unk0x44(0)
{
    reinterpret_cast<CAIGoalSettings523220*>(this)->Unk0x00523220();
}

class CAIGoalSettings524b90 {
public:
    void Unk0x00524b90();
};

class CAIGoalCutoff : public CAIGoal {
public:
    CAIGoalCutoff(int p_first, int p_second);

    int m_unk0x0c;
    float m_unk0x10;
    float m_unk0x14;
    float m_unk0x18;
    float m_unk0x1c;
    float m_unk0x20;
    float m_unk0x24;
    CUnkZeroed<int> m_unk0x28;
};

// FUNCTION: KNIGHTRIDER 0x00524ac0
CAIGoalCutoff::CAIGoalCutoff(int p_first, int p_second)
    : CAIGoal(reinterpret_cast<void*>(p_first)), m_unk0x0c(p_second), m_unk0x10(100.0f), m_unk0x14(100.0f), m_unk0x18(30.0f), m_unk0x1c(-40.0f), m_unk0x20(-200.0f),
      m_unk0x24(10.0f)
{
    reinterpret_cast<CAIGoalSettings524b90*>(this)->Unk0x00524b90();
}

class CAIGoalSettings525ae0 {
public:
    void Unk0x00525ae0();
};

// VTABLE: KNIGHTRIDER 0x00615d8c
class CAIGoalHinder : public CAIGoal {
public:
    CAIGoalHinder(int p_first, int p_second);

    int m_unk0x0c;
    float m_unk0x10;
    float m_unk0x14;
    float m_unk0x18;
    float m_unk0x1c;
    float m_unk0x20;
    int m_unk0x24;
    float m_unk0x28;
    float m_unk0x2c;
    float m_unk0x30;
    int m_unk0x34;
};

// FUNCTION: KNIGHTRIDER 0x00525a80
CAIGoalHinder::CAIGoalHinder(int p_first, int p_second)
    : CAIGoal(reinterpret_cast<void*>(p_first)), m_unk0x0c(p_second), m_unk0x10(300.0f), m_unk0x14(30.0f), m_unk0x18(100.0f), m_unk0x1c(20.0f), m_unk0x20(20.0f),
      m_unk0x28(5.0f), m_unk0x2c(30.0f), m_unk0x30(-5.0f), m_unk0x34(0)
{
    reinterpret_cast<CAIGoalSettings525ae0*>(this)->Unk0x00525ae0();
}

class CAIGoalSettings5254a0 {
public:
    void Unk0x005254a0();
};

// VTABLE: KNIGHTRIDER 0x00615d60
class CAIGoalRam : public CAIGoal {
public:
    CAIGoalRam(int p_first, int p_second, int p_third);

    int m_unk0x0c;
    float m_unk0x10;
    float m_unk0x14;
    float m_unk0x18;
    float m_unk0x1c;
    float m_unk0x20;
    bool m_unk0x24;
    bool m_unk0x25;
    bool m_unk0x26;
    int m_unk0x28;
};

// FUNCTION: KNIGHTRIDER 0x00525440
CAIGoalRam::CAIGoalRam(int p_first, int p_second, int p_third)
    : CAIGoal(reinterpret_cast<void*>(p_first)), m_unk0x0c(p_third), m_unk0x10(0.35f), m_unk0x14(0.7f),
      m_unk0x18(50.0f), m_unk0x1c(20.0f), m_unk0x20(100.0f), m_unk0x24(false), m_unk0x25(true), m_unk0x26(true),
      m_unk0x28(p_second)
{
    reinterpret_cast<CAIGoalSettings5254a0*>(this)->Unk0x005254a0();
}

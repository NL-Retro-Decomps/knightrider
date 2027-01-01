// Constructors of classes whose bases are written elsewhere. The class names are the game's (from its RTTI); the
// member names are ours and many types are not known.

#include "davi_string.h"

class CAIGoal {
public:
    CAIGoal(void* p_unk);
    virtual ~CAIGoal();

    char m_unk0x04[8];
};

// VTABLE: KNIGHTRIDER 0x00615db8
class CAIGoalWithTarget : public CAIGoal {
public:
    CAIGoalWithTarget(void* p_unk, void* p_target);
    virtual ~CAIGoalWithTarget();

    void* m_target; // 0x0c
    int m_unk0x10;
};

// FUNCTION: KNIGHTRIDER 0x00526280
CAIGoalWithTarget::CAIGoalWithTarget(void* p_unk, void* p_target) : CAIGoal(p_unk), m_target(p_target), m_unk0x10(0)
{
}

class CAppMenuWindowBaseType {
public:
    CAppMenuWindowBaseType(const DaviString& p_name);
    virtual ~CAppMenuWindowBaseType();

    char m_unk0x04[0x48];
};

// VTABLE: KNIGHTRIDER 0x00616be4
class CAppDbMenuWindowBaseType : public CAppMenuWindowBaseType {
public:
    CAppDbMenuWindowBaseType(const DaviString& p_name, int p_unk0, int p_unk1);
    virtual ~CAppDbMenuWindowBaseType();

    int m_unk0x4c;
    int m_unk0x50;
};

// FUNCTION: KNIGHTRIDER 0x0053dea0
CAppDbMenuWindowBaseType::CAppDbMenuWindowBaseType(const DaviString& p_name, int p_unk0, int p_unk1)
    : CAppMenuWindowBaseType(p_name), m_unk0x4c(p_unk0), m_unk0x50(p_unk1)
{
}

class CUnkStopwatch {
public:
    CUnkStopwatch();
    virtual ~CUnkStopwatch();

    char m_unk0x04[0x1c];
};

// 0x004b44f0 (leaf_methods_thirteen.cpp) makes a new frame: a step that is longer than 0x2c (the comparison is at
// 0x004b452a) becomes that long, and what was cut off is added to 0x30.
// VTABLE: KNIGHTRIDER 0x00612cc0
class CDaviGameClock : public CUnkStopwatch {
public:
    CDaviGameClock(float p_maxStep);
    virtual ~CDaviGameClock();

    float m_now;     // 0x20
    float m_step;    // 0x24
    int m_frames;    // 0x28
    float m_maxStep; // 0x2c
    float m_lost;    // 0x30
};

// FUNCTION: KNIGHTRIDER 0x004b44b0
CDaviGameClock::CDaviGameClock(float p_maxStep)
    : m_now(0.0f), m_step(0.0f), m_frames(0), m_maxStep(p_maxStep), m_lost(0.0f)
{
}

// VTABLE: KNIGHTRIDER 0x0060edb8
class CAppOverlayController {
public:
    CAppOverlayController(int p_unk);
    virtual ~CAppOverlayController();

    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    int m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20;
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0041c160
CAppOverlayController::CAppOverlayController(int p_unk)
    : m_unk0x04(0), m_unk0x08(p_unk), m_unk0x0c(0), m_unk0x10(0), m_unk0x14(0), m_unk0x18(0), m_unk0x1c(0),
      m_unk0x20(0)
{
}
#pragma auto_inline(on)

// VTABLE: KNIGHTRIDER 0x0060edc8
class CAppOverlayControllerKittInfo : public CAppOverlayController {
public:
    CAppOverlayControllerKittInfo(int p_unk);
    virtual ~CAppOverlayControllerKittInfo();

    int m_unk0x24;
    int m_unk0x28;
    int m_unk0x2c;
    int m_unk0x30;
    int m_unk0x34;
    int m_unk0x38;
    int m_unk0x3c;
    int m_unk0x40;
    int m_unk0x44;
    int m_unk0x48;
    int m_unk0x4c;
    int m_unk0x50;
    int m_unk0x54;
    int m_unk0x58;
    int m_unk0x5c;
    DaviString m_unk0x60;
    int m_unk0x64;
    int m_unk0x68;
    bool m_unk0x6c;
    int m_unk0x70;
    int m_unk0x74;
    int m_unk0x78;
    int m_unk0x7c;
    float m_unk0x80;
};

// FUNCTION: KNIGHTRIDER 0x0041c4a0
CAppOverlayControllerKittInfo::CAppOverlayControllerKittInfo(int p_unk)
    : CAppOverlayController(p_unk), m_unk0x24(0), m_unk0x28(0), m_unk0x2c(0), m_unk0x30(0), m_unk0x34(0), m_unk0x38(0), m_unk0x3c(0), m_unk0x40(0), m_unk0x44(0), m_unk0x48(0), m_unk0x4c(0), m_unk0x50(0), m_unk0x54(0), m_unk0x58(0), m_unk0x5c(0), m_unk0x64(0), m_unk0x68(0), m_unk0x6c(false),
      m_unk0x70(0), m_unk0x78(0), m_unk0x7c(0), m_unk0x80(1.0f)
{
}

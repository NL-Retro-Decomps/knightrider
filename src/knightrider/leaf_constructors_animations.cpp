// Constructors of the intro camera animation and the drive goal (CAIGoalDrive in the game's RTTI). The other class
// names that are not the game's, and the member names, are ours.

#include "davi_rc.h"
#include "davi_string.h"
#include "zeroed.h"

class CDaviGameObjectIntroCameraAnimationType;

class CDaviRaceGameObjectAnimationType;

class CDaviRaceGameObjectAnimation {
public:
    CDaviRaceGameObjectAnimation(void* p_unk, CDaviRaceGameObjectAnimationType* p_type);
    virtual ~CDaviRaceGameObjectAnimation();

    char m_unk0x04[0xc0];
};

class CDaviGameObjectIntroCameraAnimation : public CDaviRaceGameObjectAnimation {
public:
    CDaviGameObjectIntroCameraAnimation(void* p_unk, CDaviGameObjectIntroCameraAnimationType* p_type);
    virtual ~CDaviGameObjectIntroCameraAnimation();

    int m_unk0xc4;
    bool m_unk0xc8;
    int m_unk0xcc;
    DaviString m_unk0xd0;
    int m_unk0xd4;
    int m_unk0xd8;
};

// FUNCTION: KNIGHTRIDER 0x0043ada0
CDaviGameObjectIntroCameraAnimation::CDaviGameObjectIntroCameraAnimation(
    void* p_unk, CDaviGameObjectIntroCameraAnimationType* p_type)
    : CDaviRaceGameObjectAnimation(p_unk, reinterpret_cast<CDaviRaceGameObjectAnimationType*>(p_type)),
      m_unk0xc4(0), m_unk0xc8(false), m_unk0xcc(0), m_unk0xd0("None"),
      m_unk0xd4(0), m_unk0xd8(0)
{
}

class CAIGoal {
public:
    CAIGoal(void* p_unk);
    virtual ~CAIGoal();

    void* m_unk0x04;
    bool m_unk0x08;
    bool m_unk0x09;
};

class CAIGoalSettings519550 {
public:
    void Unk0x00519550();
};

// VTABLE: KNIGHTRIDER 0x00615480
class CUnk0x005194f0 : public CAIGoal {
public:
    CUnk0x005194f0(int p_first, int p_second);
    virtual ~CUnk0x005194f0();

    CUnkPreset<int> m_owner; // 0x0c
    CUnkPreset<float> m_unk0x10;
    CUnkPreset<float> m_unk0x14;
    CUnkPreset<float> m_unk0x18;
    CUnkPreset<float> m_unk0x1c;
    CUnkPreset<float> m_unk0x20;
    CUnkPreset<bool> m_unk0x24;
    CUnkPreset<bool> m_unk0x25;
};

// FUNCTION: KNIGHTRIDER 0x005194f0
CUnk0x005194f0::CUnk0x005194f0(int p_first, int p_second)
    : CAIGoal(reinterpret_cast<void*>(p_first)), m_owner(p_second), m_unk0x10(0.35f), m_unk0x14(0.7f), m_unk0x18(50.0f), m_unk0x1c(20.0f),
      m_unk0x20(100.0f), m_unk0x24(false), m_unk0x25(true)
{
    reinterpret_cast<CAIGoalSettings519550*>(this)->Unk0x00519550();
}

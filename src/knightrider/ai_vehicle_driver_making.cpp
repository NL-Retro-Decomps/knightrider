// The constructor of a driver that the computer plays. CAIVehicleDriver and CAIGoalManager are the game's names (from its
// RTTI), the others are ours.

#include "davi_array.h"
#include "davi_string.h"

extern const float g_unk0x00613b5c; // -1.0

class CUnkSettingsRoot {
public:
    CUnkSettingsRoot(int p_unk0, int p_unk1, int p_unk2); // 0x0050d5c0, not written yet
    virtual ~CUnkSettingsRoot();

    char m_unk0x04[0x108 - 0x04];
};

class CAIGoalManager {
public:
    CAIGoalManager(); // goal_manager_constructors.cpp

    int m_unk0x00[3];
};

class CLeaf0x00519b70 {
public:
    CLeaf0x00519b70* Unk0x00519b70(); // leaf_getters_100c.cpp: its constructor

    int m_unk0x00[3];
};

struct CUnkMood {
    CUnkMood() { reinterpret_cast<CLeaf0x00519b70*>(this)->Unk0x00519b70(); }

    int m_unk0x00[3];
};

// Found by trying: with these together the original's order comes out.
struct CUnkMoods {
    CUnkMoods() : m_unk0x00(0), m_unk0x04(1), m_unk0x08(2) {}

    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
    CUnkMood m_mood; // 0x0c
};

// What the driver is made for.
struct CUnkDriverOrder {
    char m_unk0x00[0x0c];
    int m_number; // 0x0c
};

class CAIVehicleDriver : public CUnkSettingsRoot {
public:
    CAIVehicleDriver(void* p_unk0, void* p_unk1, void* p_unk2);
    virtual ~CAIVehicleDriver(); // array_destructors.cpp

    bool m_unk0x108;             // 0x108
    CAIGoalManager m_goals;      // 0x10c
    DaviArray<void*> m_unk0x118; // 0x118
    int m_unk0x124;              // 0x124
    int m_unk0x128;              // 0x128
    float m_unk0x12c;            // 0x12c
    float m_unk0x130;            // 0x130
    int m_unk0x134;              // 0x134
    int m_unk0x138;              // 0x138
    CUnkMoods m_moods;           // 0x13c
    int m_unk0x154;              // 0x154
    float m_unk0x158;            // 0x158
    float m_unk0x15c;            // 0x15c
    bool m_unk0x160;             // 0x160
    float m_unk0x164;            // 0x164: 0.1 or 0.45, by the number
    float m_unk0x168;            // 0x168: 0 to 0.6, by the number
    DaviString m_unk0x16c;       // 0x16c
    DaviString m_unk0x170;       // 0x170
};

// FUNCTION: KNIGHTRIDER 0x00519cc0
CAIVehicleDriver::CAIVehicleDriver(void* p_unk0, void* p_unk1, void* p_unk2)
    : CUnkSettingsRoot(reinterpret_cast<int>(p_unk0), reinterpret_cast<int>(p_unk1), reinterpret_cast<int>(p_unk2)),
      m_unk0x108(false), m_unk0x124(0), m_unk0x128(0), m_unk0x12c(2.5f),
      m_unk0x130(20.0f), m_unk0x134(0), m_unk0x138(0), m_unk0x154(0),
      m_unk0x158(g_unk0x00613b5c), m_unk0x15c(1.0f), m_unk0x160(true),
      m_unk0x164((static_cast<CUnkDriverOrder*>(p_unk2)->m_number % 2) * 0.35f + 0.1f),
      m_unk0x168((static_cast<CUnkDriverOrder*>(p_unk2)->m_number % 4) * 0.2f), m_unk0x16c(""), m_unk0x170("")
{
}

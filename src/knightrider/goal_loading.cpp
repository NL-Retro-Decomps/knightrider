// Reads the goals of a computer driver from its file. CAIVehicleDriver and CAIGoalComposite are the game's names
// (from its RTTI); the other names are ours.

#include "davi_array.h"
#include "davi_setting.h"
#include "ini_file.h"

class CAIGoal;

// The growth as the game writes it here.
template <>
inline int DaviArray<CAIGoal*>::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (m_count > extra ? m_count : extra);
    if (capacity > static_cast<int>(0x7fffffff / sizeof(CAIGoal*))) {
        capacity = static_cast<int>(0x7fffffff / sizeof(CAIGoal*));
    }
    return capacity;
}

class CAIGoalComposite {
public:
    char m_unk0x00[0x04];
    DaviArray<CAIGoal*> m_goals; // 0x04
};

// The numbers of a value (small_families.cpp).
class CUnk0x004dd880 {
public:
    float Unk0x004dd880(int p_unk);
};

class CAIVehicleDriver {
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
    // vtable+0x58, 0x00519f60 for this class. leaf_methods_three.cpp declares that with an int for the number, which it only passes
    // on. That the number is a weight is LIKELY: it stands behind the type in the file, as in "Drive, 1.0".
    virtual CAIGoal* MakeGoal(const DaviString& p_type, float p_weight);
    virtual CDaviIniDiskFile* File();                                    // vtable+0x5c
    virtual CDaviSettingCategory* Goals();                              // vtable+0x60

    void Unk0x00519fa0(CAIGoalComposite* p_goal);
};

// FUNCTION: KNIGHTRIDER 0x00519fa0
void CAIVehicleDriver::Unk0x00519fa0(CAIGoalComposite* p_goal)
{
    CDaviSettingCategory* section = Goals();
    CDaviSettingInfo* info = section->Unk0x004dca10("Count", "1");
    int count = info->Unk0x004dd850().ToInt();
    for (int i = 0; i < count; i++) {
        DaviString name = DaviString::Format("%d", i);
        CDaviSettingInfo* entry = section->Unk0x004dca10(name.Text(), "Drive, 1.0");
        entry->Unk0x004dd910();
        DaviString type = entry->Unk0x004dd930(0);
        float weight = reinterpret_cast<CUnk0x004dd880*>(entry)->Unk0x004dd880(1);
        CAIGoal* goal = MakeGoal(type, weight);
        if (goal) {
            p_goal->m_goals.Add(goal);
        }
    }
    File()->Save();
}

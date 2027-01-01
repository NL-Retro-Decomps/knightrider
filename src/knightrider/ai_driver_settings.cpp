// Reads from CurveData.INI how a computer driver drives its car. CAIVehicleDriver is the game's name (from its RTTI), the
// others are ours; the members have the names of the settings.

#include "ai_vehicle_driver.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "ini_file.h"

// GLOBAL: KNIGHTRIDER 0x0065bd3a
bool g_unk0x0065bd3a; // only 0x0051a140 has this address in its code, and it only sets it

extern const float g_unk0x0060f610; // leaf_getters_50.cpp: 0.2777778, from km/h to m/s

// static_members_519b50.cpp
struct CUnkStatics0x00519b50 {
    static DaviString s_unk0x0065bd14; // "CurveData.INI"
};

int Unk0x00484500(); // trivial_methods.cpp: the application

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp: a path
};

class CUnkMemberSet {
public:
    bool Unk0x004dd9c0(CDaviIniRawTextEntry* p_member); // sorted_member_add.cpp
};

class CDaviMenuAnimationRef;

// 0x0060a2f0: the copy of CopyItems for pointers, annotated in davi_menu_animation.cpp. The speeds have nothing to do with
// menus: the linker kept one copy of all functions with this code, and the casts below only serve to call that one.
CDaviMenuAnimationRef** CopyPointers(
    CDaviMenuAnimationRef** p_from, CDaviMenuAnimationRef** p_end, CDaviMenuAnimationRef** p_to);

// The growth as the game writes it here.
template <>
inline int DaviArray<float>::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (m_count > extra ? m_count : extra);
    if (capacity > 0x1fffffff) {
        capacity = 0x1fffffff;
    }
    return capacity;
}

// The row of speeds. The original has two copies of adding: one copies the row in place, the other calls 0x0060a2f0 for it.
class CUnkSpeedRow : public DaviArray<float> {
public:
    void AddInPlace(const float& p_speed)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = NextCapacity(m_count + 1);
            float* items = (float*) operator new(capacity * sizeof(float));
            CopyItems(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) float(p_speed);
        m_count++;
    }

    void AddWithCopy(const float& p_speed)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = NextCapacity(m_count + 1);
            float* items = (float*) operator new(capacity * sizeof(float));
            CopyPointers(reinterpret_cast<CDaviMenuAnimationRef**>(m_items),
                reinterpret_cast<CDaviMenuAnimationRef**>(m_items + m_count),
                reinterpret_cast<CDaviMenuAnimationRef**>(items));
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) float(p_speed);
        m_count++;
    }
};

// Reads the section with this name. A factor outside 0.2 to 5, such as the 0 that a file without one gets, becomes 1 and is
// written back. A speed that is not in the file is the same as the one before it.
// Quirks of the original: it makes the text "30.0" and never uses it, and it does not test whether the section is there.
// FUNCTION: KNIGHTRIDER 0x0051a140
void CAIVehicleDriver::Unk0x0051a140(const DaviString& p_name)
{
    DaviString unused("30.0");
    g_unk0x0065bd3a = true;
    DaviString path = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())
                          ->Unk0x004844c0(CUnkStatics0x00519b50::s_unk0x0065bd14, "INI");
    CDaviRCPtr<CDaviIniFile> file = CDaviIniFileSystem::Default()->OpenCounted(path);
    reinterpret_cast<CUnkMemberSet*>(m_type->m_files)
        ->Unk0x004dd9c0(reinterpret_cast<CDaviIniRawTextEntry*>(file.Get()));
    IniSection* section = file->FindSection(p_name.Text());
    CDaviSettingCategory* category = reinterpret_cast<CDaviSettingCategory*>(section);
    CDaviSettingInfo* number = category->Unk0x004dca10("CurveSpeedCount", "1");
    int count = number->Unk0x004dd850().ToInt();
    float speed = 0.0f;
    CDaviSettingInfo* info = category->Unk0x004dca10("CurveSpeedFactor", "0");
    float factor = info->Unk0x004dd850().ToFloat();
    if (factor < 0.2f || factor > 5.0f) {
        factor = 1.0f;
        reinterpret_cast<IniEntry*>(info)->SetValue(DaviString::Format("%f", factor));
        static_cast<CDaviIniDiskFile*>(file.Get())->Save();
    }
    for (int i = 0; i < count; i++) {
        DaviString name = DaviString::Format("CurveSpeed%d", i);
        IniEntry* entry = section->FindEntry(name.Text());
        if (!entry) {
            static_cast<CUnkSpeedRow&>(m_speeds).AddInPlace(speed);
        }
        else {
            // Found by searching: in this order the two multiplications match.
            speed = g_unk0x0060f610
                * (reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850().ToFloat() * factor);
            static_cast<CUnkSpeedRow&>(m_speeds).AddWithCopy(speed);
        }
    }
    m_maxRadius = section->GetFloatOrAdd("MaxCurveRadius", 5000.0f);
    m_braking = section->GetFloatOrAdd("MaxDeceleration", -1.0f);
    m_count = section->GetIntOrAdd("WPLookAheadCount", 8);
    m_dampingAhead = section->GetFloatOrAdd("DampingMinSpeedForward", 20.0f);
    m_dampingAhead = Unk0x004cbad0(m_dampingAhead, 5.0f, 100.0f);
    m_dampingBack = section->GetFloatOrAdd("DampingMinSpeedBackward", 3.0f);
    m_dampingBack = Unk0x004cbad0(m_dampingBack, 1.0f, 100.0f);
    int system = section->GetIntOrAdd("DriveSystemType", 0);
    if (system < 0) {
        system = 0;
    }
    else if (system >= 2) {
        system = 1;
    }
    m_driveSystem = system;
    static_cast<CDaviIniDiskFile*>(file.Get())->Save();
}

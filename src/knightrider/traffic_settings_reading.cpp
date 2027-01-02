// Reading the settings of the traffic: how much there is, how far away, and of which kinds.

#include "davi_array.h"
#include "davi_setting.h"
#include "davi_string.h"

int Unk0x004de960(int p_from, int p_to); // menu_pages_and_goal_steps.cpp: any number of these

// A kind of traffic, as in leaf_methods_four.cpp.
struct CUnkTwoNames {
    CUnkTwoNames(const DaviString& p_first, int p_second, float p_third, float p_fourth, const DaviString& p_fifth);

    DaviString m_unk0x00;
    DaviString m_unk0x04;
    int m_unk0x08;
    float m_unk0x0c;
    float m_unk0x10;
};

struct CUnkNamePair; // the same record in leaf_methods_three.cpp, which moves it to fresh room
CUnkNamePair* Unk0x00528080(CUnkNamePair* p_from, CUnkNamePair* p_end, CUnkNamePair* p_to);

// The row of them: a DaviArray with everything in place.
class CUnkKindRow : public DaviArray<CUnkTwoNames> {
public:
    __forceinline void Grow(int p_capacity)
    {
        CUnkTwoNames* items = (CUnkTwoNames*) operator new(p_capacity * sizeof(CUnkTwoNames));
        Unk0x00528080(reinterpret_cast<CUnkNamePair*>(m_items), reinterpret_cast<CUnkNamePair*>(m_items + m_count),
                      reinterpret_cast<CUnkNamePair*>(items));
        operator delete(m_items);
        m_items = items;
        m_capacity = p_capacity;
    }

    __forceinline int Larger(int p_needed) const
    {
        int extra = p_needed - m_count;
        int capacity = m_count + (m_count > extra ? m_count : extra);
        const int limit = static_cast<int>(0x7fffffff / sizeof(CUnkTwoNames));
        if (capacity > limit) {
            capacity = limit;
        }
        return capacity;
    }

    __forceinline void Add(const CUnkTwoNames& p_kind)
    {
        if (m_count + 1 > m_capacity) {
            Grow(Larger(m_count + 1));
        }
        new (m_items + m_count) CUnkTwoNames(p_kind);
        m_count++;
    }
};

// As in tiny_methods3.cpp, with the members of counted_constructors.cpp.
class CAITrafficGeneratorBase {
public:
    virtual void Unk0x00526df0(int p_unk, int p_unk2);

    void Unk0x00526750(int p_unk);

    bool m_enabled;                     // 0x04
    bool m_paintVehicles;               // 0x05
    int m_spawnDistance;                // 0x08
    int m_removeDistance;               // 0x0c
    float m_spawnHeight;                // 0x10
    float m_minSpawnTime;               // 0x14
    float m_maxSpawnTime;               // 0x18
    int m_maxDensity;                   // 0x1c
    CUnkKindRow m_kinds;                // 0x20
    float m_wait;                       // 0x2c
    bool m_half;                        // 0x30: half the density and half the kinds, name guessed
};

// Reads the settings. The member names are those of the settings.
// FUNCTION: KNIGHTRIDER 0x00526750
void CAITrafficGeneratorBase::Unk0x00526750(int p_unk)
{
    char traffic[] = "Traffic";
    char trafficTypes[] = "TrafficTypes";
    char enabled[] = "Enabled";
    char paintVehicles[] = "PaintVehicles";
    char spawnDistance[] = "SpawnDistance";
    char removeDistance[] = "RemoveDistance";
    char minSpawnTime[] = "MinSpawnTime";
    char maxSpawnTime[] = "MaxSpawnTime";
    char spawnHeight[] = "SpawnHeight";
    char maxDensity[] = "MaxDensity";
    char countName[] = "Count";
    CDaviSettingList* settings = reinterpret_cast<CDaviSettingList*>(p_unk);
    CDaviSettingCategory* section = settings->Unk0x004dc210(traffic);
    m_enabled = section->Unk0x004dca10(enabled, "1")->Unk0x004dd850().ToBool();
    m_paintVehicles = section->Unk0x004dca10(paintVehicles, "1")->Unk0x004dd850().ToBool();
    m_spawnDistance = section->Unk0x004dca10(spawnDistance, "10")->Unk0x004dd850().ToInt();
    m_removeDistance = section->Unk0x004dca10(removeDistance, "12")->Unk0x004dd850().ToInt();
    m_spawnHeight = section->Unk0x004dca10(spawnHeight, "5.0")->Unk0x004dd850().ToFloat();
    m_minSpawnTime = section->Unk0x004dca10(minSpawnTime, "3.0")->Unk0x004dd850().ToFloat();
    m_maxSpawnTime = section->Unk0x004dca10(maxSpawnTime, "5.0")->Unk0x004dd850().ToFloat();
    m_maxDensity = section->Unk0x004dca10(maxDensity, "6")->Unk0x004dd850().ToInt();
    if (m_half) {
        m_maxDensity /= 2;
    }
    CDaviSettingInfo* number = settings->Unk0x004dc210(trafficTypes)->Unk0x004dca10(countName, "0");
    int count = number->Unk0x004dd850().ToInt();
    if (m_enabled) {
        for (int i = 0; i < count; i++) {
            CDaviSettingInfo* entry = settings->Unk0x004dc210(trafficTypes)
                                          ->Unk0x004dca10(DaviString::Format("%d", i).Text(), "0");
            DaviString whole = entry->Unk0x004dd850();
            DaviString name = entry->Unk0x004dd930(0);
            int second = entry->Unk0x004dd930(1).ToInt();
            int third = static_cast<int>(entry->Unk0x004dd930(2).ToFloat());
            int fourth = static_cast<int>(entry->Unk0x004dd930(3).ToFloat());
            DaviString last = entry->Unk0x004dd930(4);
            last.TrimRight();
            last.TrimLeft();
            m_kinds.Add(CUnkTwoNames(name, second, static_cast<float>(third), static_cast<float>(fourth), last));
        }
        if (m_half) {
            int remove = m_kinds.Count() / 2;
            while (remove-- > 0) {
                m_kinds.Remove(Unk0x004de960(0, m_kinds.Count() - 1), 1);
            }
        }
    }
}

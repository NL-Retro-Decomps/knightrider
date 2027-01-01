// What a race menu state passes on to its page, two steps of AI goals and a few forwards of vehicles and menus.
// CRaceMenuState, CAIGoalRam, CAIGoalCruise, CAIGoalBash and CAICheapTrafficVehicle are the game's names (from its
// RTTI); CUnk names and all members and functions are ours.

#include "davi_array.h"
#include <math.h>
#include <stdlib.h>

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#pragma auto_inline(off)

class CDaviObjectNoCopy {
public:
    virtual ~CDaviObjectNoCopy(); // deleting_destructors.cpp
};

class CDaviSettingInfo {
public:
    void Unk0x004b9a60(const DaviString& p_help);
    DaviString Unk0x004dd850(); // setting_value.cpp
};

class CUnkShadowOwner {
public:
    void Unk0x004b51e0(); // level_node_and_log_methods.cpp
};

int Unk0x00484500(); // trivial_methods.cpp

// The window the page makes on first use; its constructor is at 0x006057f0.
class CUnkPageWindow {
public:
    CUnkPageWindow(int p_first, int p_second, int p_third) throw();

    char m_unk0x00[0x25c];
};

struct CUnkStatePageData {
    char m_unk0x00[0x5c];
    CUnkPageWindow* m_unk0x5c; // 0x5c
    int m_unk0x60;
    int m_unk0x64; // 0x64
};

inline CUnkPageWindow* MakePageWindow(int p_kind)
{
    return new CUnkPageWindow(reinterpret_cast<int*>(Unk0x00484500())[3], p_kind, 0);
}

class CUnkPageSlots {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08(int p_unk);
};

class CUnkStatePage : public CDaviRC {
public:
    void Unk0x0049f0e0(int p_unk);
    void Unk0x004b5210(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x004b5210
void CUnkStatePage::Unk0x004b5210(int p_unk)
{
    CUnkStatePageData* page = reinterpret_cast<CUnkStatePageData*>(this);
    if (!page->m_unk0x5c) {
        page->m_unk0x5c = MakePageWindow(page->m_unk0x64);
    }
    reinterpret_cast<CUnkPageSlots*>(this)->Unk0x08(p_unk);
}

class CUnkCarPick {
public:
    void Unk0x0051de70(); // leaf_methods_three.cpp

    char m_unk0x00[0x38];
    bool m_unk0x38; // 0x38
};

struct CUnkStateData {
    int m_unk0x00;
    CDaviRCPtr<CUnkStatePage> m_page; // 0x04

    CDaviRCPtr<CUnkStatePage> Page() const { return m_page; }
    void Unk0x0051c670();

    char m_unk0x08[0x18 - 0x08];
    class CUnkCarPick** m_unk0x18; // 0x18
    int m_unk0x1c;                 // 0x1c
    int m_unk0x20;
    class CUnkCarPick** m_unk0x24; // 0x24
    int m_unk0x28;                 // 0x28
};

// FUNCTION: KNIGHTRIDER 0x0051c670
void CUnkStateData::Unk0x0051c670()
{
    int i;
    for (i = 0; i < m_unk0x1c; i++) {
        if (m_unk0x18[i]->m_unk0x38) {
            m_unk0x18[i]->Unk0x0051de70();
        }
    }
    for (i = 0; i < m_unk0x28; i++) {
        if (m_unk0x24[i]->m_unk0x38) {
            m_unk0x24[i]->Unk0x0051de70();
        }
    }
}

class CRaceMenuState {
public:
    void Unk0x0051cc40();
    void Unk0x0051ccc0(int p_unk);
    void Unk0x0051d0e0(int p_unk);

    char m_unk0x00[0x28];
    CUnkStateData* m_data; // 0x28
};

// FUNCTION: KNIGHTRIDER 0x0051cc40
void CRaceMenuState::Unk0x0051cc40()
{
    if (m_data && m_data->Page() != 0) {
        reinterpret_cast<CUnkShadowOwner*>(m_data->Page().Get())->Unk0x004b51e0();
    }
    reinterpret_cast<CDaviObjectNoCopy*>(this)->CDaviObjectNoCopy::~CDaviObjectNoCopy();
}

// FUNCTION: KNIGHTRIDER 0x0051ccc0
void CRaceMenuState::Unk0x0051ccc0(int p_unk)
{
    if (m_data && m_data->Page() != 0) {
        m_data->Page()->Unk0x004b5210(p_unk);
    }
    reinterpret_cast<CDaviSettingInfo*>(this)->Unk0x004b9a60(*reinterpret_cast<const DaviString*>(p_unk));
}

// FUNCTION: KNIGHTRIDER 0x0051d0e0
void CRaceMenuState::Unk0x0051d0e0(int p_unk)
{
    m_data->Page()->Unk0x0049f0e0(p_unk);
    m_data->Unk0x0051c670();
}

class CAIGoalRam {
public:
    CAIGoalRam(int p_first, int p_second, int p_third); // two_value_goal_constructors.cpp

    char m_unk0x00[0x2c];
};

// FUNCTION: KNIGHTRIDER 0x00525810
CAIGoalRam* Unk0x00525810(int p_first, int p_second, int p_third)
{
    return new CAIGoalRam(p_first, p_second, p_third);
}

class CUnkOvertake {
public:
    bool Unk0x0051e680(); // small_vectors.cpp
};

float Unk0x004de9a0(float p_from, float p_to);

class CAIGoalCruise {
public:
    float Unk0x00523f90(int p_unk);

    char m_unk0x00[0x0c];
    CUnkOvertake* m_overtake; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x00523f90
float CAIGoalCruise::Unk0x00523f90(int p_unk)
{
    float result = 1.0f;
    if (m_overtake->Unk0x0051e680()) {
        result = Unk0x004de9a0(0.5f, 0.8f);
    }
    return result;
}

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

struct CUnkMotion {
    CUnkMotion() {}
    CUnkMotion(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float Length() const { return static_cast<float>(sqrt(m_x * m_x + m_y * m_y + m_z * m_z)); }

    CUnkMotion operator*(float p_scale) const
    {
        CUnkMotion result;
        result.m_x = m_x * p_scale;
        result.m_y = m_y * p_scale;
        result.m_z = m_z * p_scale;
        return result;
    }

    float m_x;
    float m_y;
    float m_z;
};

// Makes a direction one long, or nothing at all when it is too short.
static inline CUnkMotion Unit(CUnkMotion p_motion)
{
    float length = p_motion.Length();
    if (length > 0.000001f) {
        float scale = g_unk0x0060e420 / length;
        p_motion.m_x *= scale;
        p_motion.m_y *= scale;
        p_motion.m_z *= scale;
    }
    else {
        p_motion.m_x = 0.0f;
        p_motion.m_y = 0.0f;
        p_motion.m_z = 0.0f;
    }
    return p_motion;
}

struct CUnkKeptTarget {
    CUnkKeptTarget(void* p_driver)
        : m_direction(Unit(CUnkMotion(0.0f, 0.0f, 0.0f))), m_speed(0.0f), m_driver(p_driver), m_taken(false)
    {
    }

    CUnkMotion m_direction; // 0x00
    float m_speed;          // 0x0c
    void* m_driver;         // 0x10
    bool m_taken;           // 0x14
    int m_unk0x18;          // 0x18
};

static inline void Forget(CUnkKeptTarget** p_first, CUnkKeptTarget** p_last)
{
    for (; p_first != p_last; ++p_first) {}
}

class CUnkTargetKeeper {
public:
    void Unk0x0050dcc0(void* p_driver);

    void Erase(int p_index)
    {
        CUnkKeptTarget** to = m_targets + p_index;
        CUnkKeptTarget** last = m_targets + m_count;
        for (CUnkKeptTarget** from = m_targets + p_index + 1; from != last; ++from, ++to) {
            *to = *from;
        }
        Forget(m_targets + m_count - 1, m_targets + m_count);
        m_count--;
    }

    void Add(CUnkKeptTarget* const& p_target)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (m_count > 1 ? m_count : 1);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CUnkKeptTarget** targets = (CUnkKeptTarget**) operator new(capacity * sizeof(CUnkKeptTarget*));
            CopyItems(m_targets, m_targets + m_count, targets);
            operator delete(m_targets);
            m_targets = targets;
            m_capacity = capacity;
        }
        new (m_targets + m_count) CUnkKeptTarget*(p_target);
        m_count++;
    }

    char m_unk0x00[0xf8];
    CUnkKeptTarget** m_targets; // 0xf8
    int m_count;                // 0xfc
    int m_capacity;             // 0x100
};

class CUnkSeat {
public:
    void Unk0x0050db10(void* p_driver); // the same object, as leaf_methods_three.cpp knows it
};

// Keeps a target for the driver, unless there is one already.
// FUNCTION: KNIGHTRIDER 0x0050db10
void CUnkSeat::Unk0x0050db10(void* p_driver)
{
    CUnkTargetKeeper* keeper = reinterpret_cast<CUnkTargetKeeper*>(this);
    for (int i = 0; i < keeper->m_count; i++) {
        if (keeper->m_targets[i] && keeper->m_targets[i]->m_driver == p_driver) {
            return;
        }
    }
    keeper->Add(new CUnkKeptTarget(p_driver));
}

// FUNCTION: KNIGHTRIDER 0x0050dcc0
void CUnkTargetKeeper::Unk0x0050dcc0(void* p_driver)
{
    for (int i = 0; i < m_count; i++) {
        CUnkKeptTarget* target = m_targets[i];
        if (target && target->m_driver == p_driver) {
            target = m_targets[i];
            if ((target->m_direction * target->m_speed).Length() == 0.0f) {
                delete m_targets[i];
                m_targets[i] = 0;
                Erase(i);
            }
            else {
                target->m_driver = 0;
                target->m_taken = false;
            }
            return;
        }
    }
}

struct CUnkGoalDriver {
    char m_unk0x00[0x1a0];
    CUnkTargetKeeper* m_keeper; // 0x1a0
};

class CAIGoalBash {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void Unk0x38();

    void Unk0x00526560(int p_unk);

    char m_unk0x04[8];
    CUnkGoalDriver* m_driver; // 0x0c
    int m_state;              // 0x10
};

// FUNCTION: KNIGHTRIDER 0x00526560
void CAIGoalBash::Unk0x00526560(int p_unk)
{
    CUnkGoalDriver* driver = m_driver;
    m_state = 0;
    Unk0x38();
    if (driver->m_keeper) {
        driver->m_keeper->Unk0x0050dcc0(driver);
        driver->m_keeper = 0;
    }
}

class CUnkVehicleLink {
public:
    void Unk0x00516870(void* p_target); // vehicle_link_destructor.cpp

    char m_unk0x00[0x38];
};

class CAICheapTrafficVehicle {
public:
    void Unk0x00521880();

    char m_unk0x00[0x250];
    CUnkVehicleLink m_first;  // 0x250
    CUnkVehicleLink m_second; // 0x288
};

// FUNCTION: KNIGHTRIDER 0x00521880
void CAICheapTrafficVehicle::Unk0x00521880()
{
    m_first.Unk0x00516870(0);
    m_second.Unk0x00516870(0);
}

int Unk0x004de960(int p_from, int p_to);

// FUNCTION: KNIGHTRIDER 0x004de960
int Unk0x004de960(int p_from, int p_to)
{
    if (p_from < p_to) {
        return rand() % (p_to - p_from + 1) + p_from;
    }
    if (p_from > p_to) {
        return rand() % (p_from - p_to + 1) + p_to;
    }
    return p_from;
}

class CUnkCallee0x004ffad0 {
public:
    void Unk0x004ffad0(int p_index); // small_methods.cpp
};

struct CUnkCounted0x00520b10 : public CUnkCallee0x004ffad0 {
    char m_unk0x00[0xd0];
    int m_count; // 0xd0
};

class CUnkPicker {
public:
    void Unk0x00520b10();

    char m_unk0x00[0xd0];
    CUnkCounted0x00520b10* m_list; // 0xd0
};

// FUNCTION: KNIGHTRIDER 0x00520b10
void CUnkPicker::Unk0x00520b10()
{
    int count = m_list->m_count;
    m_list->Unk0x004ffad0(Unk0x004de960(0, count - 1));
}

class CUnkColorArgs {
public:
    DaviString Unk0x005208a0(struct CUnkColorSource* p_source, int p_unk);

    char m_unk0x00[0x5c];
    int m_color; // 0x5c
};

struct CUnkColorSource {
    char m_unk0x00[0xd0];
    int m_colors; // 0xd0
};

// FUNCTION: KNIGHTRIDER 0x005208a0
DaviString CUnkColorArgs::Unk0x005208a0(CUnkColorSource* p_source, int p_unk)
{
    if (p_source->m_colors > 0) {
        m_color = Unk0x004de960(0, p_source->m_colors - 1);
        return DaviString::Format("Color%d", m_color);
    }
    m_color = -1;
    return "";
}

class CUnkSizedItem {
public:
    int m_unk0x00;
    int m_size; // 0x04
};

class CUnkShrunk {
public:
    void Unk0x0051e250(int p_limit);

    char m_unk0x00[0x10];
    float m_limit;          // 0x10
    CUnkSizedItem** m_items; // 0x14
    int m_count;            // 0x18
};

// FUNCTION: KNIGHTRIDER 0x0051e250
void CUnkShrunk::Unk0x0051e250(int p_limit)
{
    float& limit = m_limit;
    limit = static_cast<float>(p_limit);
    for (int i = 0; i < m_count; i++) {
        CUnkSizedItem* item = m_items[i];
        if (item->m_size > m_limit) {
            item->m_size = static_cast<int>(m_limit);
        }
    }
}

class CUnkToggleShown {
public:
    virtual void V00(), V04(), V08(), V0c(), V10();
    virtual void V14(bool p_on);

    void Unk0x004a1ab0(CDaviSettingInfo* p_setting);

    char m_unk0x04[0x2c - 4];
    bool m_unk0x2c;
    bool m_unk0x2d;
    bool m_unk0x2e;
};

// FUNCTION: KNIGHTRIDER 0x004a1ab0
void CUnkToggleShown::Unk0x004a1ab0(CDaviSettingInfo* p_setting)
{
    bool on = p_setting->Unk0x004dd850().ToBool();
    V14(on);
    m_unk0x2c = on;
    m_unk0x2d = on;
    m_unk0x2e = on;
}

// What the briefing does with the vehicles of the level. CRecordedVehicle, CPlayedBackVehicle and CVehicle are the game's
// names (from its RTTI); which others are is in briefing_state.h.

#define DAVI_RC_CALLS_RELEASE
#define DAVI_RC_CALLS_DELETE_THIS

#include "briefing_state.h"

struct IniSection;
struct IniEntry;

// What the linker kept for all rows of this size (ini_file.cpp). Only declared, so that the compiler calls it.
template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const; // 0x0052ef10
};

template <>
class DaviArray<IniEntry*> {
public:
    void Reserve(int p_capacity); // 0x0043bd00
};

// A growing row of numbers, as DaviArray.
struct CUnkDriverNumbers {
    CUnkDriverNumbers() : m_items(0), m_count(0), m_capacity(0) {}
    ~CUnkDriverNumbers() { Clear(); }

    void Clear()
    {
        DestroyItems(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }
    void Add(const int& p_item)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<IniEntry*>*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        new (m_items + m_count) int(p_item);
        m_count++;
    }
    int IndexOf(int p_item) const
    {
        int last = m_count - 1;
        for (int i = 0; i <= last; i++) {
            if (m_items[i] == p_item) {
                return i;
            }
        }
        return -1;
    }

    int* m_items;   // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

class CRecordedVehicle : public CVehicle {
public:
    void Unk0x0043a2d0(); // recorded_vehicle_destructors.cpp: stops the recording and saves it
};

class CUnk0x0043a2c0 {
public:
    void Unk0x0043a2c0(); // small_methods.cpp: starts the recording of a CRecordedVehicle
};

class CPlayedBackVehicle : public CVehicle {
public:
    void Unk0x0043a670(); // recorded_vehicle_destructors.cpp: stops the playing and hides the vehicle

    char m_unk0x04[0x410 - 0x04];
    bool m_follows; // 0x410: as in played_back_vehicle_step.cpp
};

class CUnkRecordedPart {
public:
    void Unk0x0043a610(); // sibling_shapes.cpp: loads the recording of a CPlayedBackVehicle and plays it
};

struct CUnkLevelVehicle {
    char m_unk0x00[0x314];
    bool m_unk0x314; // 0x314: LIKELY that the player drives it, as in cast_handlers.cpp
};

struct CUnkVehicleRef {
    int m_unk0x00[2];
    CVehicle* m_vehicle; // 0x08
};

class CUnkLevelDriver;

// How many use a driver, and the driver itself.
class CUnkLevelDriverProxy : public CUnkReleased {
public:
    CUnkLevelDriver* m_driver; // 0x08
};

// A driver in the level. By the RTTI it is a CVehicleDriver (table 0x006151b8), such as the CAIVehicleDriverOpponent
// that 0x00410900 makes and adds to the list. list_makers_and_dispatch.cpp calls 0x104 m_manual.
class CUnkLevelDriver {
public:
    virtual void Delete(int p_flags);

    CVehicle* Vehicle() const { return m_vehicle->m_vehicle; }

    CUnkLevelDriverProxy* m_proxy; // 0x04
    char m_unk0x08[0xd4 - 0x08];
    int m_number; // 0xd4: the first argument of the constructor (0x0050d5c0)
    char m_unk0xd8[0xdc - 0xd8];
    CUnkVehicleRef* m_vehicle; // 0xdc
    char m_unk0xe0[0x104 - 0xe0];
    bool m_held; // 0x104: then the step of the driver (0x0050ddf0) only brakes, until the car stands still
};

// A reference to a driver of the level; the last one but one deletes the driver.
struct CUnkLevelDriverRef {
    CUnkLevelDriverRef(CUnkLevelDriverProxy* p_proxy) : m_proxy(p_proxy)
    {
        if (m_proxy) {
            m_proxy->AddRef();
        }
    }
    ~CUnkLevelDriverRef()
    {
        if (m_proxy && m_proxy->m_driver) {
            CUnkLevelDriver* driver = m_proxy->m_driver;
            if (driver->m_proxy && driver->m_proxy->Refs() - 1 == 1) {
                driver->Delete(1);
            }
        }
        if (m_proxy) {
            m_proxy->ReleaseInPlace();
        }
    }
    CUnkLevelDriver* operator->() const { return m_proxy->m_driver; }

    CUnkLevelDriverProxy* m_proxy; // 0x00
};

// The same, copied with the function that the linker kept for all counted pointers (0x004b4340). LIKELY the original has
// one class for both, and the compiler chose; here it is written out, because neither function matches with the other's.
struct CUnkLevelDriverCopy {
    CUnkLevelDriverCopy(CUnkLevelDriverProxy* const& p_proxy)
    {
        CDaviRCPtr<CDaviGameState>* proxy = reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(this);
        proxy->CDaviRCPtr<CDaviGameState>::CDaviRCPtr<CDaviGameState>(
            reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_proxy));
    }
    ~CUnkLevelDriverCopy()
    {
        if (m_proxy && m_proxy->m_driver) {
            CUnkLevelDriver* driver = m_proxy->m_driver;
            if (driver->m_proxy && driver->m_proxy->Refs() - 1 == 1) {
                driver->Delete(1);
            }
        }
        if (m_proxy) {
            m_proxy->ReleaseInPlace();
        }
    }
    CUnkLevelDriver* operator->() const { return m_proxy->m_driver; }

    CUnkLevelDriverProxy* m_proxy; // 0x00
};

struct CUnkLevelDriverRow {
    CUnkLevelDriverProxy** m_items; // 0x00
    int m_count;                    // 0x04
};

// The level, as CUnkGoalLevel in ai_goal_driver.h.
struct CUnkDriverLevel {
    char m_unk0x00[0x80];
    CUnkLevelDriverRow m_drivers; // 0x80
};

inline CAppGameStatePlaying* PlayingOf(const CAppGameStateSubmission* p_submission)
{
    return dynamic_cast<CAppGameStatePlaying*>(CUnkParentByCall(p_submission->m_parent).Get());
}

// Gives the numbers of the drivers of the vehicles that the part of the mission names.
// The variable for the list was found by trying; without it the registers in the loop are others.
// FUNCTION: KNIGHTRIDER 0x0040d6a0
void CAppGameStateBriefing::Unk0x0040d6a0(CUnkDriverNumbers& p_numbers, CUnkPlayStep* p_step)
{
    p_numbers.Clear();
    CUnkTables* tables = Tables(p_step);
    CAppGameStateSubmission* submission = SubmissionByDeleteThis();
    int part = submission->m_part;
    CUnkMissionRow* mission = static_cast<CUnkMissionRow*>(
        CUnkRowOf<CUnkMissionRef>::Get(tables->m_missions, PlayingOf(submission)->m_mission));
    CUnkPartRow* row = static_cast<CUnkPartRow*>(
        CUnkRowOf<CUnkMissionRef>::Get(tables->m_parts, mission->m_parts->Unk0x0043f280(part)));
    for (int i = 0; i < static_cast<int>(row->m_vehicles->Unk0x00556ea0()); i++) {
        CFixedPropIntList* ids = row->m_vehicles;
        int id = ids->Unk0x0043f280(i);
        CUnkPartVehicleRow* vehicle = static_cast<CUnkPartVehicleRow*>(
            CUnkRowOf<CUnkMissionRef>::Get(tables->m_vehicles, id));
        p_numbers.Add(vehicle->m_number->Unk0x00530cd0());
    }
}

// Starts the recording or the playing of the vehicles that the part names and of those with the mark at 0x314, or stops
// it. Cars without that mark are held still: always when the part does not name them, and while the briefing runs when
// it does. 0x0040bdb0 calls this with true in the second step, 0x0040c9d0 with false in the fifth.
// That the test of the name comes again after the member is set, and the order of the reads, was found by trying.
// FUNCTION: KNIGHTRIDER 0x0040d820
void CAppGameStateBriefing::Unk0x0040d820(CUnkPlayStep* p_step, bool p_stop)
{
    CUnkDriverNumbers numbers;
    Unk0x0040d6a0(numbers, p_step);
    CUnkLevelDriverRow* drivers = &reinterpret_cast<CUnkDriverLevel*>(m_game->m_triggers)->m_drivers;
    for (int i = 0; i < drivers->m_count; i++) {
        CUnkLevelDriverCopy driver(drivers->m_items[i]);
        CUnkVehicleRef* ref = driver->m_vehicle;
        int number = driver->m_number;
        bool always = reinterpret_cast<CUnkLevelVehicle*>(ref->m_vehicle)->m_unk0x314;
        bool named = numbers.IndexOf(number) != -1;
        if (!always) {
            if (named) {
                driver->m_held = p_stop;
            }
            else {
                driver->m_held = true;
            }
        }
        if (always || named) {
            CRecordedVehicle* recorded = dynamic_cast<CRecordedVehicle*>(driver->Vehicle());
            if (recorded) {
                if (p_stop) {
                    recorded->Unk0x0043a2d0();
                }
                else {
                    reinterpret_cast<CUnk0x0043a2c0*>(recorded)->Unk0x0043a2c0();
                }
            }
            CPlayedBackVehicle* played = dynamic_cast<CPlayedBackVehicle*>(driver->Vehicle());
            if (played) {
                if (p_stop) {
                    played->Unk0x0043a670();
                }
                else {
                    reinterpret_cast<CUnkRecordedPart*>(played)->Unk0x0043a610();
                }
            }
        }
    }
}

// Sets m_follows in the played back vehicles that the part names, except those with the mark at 0x314. LIKELY they then
// adapt their speed to the player (played_back_vehicle_step.cpp). 0x0040d380, the last step of the briefing, calls this.
// The order in which the vehicle, the number and the mark are read was found by trying.
// FUNCTION: KNIGHTRIDER 0x0040d9e0
void CAppGameStateBriefing::Unk0x0040d9e0(CUnkPlayStep* p_step)
{
    CUnkDriverNumbers numbers;
    Unk0x0040d6a0(numbers, p_step);
    CUnkLevelDriverRow* drivers = &reinterpret_cast<CUnkDriverLevel*>(m_game->m_triggers)->m_drivers;
    for (int i = 0; i < drivers->m_count; i++) {
        CUnkLevelDriverRef driver(drivers->m_items[i]);
        CVehicle* vehicle = driver->m_vehicle->m_vehicle;
        int number = driver->m_number;
        bool always = reinterpret_cast<CUnkLevelVehicle*>(vehicle)->m_unk0x314;
        int index = numbers.IndexOf(number);
        if (!always && index != -1) {
            CPlayedBackVehicle* played = dynamic_cast<CPlayedBackVehicle*>(vehicle);
            if (played) {
                played->m_follows = true;
            }
        }
    }
}

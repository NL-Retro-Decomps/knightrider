// The constructor of what updates a vehicle: it names the parts of its model that are looked for. CVehicleUpdateState,
// CVehicleUpdateStateBase with its CNodeCulling, and CVehicle are the game's names (from its RTTI); the others are ours.
// vehicle_of_cheap_traffic_state.cpp has the same for the cheap traffic.

#include "davi_array.h"
#include "davi_string.h"

// The chain of davi_rc.h, written out because its constructors have to be calls here for some of the parts below and in
// place for others. That CDaviObject has an empty destructor here was found by trying, just as the row constructor below
// without a local for the zero; vehicle_of_cheap_traffic_state.cpp needs the opposite of both.
class CDaviObject {
public:
    ~CDaviObject() {}
};

class CDaviObjectVirtual : public CDaviObject {
public:
    virtual ~CDaviObjectVirtual() {}
};

class CDaviObjectVirtualNoCopy : public CDaviObjectVirtual {};

class CDaviRC : public CDaviObjectVirtualNoCopy {
public:
    CDaviRC() : m_refs(0) {}

    int m_refs; // 0x04
};

// The constructor that the program folded for all rows of pointers (0x004a8570, ini_statistics.cpp). IniUse is only
// borrowed from there, so that the call pairs: the row below holds counted pointers.
struct IniUse;

template <>
inline DaviArray<IniUse*>::DaviArray()
{
    m_items = 0;
    m_count = 0;
    m_capacity = 0;
}

class CFixedTable;

class CUnkTableKeeper {
public:
    void Unk0x00516090(CFixedTable* p_table); // list_adds_and_named_lines.cpp
};

class CVehicleUpdateStateBase : public CDaviRC {
public:
    // A named part of a vehicle. array_member_destructors.cpp has its deleting destructor.
    // VTABLE: KNIGHTRIDER 0x0061535c
    class CNodeCulling : public CDaviRC {
    public:
        // The compiler writes this one out on its own because the last three parts below call it.
        // FUNCTION: KNIGHTRIDER 0x00515370
        CNodeCulling(int p_value, const DaviString& p_name) : m_unk0x14(p_value), m_name(p_name) {}

        DaviArray<IniUse*> m_unk0x08; // CONFIRMED: counted pointers; 0x005153b0 releases every item
        int m_unk0x14;
        DaviString m_name; // 0x18
    };

    CVehicleUpdateStateBase(void* p_vehicle, void* p_unk); // release_calls.cpp
    virtual ~CVehicleUpdateStateBase();
    virtual void Unk0x04(int p_unk);
    virtual void Unk0x08(int p_unk);
    virtual void Unk0x0c(int p_unk);
    virtual void Unk0x10(int p_unk);

    char m_unk0x08[0x38 - 0x08];
};

// The time of day of a level, as in cheap_traffic_parts.h; in the game it is a CTimeOfDaySettings.
struct CUnkTimeOfDay {
    char m_unk0x00[0x20];
    bool m_night; // 0x20: "NightTime" in the settings (0x004e8ba0)
};

struct CUnkUpdatedLevel {
    char m_unk0x00[0xac];
    CUnkTimeOfDay* m_timeOfDay; // 0xac
};

// As in vehicle_making.h.
struct CUnkRaceContext {
    char m_unk0x00[0x0c];
    CUnkUpdatedLevel* m_level; // 0x0c
};

// Whether a part is due, 0 or 1; -1 as long as that is not known.
struct CUnkPartState {
    CUnkPartState() : m_state(-1) {}

    int m_state;
};

// When a part was last done; -1 is never.
struct CUnkPartTime {
    CUnkPartTime() : m_time(-1.0f) {}

    float m_time;
};

class CVehicle;

// The members are named as in vehicle_state_update.cpp; counted_constructors_two.cpp has the table (0x00615364). Found by
// trying: how many of them have a class with a constructor of its own decides which constructors of the parts below the
// compiler puts in place. With these nine all are as in the original; that the last two times have none is part of that.
class CVehicleUpdateState : public CVehicleUpdateStateBase {
public:
    CVehicleUpdateState(CVehicle* p_vehicle, CUnkRaceContext* p_context);
    virtual void Unk0x04(int p_unk);

    CVehicle* m_vehicle;         // 0x38
    CUnkPartState m_effectState; // 0x3c
    CUnkPartState m_shadowState; // 0x40
    CUnkPartTime m_shadowTime;   // 0x44
    CUnkPartState m_skidState;   // 0x48
    CUnkPartTime m_skidTime;     // 0x4c
    int m_skidCount;             // 0x50
    CUnkPartState m_lampState;   // 0x54
    CUnkPartTime m_lampTime;     // 0x58
    CUnkPartState m_lightState;  // 0x5c
    CUnkPartTime m_lightTime;    // 0x60
    void* m_shadow;              // 0x64
    float m_wheelTime;           // 0x68
    float m_unk0x6c;             // 0x6c
};

#define ADD_PART(p_part) \
    reinterpret_cast<CUnkTableKeeper*>(this)->Unk0x00516090(reinterpret_cast<CFixedTable*>(p_part))

// At night the rear lights and the headlights are not among the parts. The compiler stops putting constructors in place on
// the way: from "Windows" on it calls that of the row, for the two wheels on the right that of CDaviRC, and for the last
// three parts that of the part itself.
// FUNCTION: KNIGHTRIDER 0x00514cd0
CVehicleUpdateState::CVehicleUpdateState(CVehicle* p_vehicle, CUnkRaceContext* p_context)
    : CVehicleUpdateStateBase(p_vehicle, p_context), m_vehicle(p_vehicle), m_skidCount(0), m_shadow(0),
      m_wheelTime(-1.0f), m_unk0x6c(-1.0f)
{
    bool night = p_context->m_level->m_timeOfDay->m_night;
    ADD_PART(new CNodeCulling(3, "Chrome stuff"));
    ADD_PART(new CNodeCulling(3, "L indicator left"));
    ADD_PART(new CNodeCulling(3, "L indicator right"));
    if (!night) {
        ADD_PART(new CNodeCulling(3, "L rearlights"));
        ADD_PART(new CNodeCulling(3, "L headlights"));
    }
    ADD_PART(new CNodeCulling(3, "license plates"));
    ADD_PART(new CNodeCulling(3, "Windows"));
    ADD_PART(new CNodeCulling(2, "techy textured stuff"));
    ADD_PART(new CNodeCulling(1, "Wheel left front"));
    ADD_PART(new CNodeCulling(1, "Wheel left rear"));
    ADD_PART(new CNodeCulling(1, "Wheel right front"));
    ADD_PART(new CNodeCulling(1, "Wheel right rear"));
    ADD_PART(new CNodeCulling(2, "textured stuff"));
    ADD_PART(new CNodeCulling(1, "Color #1"));
    ADD_PART(new CNodeCulling(1, "Color #2"));
}

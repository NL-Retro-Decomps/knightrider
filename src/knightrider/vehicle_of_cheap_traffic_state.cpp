// The constructor of what updates a cheap traffic vehicle: it names the four wheels. CVehicleUpdateStateBase with
// its CNodeCulling, and CAICheapTrafficVehicleUpdateState are the game's names (from its RTTI); the others are ours.

#include "davi_array.h"
#include "davi_string.h"

// The chain of davi_rc.h, but CDaviObject has no empty destructor here. Without it the compiler has one small function
// less to put in place, and then it does not call the constructor of CDaviObjectVirtualNoCopy for the first two wheels
// below (found by trying). Which of the two forms the original had is not settled.
class CDaviObject {};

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
// borrowed from there, so that the call pairs: the row below holds counted pointers. The local for the zero is
// SPECULATIVE. It was found by trying: with it the last wheel below calls the constructor, as the original does, and
// without it all four have it in place. The code of the constructor itself is the same.
struct IniUse;

template <>
inline DaviArray<IniUse*>::DaviArray()
{
    int none = 0;
    m_items = 0;
    m_count = none;
    m_capacity = none;
}

// This function exists only because the compiler writes it out here, for the last two wheels. Other files only declare
// and call it (entity_factory.cpp and memory_card_manager.cpp are two of them), so they depend on this one.
// SYNTHETIC: KNIGHTRIDER 0x00408b80
// CDaviObjectVirtualNoCopy::CDaviObjectVirtualNoCopy

class CFixedTable;

class CUnkTableKeeper {
public:
    void Unk0x00516090(CFixedTable* p_table); // list_adds_and_named_lines.cpp
};

class CVehicleUpdateStateBase : public CDaviRC {
public:
    // A named part of a vehicle (vehicle_update_state_making.cpp has its constructor on its own).
    class CNodeCulling : public CDaviRC {
    public:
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

// An index, -1 for none.
struct CUnkOptionalIndex {
    CUnkOptionalIndex() : m_index(-1) {}

    int m_index;
};

class CAICheapTrafficVehicle;
class CUnkVehicleSet;

// VTABLE: KNIGHTRIDER 0x00615bd0
class CAICheapTrafficVehicleUpdateState : public CVehicleUpdateStateBase {
public:
    CAICheapTrafficVehicleUpdateState(CAICheapTrafficVehicle* p_vehicle, CUnkVehicleSet* p_set);
    virtual void Unk0x04(int p_unk);
    virtual void Unk0x0c(int p_unk);

    CAICheapTrafficVehicle* m_cheapVehicle; // 0x38
    CUnkOptionalIndex m_unk0x3c;
    CUnkOptionalIndex m_unk0x40;
    float m_unk0x44;
    bool m_unk0x48;
    bool m_unk0x49;
};

#define ADD_PART(p_part) \
    reinterpret_cast<CUnkTableKeeper*>(this)->Unk0x00516090(reinterpret_cast<CFixedTable*>(p_part))

// The compiler stops putting constructors in place on the way: the last two wheels call that of
// CDaviObjectVirtualNoCopy, and the last one also calls that of the row.
// FUNCTION: KNIGHTRIDER 0x00521b50
CAICheapTrafficVehicleUpdateState::CAICheapTrafficVehicleUpdateState(
    CAICheapTrafficVehicle* p_vehicle, CUnkVehicleSet* p_set)
    : CVehicleUpdateStateBase(p_vehicle, p_set), m_cheapVehicle(p_vehicle),
      m_unk0x44(-1.0f), m_unk0x48(true), m_unk0x49(false)
{
    ADD_PART(new CNodeCulling(1, "Wheel left front"));
    ADD_PART(new CNodeCulling(1, "Wheel left rear"));
    ADD_PART(new CNodeCulling(1, "Wheel right front"));
    ADD_PART(new CNodeCulling(1, "Wheel right rear"));
}

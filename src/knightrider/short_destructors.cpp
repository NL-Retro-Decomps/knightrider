// A few short destructors. The class names are the game's (from its RTTI); the other files declare these classes
// without their members. The member names are ours.

#include "davi_array.h"
#include "davi_string.h"
#include "ini_file_io.h"

class CRaceMenuStateBase {
public:
    virtual ~CRaceMenuStateBase();
};

class CAIGoalManagerBase {
public:
    virtual ~CAIGoalManagerBase();
};

class CVehicle {
public:
    virtual ~CVehicle();
};

// VTABLE: KNIGHTRIDER 0x006157fc
class CRaceMenuStateWindowLoader : public CRaceMenuStateBase {
public:
    virtual ~CRaceMenuStateWindowLoader();

    char m_unk0x04[0x24];
    int m_unk0x28;
    int m_unk0x2c;
    int m_unk0x30;
};

// VTABLE: KNIGHTRIDER 0x006154ac
class CAIGoalManager : public CAIGoalManagerBase {
public:
    virtual ~CAIGoalManager();
};

// VTABLE: KNIGHTRIDER 0x00613580
class CForceSystemType {
public:
    virtual ~CForceSystemType();

    DaviString m_unk0x04;
};

// One part of a vehicle, destroyed by a function that is not written yet.
class CUnkVehiclePart {
public:
    ~CUnkVehiclePart();

    DaviArray<void*> m_unk0x00;
};

// VTABLE: KNIGHTRIDER 0x00614f48
class CPlayerVehicle : public CVehicle {
public:
    virtual ~CPlayerVehicle();

    char m_unk0x004[0x320 - 4];
    DaviString m_unk0x320;
    int m_unk0x324;
    DaviArray<CUnkVehiclePart> m_unk0x328;
    DaviArray<void*> m_unk0x334;
    DaviArray<void*> m_unk0x340;
    char m_unk0x34c[0x35c - 0x34c];
    DaviArray<void*> m_unk0x35c;
};

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x005190d0
CUnkVehiclePart::~CUnkVehiclePart()
{
}

// FUNCTION: KNIGHTRIDER 0x0051d9e0
CRaceMenuStateWindowLoader::~CRaceMenuStateWindowLoader()
{
    m_unk0x28 = 0;
    m_unk0x30 = 0;
    m_unk0x2c = -1;
}

// FUNCTION: KNIGHTRIDER 0x00519a40
CAIGoalManager::~CAIGoalManager()
{
    // the folded copy of CDaviIniFileWriter::Close: it closes what the goal manager holds
    reinterpret_cast<CDaviIniFileWriter*>(this)->CDaviIniFileWriter::Close();
}

// FUNCTION: KNIGHTRIDER 0x004caac0
CForceSystemType::~CForceSystemType()
{
}

// FUNCTION: KNIGHTRIDER 0x005097b0
CPlayerVehicle::~CPlayerVehicle()
{
}

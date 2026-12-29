// The destructors of two classes with arrays. The class names are the game's (from its RTTI); the other files
// declare these classes without their members. The member names are ours.

#include "davi_array.h"
#include "davi_string.h"

class CDaviGameObject;

// A pointer to a game object that empties when the object goes. Its destructor is instantiated with the menu
// windows (menu_window_focus.cpp).
template <class T>
class CDaviObjectPtr {
public:
    ~CDaviObjectPtr();

    void* m_proxy;
};

// The destructor of the base is the one the classes between leave in place (0x004bde50).
class CDaviGameObjectType {
public:
    virtual ~CDaviGameObjectType();
};

class CRaceGameObjectEntityType : public CDaviGameObjectType {
};

class CVehicleDriver {
public:
    virtual ~CVehicleDriver();
};

class CAIGoalManager {
public:
    virtual ~CAIGoalManager();

    char m_unk0x04[8];
};

// VTABLE: KNIGHTRIDER 0x0060f75c
class CMovieCameraTriggerType : public CRaceGameObjectEntityType {
public:
    virtual ~CMovieCameraTriggerType();

    char m_unk0x04[0x30];
    DaviArray<CDaviObjectPtr<CDaviGameObject> > m_unk0x34;
    DaviArray<void*> m_unk0x40;
    DaviArray<void*> m_unk0x4c;
    int m_unk0x58;
    DaviString m_unk0x5c;
};

// VTABLE: KNIGHTRIDER 0x006154c4
class CAIVehicleDriver : public CVehicleDriver {
public:
    virtual ~CAIVehicleDriver();

    char m_unk0x004[0x10c - 4];
    CAIGoalManager m_unk0x10c;
    DaviArray<void*> m_unk0x118;
    char m_unk0x124[0x16c - 0x124];
    DaviString m_unk0x16c;
    DaviString m_unk0x170;
};

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x004313a0
CMovieCameraTriggerType::~CMovieCameraTriggerType()
{
}

// FUNCTION: KNIGHTRIDER 0x00519e10
CAIVehicleDriver::~CAIVehicleDriver()
{
}

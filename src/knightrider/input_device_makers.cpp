// The input manager gets a maker for each kind of device. CCommonCreator, CDaviInputDevice and the three device
// classes are the game's names (from its RTTI); the other names are ours.

#include "davi_string.h"

class CDaviInputDevice;
class CDaviKeyboardDevice;
class CDaviMouseDevice;
class CDaviJoystickDevice;

// What the table of kinds holds.
class CUnkCreator {
public:
    CUnkCreator() : m_base("CBase") {}
    virtual void Unk0x00() {}

    DaviString m_base; // 0x04
};

template <class B, class D> class CCommonCreator : public CUnkCreator {
public:
    virtual void Unk0x00() {}
};

// VTABLE: KNIGHTRIDER 0x00613490
// class CCommonCreator<CDaviInputDevice, class CDaviKeyboardDevice>

// VTABLE: KNIGHTRIDER 0x00613488
// class CCommonCreator<CDaviInputDevice, class CDaviMouseDevice>

// VTABLE: KNIGHTRIDER 0x00613480
// class CCommonCreator<CDaviInputDevice, class CDaviJoystickDevice>

class CUnkKeyValues {
public:
    void Unk0x004c7210(short p_key, int p_value); // row_appends.cpp
};

class CUnkPartSet {
public:
    void Unk0x004c7020(); // engine_parts_create.cpp
};

class CUnkDeviceManager {
public:
    void Unk0x004c6d00(void* p_instance, void* p_window);
    void Add(short p_kind, CUnkCreator* p_creator)
    {
        reinterpret_cast<CUnkKeyValues*>(this)->Unk0x004c7210(p_kind, reinterpret_cast<int>(p_creator));
    }

    char m_unk0x00[0x48];
    bool m_ready;     // 0x48
    void* m_window;   // 0x4c
    void* m_instance; // 0x50
};

// FUNCTION: KNIGHTRIDER 0x004c6d00
void CUnkDeviceManager::Unk0x004c6d00(void* p_instance, void* p_window)
{
    m_instance = p_instance;
    m_window = p_window;
    Add(1, new CCommonCreator<CDaviInputDevice, CDaviKeyboardDevice>);
    Add(2, new CCommonCreator<CDaviInputDevice, CDaviMouseDevice>);
    Add(3, new CCommonCreator<CDaviInputDevice, CDaviJoystickDevice>);
    reinterpret_cast<CUnkPartSet*>(this)->Unk0x004c7020();
    m_ready = true;
}

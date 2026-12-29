// Sets the dead zone of both axes of an input device. The names are ours; the interface is the one of
// DirectInput, of which only the slot that is used is named.

#include "davi_string.h"

struct CUnkProperty {
    unsigned long m_size;
    unsigned long m_headerSize;
    unsigned long m_object;
    unsigned long m_how;
    unsigned long m_value;
};

class CUnkDeviceInterface {
public:
    virtual long __stdcall Unk0();
    virtual long __stdcall Unk1();
    virtual long __stdcall Unk2();
    virtual long __stdcall Unk3();
    virtual long __stdcall Unk4();
    virtual long __stdcall Unk5();
    virtual long __stdcall SetProperty(int p_property, const CUnkProperty* p_value);
};

class CUnk0x004c62a0 {
public:
    int Unk0x004c62a0(); // the device, as trivial_methods.cpp has it
};

class CUnk0x004c63e0 {
public:
    DaviString Unk0x004c63e0(int p_number) const;
};

class CUnkDeadZoneDevice {
public:
    bool Unk0x004c7ec0(float p_zone);

    CUnkDeviceInterface* Device()
    {
        return reinterpret_cast<CUnkDeviceInterface*>(reinterpret_cast<CUnk0x004c62a0*>(this)->Unk0x004c62a0());
    }

    char m_unk0x00[0x104];
    float m_deadZone; // 0x104
};

// FUNCTION: KNIGHTRIDER 0x004c7ec0
bool CUnkDeadZoneDevice::Unk0x004c7ec0(float p_zone)
{
    CUnkProperty property;
    property.m_size = sizeof(CUnkProperty);
    property.m_headerSize = 0x10;
    property.m_how = 1;
    property.m_value = static_cast<int>(p_zone * 10000.0f);
    property.m_object = 0;
    long result = Device()->SetProperty(5, &property);
    if (result < 0) {
        reinterpret_cast<CUnk0x004c63e0*>(this)->Unk0x004c63e0(result);
        return false;
    }
    property.m_value = static_cast<int>(p_zone * 10000.0f);
    property.m_object = 4;
    if (Device()->SetProperty(5, &property) < 0) {
        return false;
    }
    m_deadZone = p_zone;
    return true;
}

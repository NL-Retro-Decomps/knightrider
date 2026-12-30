// An enumerated input device is made and asked what it can do. The interfaces are those of DirectInput; the other
// names are ours.

struct CUnkGuid {
    unsigned long m_data1;
    unsigned short m_data2;
    unsigned short m_data3;
    unsigned char m_data4[8];
};

// IID_IDirectInputDevice2A, of DirectInput.
// GLOBAL: KNIGHTRIDER 0x0061b250
extern const CUnkGuid g_unk0x0061b250 = {0x5944e682, 0xc92e, 0x11cf, {0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0, 0}};

struct CUnkDeviceInstance {
    unsigned long m_size;  // 0x00
    CUnkGuid m_instance;   // 0x04
    CUnkGuid m_product;    // 0x14
    unsigned long m_type;  // 0x24
};

struct CUnkDeviceCaps {
    unsigned long m_size; // 0x00
    char m_unk0x04[0x2c - 0x04];
};

struct CUnkInputDevice {
    virtual long __stdcall QueryInterface(const CUnkGuid& p_interface, void** p_object);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual long __stdcall GetCapabilities(CUnkDeviceCaps* p_caps);
};

struct CUnkDirectInput {
    virtual long __stdcall QueryInterface(const CUnkGuid& p_interface, void** p_object);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual long __stdcall CreateDevice(const CUnkGuid& p_instance, CUnkInputDevice** p_device, void* p_outer);
};

int Unk0x004c6290(); // trivial_methods.cpp: the DirectInput

class CUnk0x004c62a0 {
public:
    int Unk0x004c62a0(); // trivial_methods.cpp: the device
};

class CUnkStickKind {
public:
    void Unk0x004c6320(int p_type); // settings_steps.cpp
};

class CUnkEnumerated {
public:
    void Unk0x004c62c0(int p_device);

    CUnkInputDevice* Device()
    {
        return reinterpret_cast<CUnkInputDevice*>(reinterpret_cast<CUnk0x004c62a0*>(this)->Unk0x004c62a0());
    }

    char m_unk0x00[0x48];
    CUnkInputDevice* m_device; // 0x48
    void* m_second;            // 0x4c
    CUnkDeviceCaps m_caps;     // 0x50
};

// FUNCTION: KNIGHTRIDER 0x004c62c0
void CUnkEnumerated::Unk0x004c62c0(int p_device)
{
    const CUnkDeviceInstance* instance = reinterpret_cast<const CUnkDeviceInstance*>(p_device);
    reinterpret_cast<CUnkDirectInput*>(Unk0x004c6290())->CreateDevice(instance->m_instance, &m_device, 0);
    m_caps.m_size = sizeof(CUnkDeviceCaps);
    Device()->GetCapabilities(&m_caps);
    Device()->QueryInterface(g_unk0x0061b250, &m_second);
    reinterpret_cast<CUnkStickKind*>(this)->Unk0x004c6320(instance->m_type);
}

// Two more shapes of small methods. All names are ours. A STUB is not written yet.

#pragma auto_inline(off)

class DaviString;

class CAICheapTrafficVehicleUpdateState {
public:
    void Unk0x00516140(int p_unk0, int p_unk1); // object_factories3.cpp
};

class CDaviSettingInfo {
public:
    void Unk0x004b9a60(const DaviString& p_help); // davi_setting.h has the whole class
};

class CUnkCallee0x0050a3d0 {
public:
    bool Unk0x0050a3d0(int p_unk1, int p_unk2);
};

// What CUnkCallee0x0050a3d0 works on. The class above is a base of others here, and stays empty for them.
struct CUnkCheapVehicle {
    char m_unk0x00[0x27c];
    CDaviSettingInfo* m_info;                   // 0x27c
    CAICheapTrafficVehicleUpdateState* m_state; // 0x280
};

// FUNCTION: KNIGHTRIDER 0x0050a3d0
bool CUnkCallee0x0050a3d0::Unk0x0050a3d0(int p_unk1, int p_unk2)
{
    CUnkCheapVehicle* vehicle = reinterpret_cast<CUnkCheapVehicle*>(this);
    vehicle->m_state->Unk0x00516140(p_unk1, p_unk2);
    if (vehicle->m_info) {
        vehicle->m_info->Unk0x004b9a60(*reinterpret_cast<const DaviString*>(p_unk2));
    }
    return true;
}

// defined in sphere_test.cpp
class CUnkCallee0x005294d0 {
public:
    bool Unk0x005294d0(int p_unk1, int p_unk2);
};

class CUnk0x004227f0 : public CUnkCallee0x0050a3d0 {
public:
    bool Unk0x004227f0(int p_unk1, int p_unk2);

    char m_unk0x00[0x3b1];
    bool m_unk0x3b1;
};

// FUNCTION: KNIGHTRIDER 0x004227f0
bool CUnk0x004227f0::Unk0x004227f0(int p_unk1, int p_unk2)
{
    bool result = Unk0x0050a3d0(p_unk1, p_unk2);
    return m_unk0x3b1 ? result : false;
}

class CUnk0x0042e210 : public CUnkCallee0x0050a3d0 {
public:
    bool Unk0x0042e210(int p_unk1, int p_unk2);

    char m_unk0x00[0x3b0];
    bool m_unk0x3b0;
};

// FUNCTION: KNIGHTRIDER 0x0042e210
bool CUnk0x0042e210::Unk0x0042e210(int p_unk1, int p_unk2)
{
    bool result = Unk0x0050a3d0(p_unk1, p_unk2);
    return m_unk0x3b0 ? result : false;
}

class CUnk0x004363b0 : public CUnkCallee0x005294d0 {
public:
    bool Unk0x004363b0(int p_unk1, int p_unk2);

    char m_unk0x00[0x138];
    bool m_unk0x138;
};

// FUNCTION: KNIGHTRIDER 0x004363b0
bool CUnk0x004363b0::Unk0x004363b0(int p_unk1, int p_unk2)
{
    bool result = Unk0x005294d0(p_unk1, p_unk2);
    return m_unk0x138 ? result : false;
}

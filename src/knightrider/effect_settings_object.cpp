// The constructor of an object with the settings of small_lists.cpp in it. All names are ours.

struct CUnkSettings16 {
    CUnkSettings16(int p_a, int p_b, int p_c, int p_d, int p_e, int p_f, int p_g, int p_h, int p_i, int p_j, int p_k,
        int p_l, bool p_m, bool p_n, bool p_o, int p_p); // small_lists.cpp

    int m_numbers[12];
    bool m_flags[3];
    int m_p;
};

class CUnkSettingsRoot {
public:
    CUnkSettingsRoot(int p_unk0, int p_unk1, int p_unk2);
    virtual void V00();

    char m_unk0x04[0x108 - 0x04];
};

struct Settings0x00507720 {
    Settings0x00507720(); // vehicle_settings.cpp

    int m_unk0x00;
    float m_unk0x04[6];
};

class CUnkAnalogControl {
public:
    bool Unk0x00507760(); // option_readers_and_curves.cpp
};

struct CUnkIds {
    CUnkIds(); // leaf_methods_five.cpp

    int m_ids[12];
    bool m_unk0x30;
    bool m_unk0x31;
    float m_unk0x34;
};

// VTABLE: KNIGHTRIDER 0x00614e68
class CUnkSettingsBase : public CUnkSettingsRoot {
public:
    CUnkSettingsBase(int p_unk0, int p_unk1, int p_unk2);
    virtual void V00();

    bool m_unk0x108;
    int m_unk0x10c;
    int m_unk0x110;
    int m_unk0x114;
    Settings0x00507720 m_analog; // 0x118
    int m_unk0x134;
    int m_unk0x138;
    bool m_unk0x13c;
    int m_unk0x140;
    int m_unk0x144;
    int m_unk0x148;
    int m_unk0x14c;
    bool m_unk0x150;
    float m_unk0x154;
    bool m_unk0x158;
    bool m_unk0x159;
    int m_unk0x15c;
    CUnkIds m_ids; // 0x160
    bool m_unk0x198;
    bool m_unk0x199;
    bool m_unk0x19a;
    int m_unk0x19c;
    int m_unk0x1a0;
    int m_unk0x1a4;
    int m_unk0x1a8;
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0050d5c0
CUnkSettingsRoot::CUnkSettingsRoot(int p_unk0, int p_unk1, int p_unk2)
{
}

// FUNCTION: KNIGHTRIDER 0x005078c0
CUnkSettingsBase::CUnkSettingsBase(int p_unk0, int p_unk1, int p_unk2)
    : CUnkSettingsRoot(p_unk0, p_unk1, p_unk2), m_unk0x108(false), m_unk0x10c(0), m_unk0x110(0), m_unk0x114(0),
      m_unk0x134(0), m_unk0x138(0), m_unk0x13c(false),
      m_unk0x140(0), m_unk0x144(0), m_unk0x148(0), m_unk0x14c(0), m_unk0x150(false), m_unk0x154(-1.0f),
      m_unk0x158(false), m_unk0x159(false), m_unk0x15c(0), m_unk0x198(false), m_unk0x199(false), m_unk0x19a(false),
      m_unk0x19c(0), m_unk0x1a0(0), m_unk0x1a4(0), m_unk0x1a8(0)
{
    reinterpret_cast<CUnkAnalogControl*>(&m_analog)->Unk0x00507760();
}
#pragma auto_inline(on)

// VTABLE: KNIGHTRIDER 0x0060f55c
class CUnkSettingsObject : public CUnkSettingsBase {
public:
    CUnkSettingsObject(int p_unk0, int p_unk1, int p_unk2);
    virtual void V00();

    CUnkSettings16 m_settings; // 0x1ac
    char m_unk0x1e4[0x1f4 - 0x1e4];
    int m_unk0x1f4;
    float m_unk0x1f8;
    bool m_unk0x1fc;
    bool m_unk0x1fd;
    int m_unk0x200;
    int m_unk0x204;
    bool m_unk0x208;
};

// FUNCTION: KNIGHTRIDER 0x00429870
CUnkSettingsObject::CUnkSettingsObject(int p_unk0, int p_unk1, int p_unk2)
    : CUnkSettingsBase(p_unk0, p_unk1, p_unk2),
      m_settings(-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, false, false, false, 0x3f800000), m_unk0x1f4(0),
      m_unk0x1f8(-1.0f), m_unk0x1fc(false), m_unk0x1fd(false), m_unk0x200(0), m_unk0x204(0), m_unk0x208(false)
{
}

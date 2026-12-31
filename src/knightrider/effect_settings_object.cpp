// The constructor of an object with the settings of small_lists.cpp in it. All names are ours.

struct CUnkSettings16 {
    CUnkSettings16(int p_a, int p_b, int p_c, int p_d, int p_e, int p_f, int p_g, int p_h, int p_i, int p_j, int p_k,
        int p_l, bool p_m, bool p_n, bool p_o, int p_p); // small_lists.cpp

    int m_numbers[12];
    bool m_flags[3];
    int m_p;
};

class CUnkSettingsBase {
public:
    CUnkSettingsBase(int p_unk0, int p_unk1, int p_unk2);
    virtual void V00();

    char m_unk0x04[0x1ac - 0x04];
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x005078c0
CUnkSettingsBase::CUnkSettingsBase(int p_unk0, int p_unk1, int p_unk2)
{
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

// The settings of the car that a person drives are kept twice. CKITTHumanVehicleDriver is the game's name; the
// other names are ours.

struct CUnkDriveSettings {
    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    int m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20;
    int m_unk0x24;
    int m_unk0x28;
    int m_unk0x2c;
    bool m_unk0x30;
    bool m_unk0x31;
    bool m_unk0x32;
    int m_unk0x34;

    CUnkDriveSettings& operator=(const CUnkDriveSettings& p_other)
    {
        m_unk0x00 = p_other.m_unk0x00;
        m_unk0x04 = p_other.m_unk0x04;
        m_unk0x08 = p_other.m_unk0x08;
        m_unk0x0c = p_other.m_unk0x0c;
        m_unk0x10 = p_other.m_unk0x10;
        m_unk0x14 = p_other.m_unk0x14;
        m_unk0x18 = p_other.m_unk0x18;
        m_unk0x1c = p_other.m_unk0x1c;
        m_unk0x20 = p_other.m_unk0x20;
        m_unk0x24 = p_other.m_unk0x24;
        m_unk0x28 = p_other.m_unk0x28;
        m_unk0x2c = p_other.m_unk0x2c;
        m_unk0x30 = p_other.m_unk0x30;
        m_unk0x31 = p_other.m_unk0x31;
        m_unk0x32 = p_other.m_unk0x32;
        m_unk0x34 = p_other.m_unk0x34;
        return *this;
    }
};

struct CUnkHumanDriveSettings : public CUnkDriveSettings {
    int m_unk0x38;
    int m_unk0x3c;
    int m_unk0x40;
    int m_unk0x44;
};

class CKITTHumanVehicleDriver {
public:
    virtual void Unk0x004299a0(const CUnkHumanDriveSettings& p_settings);

    char m_unk0x04[0x160 - 0x04];
    CUnkDriveSettings m_unk0x160;      // 0x160
    char m_unk0x198[0x1ac - 0x198];
    CUnkHumanDriveSettings m_unk0x1ac; // 0x1ac
};

// FUNCTION: KNIGHTRIDER 0x004299a0
void CKITTHumanVehicleDriver::Unk0x004299a0(const CUnkHumanDriveSettings& p_settings)
{
    m_unk0x160 = p_settings;
    m_unk0x1ac = p_settings;
}

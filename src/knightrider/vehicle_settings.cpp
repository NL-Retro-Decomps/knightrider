// Groups of numbers with their default values. The names are ours.

// Between CDaviGameObjectGraphicalVehicle and CHumanVehicleDriver.
struct Settings0x00507720 {
    Settings0x00507720();

    int m_unk0x00;
    float m_unk0x04;
    float m_unk0x08;
    float m_unk0x0c;
    float m_unk0x10;
    float m_unk0x14;
    float m_unk0x18;
};

// Between CVehicleDetectionPhantomObject and CVehicleDriver.
struct Settings0x0050d4e0 {
    Settings0x0050d4e0();

    float m_unk0x00;
    float m_unk0x04;
    float m_unk0x08;
    float m_unk0x0c;
};

// FUNCTION: KNIGHTRIDER 0x00507720
Settings0x00507720::Settings0x00507720()
{
    m_unk0x00 = 1;
    m_unk0x04 = 0.62f;
    m_unk0x08 = 0.8f;
    m_unk0x0c = 0.6f;
    m_unk0x10 = 0.15f;
    m_unk0x14 = 4.0f;
    m_unk0x18 = 5.0f;
}

// FUNCTION: KNIGHTRIDER 0x0050d4e0
Settings0x0050d4e0::Settings0x0050d4e0()
{
    m_unk0x00 = 5.0f;
    m_unk0x04 = 33.0f;
    m_unk0x08 = 3.0f;
    m_unk0x0c = 0.0f;
}

class CDaviInputDevice {
public:
    virtual bool Unk0x004c6770(int p_unk1, int p_unk2, int p_unk3, int p_unk4); // name guessed

    char m_unk0x04[4];
    short m_unk0x08;
    short m_unk0x0a;
};

// Vtable slot 1 (offset 0x04) of CDaviInputDevice; stores two words and reports success.
// FUNCTION: KNIGHTRIDER 0x004c6770
bool CDaviInputDevice::Unk0x004c6770(int p_unk1, int p_unk2, int p_unk3, int p_unk4)
{
    m_unk0x08 = p_unk3;
    m_unk0x0a = p_unk4;
    return true;
}
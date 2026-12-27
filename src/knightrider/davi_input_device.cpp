// The class name CDaviInputDevice is the game's (from its RTTI). The other names are ours.

class CDaviInputDevice {
public:
    bool Unk0x004c6770(int p_unk0x00, int p_unk0x04, short p_unk0x08, short p_unk0x0c);

private:
    char m_unk0x00[0x08];
    short m_unk0x08;
    short m_unk0x0a;
};

// FUNCTION: KNIGHTRIDER 0x004c6770
bool CDaviInputDevice::Unk0x004c6770(int p_unk0x00, int p_unk0x04, short p_unk0x08, short p_unk0x0c)
{
    m_unk0x08 = p_unk0x08;
    m_unk0x0a = p_unk0x0c;
    return true;
}

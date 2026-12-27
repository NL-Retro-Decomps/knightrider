// The class name CMCMessageGameState is the game's (from its RTTI). The other names are ours.

class CMCMessageGameState {
public:
    void Unk0x005327b0();

private:
    char m_unk0x00[0x14];
    char m_unk0x14;
    char m_unk0x15[0x13];
    char m_unk0x28;
    char m_unk0x29[0x03];
    int m_unk0x2c;
    char m_unk0x30[0x04];
    char m_unk0x34;
};

// FUNCTION: KNIGHTRIDER 0x005327b0
void CMCMessageGameState::Unk0x005327b0()
{
    m_unk0x2c = -1;
    m_unk0x28 = 0;
    m_unk0x34 = 0;
    m_unk0x14 = 0;
}

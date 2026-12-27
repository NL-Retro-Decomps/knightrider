// The class name CSndSource2d is the game's (from its RTTI). The other names are ours.

class SndSourcePart {
public:
    void Unk0x004d7e90(void* p_unk);
};

class CSndSource2d {
public:
    void Unk0x004d37f0(void* p_unk);

private:
    char m_unk0x00[0x48];
    SndSourcePart* m_unk0x48;
};

// FUNCTION: KNIGHTRIDER 0x004d37f0
void CSndSource2d::Unk0x004d37f0(void* p_unk)
{
    m_unk0x48->Unk0x004d7e90(p_unk);
}

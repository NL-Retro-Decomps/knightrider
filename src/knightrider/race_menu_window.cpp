// The class name CRaceMenuWindow is the game's (from its RTTI). The other names are ours.

struct RaceMenuResult {
    int m_unk0x00;
    char m_unk0x04[0x10];
    int m_unk0x14;
};

class CRaceMenuWindow {
public:
    void Unk0x0051dd80(RaceMenuResult* p_result);

private:
    char m_unk0x00[0x284];
    int m_unk0x284;
};

// FUNCTION: KNIGHTRIDER 0x0051dd80
void CRaceMenuWindow::Unk0x0051dd80(RaceMenuResult* p_result)
{
    p_result->m_unk0x00 = 1;
    p_result->m_unk0x14 = m_unk0x284;
}

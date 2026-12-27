// The class name CRaceMenuState is the game's (from its RTTI). The other names are ours.

struct RaceMenuStateCounter {
    char m_unk0x00[0x04];
    int m_unk0x04;
    int m_unk0x08;
};

struct RaceMenuStateLink {
    char m_unk0x00[0x08];
    RaceMenuStateCounter* m_unk0x08;
};

struct RaceMenuStateOut {
    char m_unk0x00[0x0c];
    int m_unk0x0c;
    int m_unk0x10;
};

class CRaceMenuState {
public:
    void Unk0x0051d0c0(RaceMenuStateOut* p_out);

private:
    char m_unk0x04[0x24];
    RaceMenuStateLink* m_unk0x28;

public:
    virtual ~CRaceMenuState();
};

// FUNCTION: KNIGHTRIDER 0x0051d0c0
void CRaceMenuState::Unk0x0051d0c0(RaceMenuStateOut* p_out)
{
    p_out->m_unk0x0c = m_unk0x28->m_unk0x08->m_unk0x04;
    p_out->m_unk0x10 = m_unk0x28->m_unk0x08->m_unk0x08;
}

// Deleting destructors. A destructor marked STUB is not matched yet.
#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x0051c9d0
CRaceMenuState::~CRaceMenuState()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0051c9b0
// CRaceMenuState::`scalar deleting destructor'

#pragma auto_inline(on)

// The class name CSndSource2d is the game's (from its RTTI). The other names are ours.

class SndSourcePart {
public:
    void Unk0x004d7e90(void* p_unk);
};

class CSndSource2d {
public:
    void Unk0x004d37f0(void* p_unk);

private:
    char m_unk0x04[0x44];
    SndSourcePart* m_unk0x48;

public:
    virtual ~CSndSource2d();
};

// FUNCTION: KNIGHTRIDER 0x004d37f0
void CSndSource2d::Unk0x004d37f0(void* p_unk)
{
    m_unk0x48->Unk0x004d7e90(p_unk);
}

// Deleting destructors. A destructor marked STUB is not matched yet.
#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x004d3790
CSndSource2d::~CSndSource2d()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004d3770
// CSndSource2d::`scalar deleting destructor'

#pragma auto_inline(on)

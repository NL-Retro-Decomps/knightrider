// The class name CVehicleBase is the game's (from its RTTI). The other names are ours.

struct VehicleBaseDeep {
    char m_unk0x00[0x20];
    char m_unk0x20;
};

struct VehicleBaseMiddle {
    char m_unk0x00[0xac];
    VehicleBaseDeep* m_unk0xac;
};

class CVehicleBase {
public:
    void Unk0x0050b220();

private:
    char m_unk0x04[0x30];
    VehicleBaseMiddle* m_unk0x34;
    char m_unk0x38[0xbc];
    char m_unk0xf4;

public:
    virtual ~CVehicleBase();
};

// FUNCTION: KNIGHTRIDER 0x0050b220
void CVehicleBase::Unk0x0050b220()
{
    m_unk0xf4 = m_unk0x34->m_unk0xac->m_unk0x20;
}

// Deleting destructors. A destructor marked STUB is not matched yet.
#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x0050ae40
CVehicleBase::~CVehicleBase()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0050ae20
// CVehicleBase::`scalar deleting destructor'

#pragma auto_inline(on)

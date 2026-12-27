// The class name CVehicleBase is the game's (from its RTTI). The other names are ours.

struct VehicleBaseDeep {
    char m_unk0x00[0x20];
    char m_unk0x20;
};

struct VehicleBaseMiddle {
    char m_unk0x00[0xac];
    VehicleBaseDeep* m_unk0xac;
};

class CVehicleBase;

// The class of the object at 0xd0 is not known yet.
class CUnk0x004ffc80 {
public:
    void Unk0x004ffc80(CVehicleBase* p_vehicle);
};

class CVehicleBase {
public:
    void Unk0x0050b200(CUnk0x004ffc80* p_unk, int p_unused);
    void Unk0x0050b220();

private:
    char m_unk0x04[0x30];
    VehicleBaseMiddle* m_unk0x34;
    char m_unk0x38[0x98];
    CUnk0x004ffc80* m_unk0xd0;
    char m_unk0xd4[0x20];
    char m_unk0xf4;

public:
    virtual ~CVehicleBase();
};

// The compiler puts the store between the push of the argument and the call by itself.
// FUNCTION: KNIGHTRIDER 0x0050b200
void CVehicleBase::Unk0x0050b200(CUnk0x004ffc80* p_unk, int p_unused)
{
    m_unk0xd0 = p_unk;
    p_unk->Unk0x004ffc80(this);
}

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

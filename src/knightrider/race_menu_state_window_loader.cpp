// The class name CRaceMenuStateWindowLoader is the game's (from its RTTI). The other names are ours.
// The virtual slots are numbered by their offset in the table: V40 is slot 16, V44 is slot 17.

class CRaceMenuStateWindowLoader {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40(void* p_unk);
    virtual void V44(void* p_unk);

    void Unk0x0051da20(void* p_unk);

private:
    char m_unk0x04[0x0c];
    int m_unk0x10;

public:
    virtual ~CRaceMenuStateWindowLoader();
};

// FUNCTION: KNIGHTRIDER 0x0051da20
void CRaceMenuStateWindowLoader::Unk0x0051da20(void* p_unk)
{
    switch (m_unk0x10) {
    case 1:
        V40(p_unk);
        break;
    case 2:
        V44(p_unk);
        break;
    }
}

// Deleting destructors. A destructor marked STUB is not matched yet.
#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x0051d9e0
CRaceMenuStateWindowLoader::~CRaceMenuStateWindowLoader()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0051d9c0
// CRaceMenuStateWindowLoader::`scalar deleting destructor'

#pragma auto_inline(on)

// The class name CDaviGameObject is the game's (from its RTTI). The other names are ours.
// The virtual slots are numbered by their offset in the table: V2c is slot 11.

class CDaviGameObject {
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
    virtual void V2c(void* p_a, void* p_b);

    void Unk0x004b75c0(void* p_a, void* p_b);

public:
    virtual ~CDaviGameObject();
};

// FUNCTION: KNIGHTRIDER 0x004b75c0
void CDaviGameObject::Unk0x004b75c0(void* p_a, void* p_b)
{
    V2c(p_a, p_b);
}

// Deleting destructors. A destructor marked STUB is not matched yet.
#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x004b6fe0
CDaviGameObject::~CDaviGameObject()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004be6d0
// CDaviGameObject::`scalar deleting destructor'

#pragma auto_inline(on)

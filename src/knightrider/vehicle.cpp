// CVehicle virtual functions that make an object. The class names come from the program's type
// information; the function and parameter names are ours. A STUB is not written yet.

#pragma auto_inline(off)

// The object CVehicle::Unk0x0050fcc0 makes: 0x268 bytes, built by the constructor at 0x50b400,
// whose vtable is 0x6150bc (CVehicleCollisionHandler in data/classes.tsv). // name guessed
class CVehicleCollisionHandler {
public:
    CVehicleCollisionHandler(void* p_vehicle);

    char m_unk0x00[0x268];
};

// STUB: KNIGHTRIDER 0x0050b400
CVehicleCollisionHandler::CVehicleCollisionHandler(void* p_vehicle)
{
}

class CVehicle {
public:
    CVehicleCollisionHandler* Unk0x0050fcc0(int p_unk0, int p_unk1); // name guessed
};

// FUNCTION: KNIGHTRIDER 0x0050fcc0
CVehicleCollisionHandler* CVehicle::Unk0x0050fcc0(int p_unk0, int p_unk1)
{
    return new CVehicleCollisionHandler(this);
}
#include "ini_file_io.h"

// The class name is the game's (from its RTTI). Members and functions are ours.

class CDaviMenuAnimationEditGridRef {
public:
    // name guessed: virtual function, slot 3 (offset 0x0c) of the vtable at 0x00611a18
    void Unk0x00497920();

private:
    char m_pad0x00[0x18]; // 0x00
    NiFile* m_unk0x18;    // 0x18
};

// FUNCTION: KNIGHTRIDER 0x00497920
void CDaviMenuAnimationEditGridRef::Unk0x00497920()
{
    if (m_unk0x18) {
        delete m_unk0x18;
    }
    m_unk0x18 = 0;
}
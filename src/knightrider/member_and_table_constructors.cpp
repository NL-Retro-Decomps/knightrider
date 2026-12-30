// Constructors and destructors of classes whose tables other files already name. Class names with a table are
// the game's; the member names and the names with "Unk" are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#pragma auto_inline(off)

class CDaviObjectNoCopy {
public:
    ~CDaviObjectNoCopy();
};

class CUnkTwoBounds {
public:
    CUnkTwoBounds();

    char m_unk0x00[0x2c];
};

class CUnkCollisionPart0x0050c3d0 {
public:
    CUnkCollisionPart0x0050c3d0();

    char m_unk0x00[0x30];
};

class CVehicleDamageRegistration : public CDaviObjectNoCopy {
public:
    CVehicleDamageRegistration();
    virtual ~CVehicleDamageRegistration();

    bool m_unk0x04;
    int m_unk0x08;
    CUnkTwoBounds m_unk0x0c[10];
    char m_unk0x1c4[0x18];
    int m_unk0x1dc;
    CUnkCollisionPart0x0050c3d0 m_unk0x1e0;
    int m_unk0x210;
    int m_unk0x214;
    int m_unk0x218;
    int m_unk0x21c;
    int m_unk0x220;
};

// FUNCTION: KNIGHTRIDER 0x0050c410
CVehicleDamageRegistration::CVehicleDamageRegistration() : m_unk0x08(0)
{
    m_unk0x210 = 0;
    m_unk0x1dc = 0;
    m_unk0x04 = false;
    m_unk0x214 = 0;
    m_unk0x218 = 0;
    m_unk0x21c = 0;
    m_unk0x220 = 0;
}

#pragma auto_inline(on)

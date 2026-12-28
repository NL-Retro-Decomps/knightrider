// Copies the values of one set of vehicle physics settings into another, member by member. What the members
// hold is not known; the names of the classes, of the function and of the members are ours.

#include "davi_string.h"

class CUnkCopyVector {
public:
    void Set(float p_x, float p_y, float p_z)
    {
        m_x = p_x;
        m_y = p_y;
        m_z = p_z;
    }

    float m_x;
    float m_y;
    float m_z;
};

class CUnkCopyPoint {
public:
    int m_x;
    int m_y;
    int m_z;
};

class CUnkCopyBlock {
public:
    int m_values[6];
};

class CUnkCopyPair {
public:
    CUnkCopyPair& operator=(const CUnkCopyPair& p_other)
    {
        m_first = p_other.m_first;
        m_second = p_other.m_second;
        return *this;
    }

    int m_first;
    int m_second;
};

class CUnk0x004c4b20Data {
public:
    char m_unk0x000[0x10];
    int m_unk0x010; // 0x010
    char m_unk0x014[0x8];
    int m_unk0x01c; // 0x01c
    int m_unk0x020; // 0x020
    CUnkCopyVector m_unk0x024; // 0x024
    char m_unk0x030[0x8];
    int m_unk0x038; // 0x038
    float m_unk0x03c; // 0x03c
    float m_unk0x040; // 0x040
    float m_unk0x044; // 0x044
    char m_unk0x048[0x54];
    CUnkCopyPoint m_unk0x09c; // 0x09c
    char m_unk0x0a8; // 0x0a8
    char m_unk0x0a9[0x33f];
    int m_unk0x3e8; // 0x3e8
    int m_unk0x3ec; // 0x3ec
    char m_unk0x3f0[0x24];
    int m_unk0x414; // 0x414
    int m_unk0x418; // 0x418
    int m_unk0x41c; // 0x41c
    int m_unk0x420; // 0x420
    int m_unk0x424; // 0x424
    int m_unk0x428; // 0x428
    int m_unk0x42c; // 0x42c
    int m_unk0x430; // 0x430
    int m_unk0x434; // 0x434
    int m_unk0x438; // 0x438
    int m_unk0x43c; // 0x43c
    int m_unk0x440; // 0x440
    int m_unk0x444; // 0x444
    int m_unk0x448; // 0x448
    int m_unk0x44c; // 0x44c
    int m_unk0x450; // 0x450
    int m_unk0x454; // 0x454
    int m_unk0x458; // 0x458
    int m_unk0x45c; // 0x45c
    int m_unk0x460; // 0x460
    int m_unk0x464; // 0x464
    int m_unk0x468; // 0x468
    int m_unk0x46c; // 0x46c
    int m_unk0x470; // 0x470
    int m_unk0x474; // 0x474
    int m_unk0x478; // 0x478
    int m_unk0x47c; // 0x47c
    int m_unk0x480; // 0x480
    int m_unk0x484; // 0x484
    int m_unk0x488; // 0x488
    int m_unk0x48c; // 0x48c
    int m_unk0x490; // 0x490
    int m_unk0x494; // 0x494
    int m_unk0x498; // 0x498
    int m_unk0x49c; // 0x49c
    int m_unk0x4a0; // 0x4a0
    int m_unk0x4a4; // 0x4a4
    int m_unk0x4a8; // 0x4a8
    int m_unk0x4ac; // 0x4ac
    int m_unk0x4b0[8]; // 0x4b0
    int m_unk0x4d0; // 0x4d0
    int m_unk0x4d4; // 0x4d4
    int m_unk0x4d8; // 0x4d8
    int m_unk0x4dc; // 0x4dc
    char m_unk0x4e0[0x4];
    int m_unk0x4e4; // 0x4e4
    int m_unk0x4e8; // 0x4e8
    int m_unk0x4ec; // 0x4ec
    int m_unk0x4f0; // 0x4f0
    CUnkCopyPair m_unk0x4f4[10]; // 0x4f4
    CUnkCopyPair m_unk0x544[10]; // 0x544
    CUnkCopyPair m_unk0x594[10]; // 0x594
    int m_unk0x5e4; // 0x5e4
    int m_unk0x5e8; // 0x5e8
    CUnkCopyBlock m_unk0x5ec; // 0x5ec
    CUnkCopyBlock m_unk0x604; // 0x604
    int m_unk0x61c; // 0x61c
    int m_unk0x620; // 0x620
    int m_unk0x624; // 0x624
    int m_unk0x628; // 0x628
    int m_unk0x62c; // 0x62c
    int m_unk0x630; // 0x630
    int m_unk0x634; // 0x634
    int m_unk0x638; // 0x638
    int m_unk0x63c; // 0x63c
    int m_unk0x640; // 0x640
    int m_unk0x644; // 0x644
    int m_unk0x648; // 0x648
    int m_unk0x64c; // 0x64c
};

class CUnk0x004c4b20 {
public:
    bool Unk0x004c4b20(CUnk0x004c4b20Data* p_to, CUnk0x004c4b20Data* p_from);
};

// Does not match yet: the three loops over ten pairs work out their pointers in another way.
// FUNCTION: KNIGHTRIDER 0x004c4b20
bool CUnk0x004c4b20::Unk0x004c4b20(CUnk0x004c4b20Data* p_to, CUnk0x004c4b20Data* p_from)
{
    if (p_to == 0 || p_from == 0) {
        return false;
    }
    p_to->m_unk0x01c = p_from->m_unk0x01c;
    p_to->m_unk0x020 = p_from->m_unk0x020;
    p_to->m_unk0x024.Set(p_from->m_unk0x024.m_x, p_from->m_unk0x024.m_y, p_from->m_unk0x024.m_z);
    p_to->m_unk0x038 = p_from->m_unk0x038;
    p_to->m_unk0x03c = 1.2f;
    p_to->m_unk0x040 = 1.0f;
    p_to->m_unk0x044 = 1.05f;
    p_to->m_unk0x010 = p_from->m_unk0x010;
    p_to->m_unk0x0a8 = p_from->m_unk0x0a8;
    p_to->m_unk0x09c = p_from->m_unk0x09c;
    p_to->m_unk0x45c = p_from->m_unk0x45c;
    p_to->m_unk0x460 = p_from->m_unk0x460;
    p_to->m_unk0x464 = p_from->m_unk0x464;
    p_to->m_unk0x468 = p_from->m_unk0x468;
    p_to->m_unk0x46c = p_from->m_unk0x46c;
    p_to->m_unk0x470 = p_from->m_unk0x470;
    p_to->m_unk0x3ec = p_from->m_unk0x3ec;
    p_to->m_unk0x494 = p_from->m_unk0x494;
    p_to->m_unk0x498 = p_from->m_unk0x498;
    p_to->m_unk0x49c = p_from->m_unk0x49c;
    p_to->m_unk0x3e8 = p_from->m_unk0x3e8;
    p_to->m_unk0x474 = p_from->m_unk0x474;
    p_to->m_unk0x478 = p_from->m_unk0x478;
    p_to->m_unk0x47c = p_from->m_unk0x47c;
    p_to->m_unk0x480 = p_from->m_unk0x480;
    p_to->m_unk0x4a0 = p_from->m_unk0x4a0;
    p_to->m_unk0x4a4 = p_from->m_unk0x4a4;
    p_to->m_unk0x484 = p_from->m_unk0x484;
    p_to->m_unk0x488 = p_from->m_unk0x488;
    p_to->m_unk0x48c = p_from->m_unk0x48c;
    p_to->m_unk0x490 = p_from->m_unk0x490;
    p_to->m_unk0x4a8 = p_from->m_unk0x4a8;
    p_to->m_unk0x4ac = p_from->m_unk0x4ac;
    DaviString unused;
    for (int i = 0; i < p_to->m_unk0x4ac; i++) {
        p_to->m_unk0x4b0[i] = p_from->m_unk0x4b0[i];
    }
    p_to->m_unk0x414 = p_from->m_unk0x414;
    p_to->m_unk0x418 = p_from->m_unk0x418;
    p_to->m_unk0x424 = p_from->m_unk0x424;
    p_to->m_unk0x428 = p_from->m_unk0x428;
    p_to->m_unk0x434 = p_from->m_unk0x434;
    p_to->m_unk0x438 = p_from->m_unk0x438;
    p_to->m_unk0x41c = p_from->m_unk0x41c;
    p_to->m_unk0x420 = p_from->m_unk0x420;
    p_to->m_unk0x42c = p_from->m_unk0x42c;
    p_to->m_unk0x430 = p_from->m_unk0x430;
    p_to->m_unk0x43c = p_from->m_unk0x43c;
    p_to->m_unk0x440 = p_from->m_unk0x440;
    p_to->m_unk0x454 = p_from->m_unk0x454;
    p_to->m_unk0x458 = p_from->m_unk0x458;
    p_to->m_unk0x628 = p_from->m_unk0x628;
    p_to->m_unk0x62c = p_from->m_unk0x62c;
    p_to->m_unk0x630 = p_from->m_unk0x630;
    p_to->m_unk0x634 = p_from->m_unk0x634;
    p_to->m_unk0x638 = p_from->m_unk0x638;
    p_to->m_unk0x63c = p_from->m_unk0x63c;
    p_to->m_unk0x640 = p_from->m_unk0x640;
    p_to->m_unk0x644 = p_from->m_unk0x644;
    p_to->m_unk0x648 = p_from->m_unk0x648;
    p_to->m_unk0x64c = p_from->m_unk0x64c;
    p_to->m_unk0x4e4 = p_from->m_unk0x4e4;
    p_to->m_unk0x4ec = p_from->m_unk0x4ec;
    p_to->m_unk0x4e8 = p_from->m_unk0x4e8;
    p_to->m_unk0x4f0 = p_from->m_unk0x4f0;
    p_to->m_unk0x444 = p_from->m_unk0x444;
    p_to->m_unk0x448 = p_from->m_unk0x448;
    p_to->m_unk0x44c = p_from->m_unk0x44c;
    p_to->m_unk0x450 = p_from->m_unk0x450;
    p_to->m_unk0x4d0 = p_from->m_unk0x4d0;
    p_to->m_unk0x4d4 = p_from->m_unk0x4d4;
    p_to->m_unk0x4d8 = p_from->m_unk0x4d8;
    p_to->m_unk0x4dc = p_from->m_unk0x4dc;
    p_to->m_unk0x5e4 = p_from->m_unk0x5e4;
    p_to->m_unk0x5e8 = p_from->m_unk0x5e8;
    p_to->m_unk0x604 = p_from->m_unk0x604;
    p_to->m_unk0x5ec = p_from->m_unk0x5ec;
    p_to->m_unk0x61c = p_from->m_unk0x61c;
    p_to->m_unk0x620 = p_from->m_unk0x620;
    p_to->m_unk0x624 = p_from->m_unk0x624;
    for (int i4f4 = 0; i4f4 < 10; i4f4++) {
        p_to->m_unk0x4f4[i4f4] = p_from->m_unk0x4f4[i4f4];
    }
    for (int i544 = 0; i544 < 10; i544++) {
        p_to->m_unk0x544[i544] = p_from->m_unk0x544[i544];
    }
    for (int i594 = 0; i594 < 10; i594++) {
        p_to->m_unk0x594[i594] = p_from->m_unk0x594[i594];
    }
    return true;
}

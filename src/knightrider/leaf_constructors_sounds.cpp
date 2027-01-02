// Constructors of some small records, and two checks. The class names that are not the
// game's RTTI names, and all member names, are ours.

#include "davi_string.h"


class CUnk0x004cb020 {
public:
    CUnk0x004cb020();

    DaviString m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    bool m_unk0x14;
};

// FUNCTION: KNIGHTRIDER 0x004cb020
CUnk0x004cb020::CUnk0x004cb020()
{
    m_unk0x00 = DaviString("Undefined");
    m_unk0x08 = 0;
    m_unk0x0c = 0;
    m_unk0x10 = 0;
    m_unk0x14 = false;
}

class CUnk0x00511a50 {
public:
    CUnk0x00511a50();

    bool m_unk0x00;
    int m_unk0x04;
    bool m_unk0x08;
    DaviString m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    int m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20;
    int m_unk0x24;
    int m_unk0x28;
};

// FUNCTION: KNIGHTRIDER 0x00511a50
CUnk0x00511a50::CUnk0x00511a50()
    : m_unk0x00(false), m_unk0x04(-1), m_unk0x08(false), m_unk0x10(0), m_unk0x14(0), m_unk0x18(0), m_unk0x1c(0),
      m_unk0x20(0), m_unk0x24(0), m_unk0x28(0)
{
}

class CUnk0x004d5350 {
public:
    CUnk0x004d5350();

    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
    bool m_unk0x0c;
    DaviString m_unk0x10;
    DaviString m_unk0x14;
    int m_unk0x18;
    bool m_unk0x1c;
    bool m_unk0x1d;
};

// FUNCTION: KNIGHTRIDER 0x004d5350
CUnk0x004d5350::CUnk0x004d5350()
    : m_unk0x00(0), m_unk0x04(0), m_unk0x08(0), m_unk0x0c(false), m_unk0x18(-1), m_unk0x1c(true), m_unk0x1d(false)
{
}

class CLeaf0x004c77d0 {
public:
    float Unk0x004c77d0();
};

class CUnk0x004c5dc0 {
public:
    bool Unk0x004c5dc0();

    CLeaf0x004c77d0** m_items; // 0x00
    int m_count;               // 0x04
};

// FUNCTION: KNIGHTRIDER 0x004c5dc0
bool CUnk0x004c5dc0::Unk0x004c5dc0()
{
    int above = 0;
    int count = m_count;
    for (int i = 0; i < count; i++) {
        CLeaf0x004c77d0* item = m_items[i];
        if (item->Unk0x004c77d0() > 0.001f) {
            above++;
        }
    }
    return above == count;
}

struct CUnkFlags0x0050af30 {
    char m_unk0x00[0x48];
    bool m_on;
};

struct CUnkArgs0x0050af30 {
    int m_unk0x00[3];
    CUnkFlags0x0050af30* m_flags; // 0x0c
};

class CVehicleBase {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void Unk0x44(CUnkArgs0x0050af30* p_args);
    virtual void Unk0x48();
    virtual void V19();
    virtual void Unk0x50(CUnkFlags0x0050af30* p_flags);

    void Unk0x0050af30(CUnkArgs0x0050af30* p_args);
};

// FUNCTION: KNIGHTRIDER 0x0050af30
void CVehicleBase::Unk0x0050af30(CUnkArgs0x0050af30* p_args)
{
    if (p_args->m_flags->m_on) {
        Unk0x44(p_args);
    }
    if (p_args->m_flags->m_on) {
        Unk0x48();
    }
    Unk0x50(p_args->m_flags);
}

// Small methods of the race menu's state and of others that choose what to do next. The class names that are not the
// game's RTTI names, and all member names, are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CUnkHeld : public CDaviRC {};

class CUnkCallee0x004be8a0 {
public:
    void Unk0x004be8a0(int p_unk, CDaviRCPtr<CUnkHeld> p_held);
};

class CRaceMenuState {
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
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual CUnkHeld* Unk0x5c();
    virtual CUnkHeld* Unk0x60();

    void Unk0x0051ca00();
    void Unk0x0051ca30();
    void Unk0x0051ca60();

    char m_unk0x04[0x10];
    bool m_unk0x14; // 0x14
};

// FUNCTION: KNIGHTRIDER 0x0051ca00
void CRaceMenuState::Unk0x0051ca00()
{
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(3, Unk0x5c());
}

// FUNCTION: KNIGHTRIDER 0x0051ca30
void CRaceMenuState::Unk0x0051ca30()
{
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(4, Unk0x60());
}

// FUNCTION: KNIGHTRIDER 0x0051ca60
void CRaceMenuState::Unk0x0051ca60()
{
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(5, 0);
    m_unk0x14 = true;
}

class CUnk0x00532ff0 {
public:
    void Unk0x00533770();
    void Unk0x00533810();
    void Unk0x00533830();
    void Unk0x005339f0();
};

class CUnk0x00533c20 {
public:
    void Unk0x00533c20();
};

class CUnk0x005337f0 {
public:
    void Unk0x005337f0();
};

class CLeaf0x00533700 {
public:
    unsigned char Unk0x00533700();
};

class CUnk0x00533850 {
public:
    void Unk0x005340e0();
    void Unk0x00534120();
};

struct CUnkDispatchData {
    char m_unk0x00[0x14];
    bool m_unk0x14;
    char m_unk0x15[0x17];
    int m_unk0x2c;
};

class CUnkAsked {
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
    virtual bool Unk0x24();
};

class CUnkDispatcher {
public:
    void Unk0x005330b0();
    void Unk0x005334b0();
    void Unk0x005334d0();
    void Unk0x00533630();
    void Unk0x00533660();

    CUnk0x00532ff0* Menu() { return reinterpret_cast<CUnk0x00532ff0*>(this); }

    char m_unk0x00[0x2c];
    int m_unk0x2c; // 0x2c
    char m_unk0x30[4];
    CUnkDispatchData* m_data; // 0x34
    CUnkAsked* m_asked;       // 0x38
    char m_unk0x3c[0x0c];
    bool* m_unk0x48; // 0x48
};

// FUNCTION: KNIGHTRIDER 0x005330b0
void CUnkDispatcher::Unk0x005330b0()
{
    if (reinterpret_cast<CLeaf0x00533700*>(this)->Unk0x00533700()) {
        reinterpret_cast<CUnk0x00533850*>(this)->Unk0x00534120();
    }
    else {
        reinterpret_cast<CUnk0x00533850*>(this)->Unk0x005340e0();
    }
}

// FUNCTION: KNIGHTRIDER 0x005334b0
void CUnkDispatcher::Unk0x005334b0()
{
    if (!m_data->m_unk0x2c) {
        *m_unk0x48 = false;
        Menu()->Unk0x00533830();
    }
    else {
        Menu()->Unk0x00533810();
    }
}

// FUNCTION: KNIGHTRIDER 0x005334d0
void CUnkDispatcher::Unk0x005334d0()
{
    if (m_data->m_unk0x14) {
        if (m_unk0x2c == 1) {
            Menu()->Unk0x00533830();
        }
        else {
            reinterpret_cast<CUnk0x00533c20*>(this)->Unk0x00533c20();
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x00533630
void CUnkDispatcher::Unk0x00533630()
{
    if (m_asked->Unk0x24()) {
        reinterpret_cast<CUnk0x005337f0*>(this)->Unk0x005337f0();
    }
    else {
        Menu()->Unk0x005339f0();
    }
}

// FUNCTION: KNIGHTRIDER 0x00533660
void CUnkDispatcher::Unk0x00533660()
{
    if (m_data->m_unk0x14) {
        if (m_unk0x2c != 3) {
            Menu()->Unk0x00533770();
        }
        else {
            Menu()->Unk0x00533830();
        }
    }
}

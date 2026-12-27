// Methods that call another method of the same object when a flag is set. All names are ours. The methods
// that are called are not matched yet; their empty bodies only carry the addresses.

#include "davi_rc_ptr.h"

class CUnkHeld {
public:
    void AddRef();
    void Release();
};

// As in small_methods2.cpp and menu_state_changes.cpp.
class CUnkCallee0x004be8a0 {
public:
    void Unk0x004be8a0(int p_unk, CDaviRCPtr<CUnkHeld> p_held);
};

struct CUnk0x00532ff0Sub {
    char m_unk0x00[0x14];
    bool m_unk0x14;
    char m_unk0x15[0x13];
    char m_unk0x28;
    char m_unk0x29[0x3];
    int m_unk0x2c;
};

// What a menu state keeps.
class CUnk0x00532ff0Device {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08();
    virtual bool Unk0x24();
};

class CUnk0x00532ff0 : public CUnkCallee0x004be8a0 {
public:
    void Unk0x00532ff0();
    void Unk0x005332e0();
    void Unk0x00533330();
    void Unk0x00533380();
    void Unk0x005333c0();
    void Unk0x00533400();
    void Unk0x00533490();
    void Unk0x005334a0();
    void Unk0x005334f0();
    void Unk0x00533500();
    void Unk0x00533510();
    void Unk0x00533590();
    void Unk0x005335e0();
    void Unk0x00533650();
    void Unk0x00533750();
    void Unk0x00533770();
    void Unk0x00533810();
    void Unk0x00533830();
    void Unk0x005339f0();
    void Unk0x00533a30();
    void Unk0x00533a50();
    void Unk0x00533ba0();
    void Unk0x00533c00();
    void Unk0x00533cc0();
    void Unk0x00533d00();
    void Unk0x00533d20();
    void Unk0x00533d40();
    void Unk0x00534040();
    void Unk0x00533000();
    void Unk0x005330d0();
    void Unk0x00533110();
    void Unk0x005332f0();
    void Unk0x00533340();
    void Unk0x00533390();
    void Unk0x005333d0();
    void Unk0x00533460();
    void Unk0x005335a0();
    void Unk0x005335f0();
    bool Unk0x005336b0();
    bool Unk0x005336e0();
    void Unk0x00533710();
    void Unk0x005337b0();
    void Unk0x00533890();
    void Unk0x00533ad0();
    void Unk0x00533b60();
    void Unk0x00533d60();
    void Unk0x00533dc0();
    void Unk0x00533fa0();
    void Unk0x00534060();
    void Unk0x005340c0();

    char m_unk0x00[0x34];
    CUnk0x00532ff0Sub* m_unk0x34;
    CUnk0x00532ff0Device* m_unk0x38;
};

#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x00533750
void CUnk0x00532ff0::Unk0x00533750()
{
}

// STUB: KNIGHTRIDER 0x00533770
void CUnk0x00532ff0::Unk0x00533770()
{
}

// FUNCTION: KNIGHTRIDER 0x00533810
void CUnk0x00532ff0::Unk0x00533810()
{
    Unk0x004be8a0(2, 0);
}

// STUB: KNIGHTRIDER 0x00533830
void CUnk0x00532ff0::Unk0x00533830()
{
}

// STUB: KNIGHTRIDER 0x005339f0
void CUnk0x00532ff0::Unk0x005339f0()
{
}

// STUB: KNIGHTRIDER 0x00533a30
void CUnk0x00532ff0::Unk0x00533a30()
{
}

// STUB: KNIGHTRIDER 0x00533a50
void CUnk0x00532ff0::Unk0x00533a50()
{
}

// STUB: KNIGHTRIDER 0x00533ba0
void CUnk0x00532ff0::Unk0x00533ba0()
{
}

// STUB: KNIGHTRIDER 0x00533c00
void CUnk0x00532ff0::Unk0x00533c00()
{
}

// STUB: KNIGHTRIDER 0x00533cc0
void CUnk0x00532ff0::Unk0x00533cc0()
{
}

// STUB: KNIGHTRIDER 0x00533d00
void CUnk0x00532ff0::Unk0x00533d00()
{
}

// STUB: KNIGHTRIDER 0x00533d20
void CUnk0x00532ff0::Unk0x00533d20()
{
}

// STUB: KNIGHTRIDER 0x00533d40
void CUnk0x00532ff0::Unk0x00533d40()
{
}

// STUB: KNIGHTRIDER 0x00534040
void CUnk0x00532ff0::Unk0x00534040()
{
}

// FUNCTION: KNIGHTRIDER 0x00532ff0
void CUnk0x00532ff0::Unk0x00532ff0()
{
    if (m_unk0x34->m_unk0x14) {
        Unk0x00533750();
    }
}

// FUNCTION: KNIGHTRIDER 0x005332e0
void CUnk0x00532ff0::Unk0x005332e0()
{
    if (m_unk0x34->m_unk0x14) {
        Unk0x00533d00();
    }
}

// FUNCTION: KNIGHTRIDER 0x00533330
void CUnk0x00532ff0::Unk0x00533330()
{
    if (m_unk0x34->m_unk0x14) {
        Unk0x00534040();
    }
}

// FUNCTION: KNIGHTRIDER 0x00533380
void CUnk0x00532ff0::Unk0x00533380()
{
    if (m_unk0x34->m_unk0x14) {
        Unk0x00533cc0();
    }
}

// FUNCTION: KNIGHTRIDER 0x005333c0
void CUnk0x00532ff0::Unk0x005333c0()
{
    if (m_unk0x34->m_unk0x14) {
        Unk0x00533810();
    }
}

// FUNCTION: KNIGHTRIDER 0x00533400
void CUnk0x00532ff0::Unk0x00533400()
{
    if (m_unk0x34->m_unk0x14) {
        Unk0x00533d40();
    }
}

// FUNCTION: KNIGHTRIDER 0x00533490
void CUnk0x00532ff0::Unk0x00533490()
{
    if (m_unk0x34->m_unk0x14) {
        Unk0x00533770();
    }
}

// FUNCTION: KNIGHTRIDER 0x005334a0
void CUnk0x00532ff0::Unk0x005334a0()
{
    if (m_unk0x34->m_unk0x14) {
        Unk0x00533a30();
    }
}

// FUNCTION: KNIGHTRIDER 0x005334f0
void CUnk0x00532ff0::Unk0x005334f0()
{
    if (m_unk0x34->m_unk0x14) {
        Unk0x00533a50();
    }
}

// FUNCTION: KNIGHTRIDER 0x00533500
void CUnk0x00532ff0::Unk0x00533500()
{
    if (m_unk0x34->m_unk0x14) {
        Unk0x00533830();
    }
}

// FUNCTION: KNIGHTRIDER 0x00533510
void CUnk0x00532ff0::Unk0x00533510()
{
    if (m_unk0x34->m_unk0x14) {
        Unk0x00533d20();
    }
}

// FUNCTION: KNIGHTRIDER 0x00533590
void CUnk0x00532ff0::Unk0x00533590()
{
    if (m_unk0x34->m_unk0x14) {
        Unk0x00533ba0();
    }
}

// FUNCTION: KNIGHTRIDER 0x005335e0
void CUnk0x00532ff0::Unk0x005335e0()
{
    if (m_unk0x34->m_unk0x14) {
        Unk0x00533c00();
    }
}

// FUNCTION: KNIGHTRIDER 0x00533650
void CUnk0x00532ff0::Unk0x00533650()
{
    if (m_unk0x34->m_unk0x14) {
        Unk0x005339f0();
    }
}

// FUNCTION: KNIGHTRIDER 0x00533000
void CUnk0x00532ff0::Unk0x00533000()
{
    if (m_unk0x38->Unk0x24()) {
        if (!m_unk0x34->m_unk0x2c) {
            Unk0x005339f0();
        }
        else {
            Unk0x00533b60();
        }
    }
    else {
        Unk0x00533ad0();
    }
}

// FUNCTION: KNIGHTRIDER 0x005332f0
void CUnk0x00532ff0::Unk0x005332f0()
{
    if (m_unk0x38->Unk0x24()) {
        if (!m_unk0x34->m_unk0x2c) {
            Unk0x00533dc0();
        }
        else {
            Unk0x005339f0();
        }
    }
    else {
        Unk0x00533ad0();
    }
}

// FUNCTION: KNIGHTRIDER 0x00533340
void CUnk0x00532ff0::Unk0x00533340()
{
    if (m_unk0x38->Unk0x24()) {
        if (!m_unk0x34->m_unk0x2c) {
            Unk0x00534060();
        }
        else {
            Unk0x005339f0();
        }
    }
    else {
        Unk0x00533ad0();
    }
}

// FUNCTION: KNIGHTRIDER 0x005335a0
void CUnk0x00532ff0::Unk0x005335a0()
{
    if (m_unk0x38->Unk0x24()) {
        if (!m_unk0x34->m_unk0x2c) {
            Unk0x00533890();
        }
        else {
            Unk0x00533710();
        }
    }
    else {
        Unk0x00533ad0();
    }
}

// FUNCTION: KNIGHTRIDER 0x005330d0
void CUnk0x00532ff0::Unk0x005330d0()
{
    if (m_unk0x38->Unk0x24()) {
        if (Unk0x005336b0()) {
            Unk0x00533cc0();
        }
        else {
            Unk0x00533d60();
        }
    }
    else {
        Unk0x00533ad0();
    }
}

// FUNCTION: KNIGHTRIDER 0x00533110
void CUnk0x00532ff0::Unk0x00533110()
{
    if (m_unk0x38->Unk0x24()) {
        if (Unk0x005336b0()) {
            Unk0x00533dc0();
        }
        else {
            Unk0x00533d60();
        }
    }
    else {
        Unk0x00533ad0();
    }
}

// FUNCTION: KNIGHTRIDER 0x005335f0
void CUnk0x00532ff0::Unk0x005335f0()
{
    if (m_unk0x38->Unk0x24()) {
        if (Unk0x005336b0()) {
            Unk0x00533cc0();
        }
        else {
            Unk0x005339f0();
        }
    }
    else {
        Unk0x00533ad0();
    }
}

// FUNCTION: KNIGHTRIDER 0x00533390
void CUnk0x00532ff0::Unk0x00533390()
{
    if (Unk0x005336e0()) {
        m_unk0x34->m_unk0x28 = 1;
    }
    if (m_unk0x34->m_unk0x14) {
        Unk0x005340c0();
    }
}

// FUNCTION: KNIGHTRIDER 0x005333d0
void CUnk0x00532ff0::Unk0x005333d0()
{
    if (Unk0x005336e0()) {
        m_unk0x34->m_unk0x28 = 1;
    }
    if (m_unk0x34->m_unk0x14) {
        Unk0x005337b0();
    }
}

// FUNCTION: KNIGHTRIDER 0x00533460
void CUnk0x00532ff0::Unk0x00533460()
{
    if (Unk0x005336e0()) {
        m_unk0x34->m_unk0x28 = 1;
    }
    if (m_unk0x34->m_unk0x14) {
        Unk0x00533fa0();
    }
}

// STUB: KNIGHTRIDER 0x005336b0
bool CUnk0x00532ff0::Unk0x005336b0()
{
    return false;
}

// STUB: KNIGHTRIDER 0x005336e0
bool CUnk0x00532ff0::Unk0x005336e0()
{
    return false;
}

// STUB: KNIGHTRIDER 0x00533710
void CUnk0x00532ff0::Unk0x00533710()
{
}

// STUB: KNIGHTRIDER 0x005337b0
void CUnk0x00532ff0::Unk0x005337b0()
{
}

// STUB: KNIGHTRIDER 0x00533890
void CUnk0x00532ff0::Unk0x00533890()
{
}

// STUB: KNIGHTRIDER 0x00533ad0
void CUnk0x00532ff0::Unk0x00533ad0()
{
}

// STUB: KNIGHTRIDER 0x00533b60
void CUnk0x00532ff0::Unk0x00533b60()
{
}

// STUB: KNIGHTRIDER 0x00533d60
void CUnk0x00532ff0::Unk0x00533d60()
{
}

// STUB: KNIGHTRIDER 0x00533dc0
void CUnk0x00532ff0::Unk0x00533dc0()
{
}

// STUB: KNIGHTRIDER 0x00533fa0
void CUnk0x00532ff0::Unk0x00533fa0()
{
}

// STUB: KNIGHTRIDER 0x00534060
void CUnk0x00532ff0::Unk0x00534060()
{
}

// STUB: KNIGHTRIDER 0x005340c0
void CUnk0x00532ff0::Unk0x005340c0()
{
}

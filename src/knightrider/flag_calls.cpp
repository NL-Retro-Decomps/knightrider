// Methods that call another method of the same object when a flag is set. All names are ours. The methods
// that are called are not matched yet; their empty bodies only carry the addresses.

#include "davi_rc_ptr.h"

class CUnkHeld {
public:
    void AddRef() { m_refs++; }
    void Release();

    int m_unk0x00;
    int m_refs; // 0x04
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

// Declared as in menu_state_changes.cpp. CUnk0x004a6b10::Unk0x004a6b10 gives the object of the pointer at 0x34,
// which the original does not put in place.
class CUnkDatabase {
public:
    void Unk0x005324b0(int p_unk);
    void Unk0x00532480(int p_unk);
    void Unk0x00532810(int p_unk);
};

class CUnk0x004a6b10 {
public:
    int Unk0x004a6b10();

    int m_unk0x00;
};

// The counted pointer at 0x34.
class CUnk0x00532ff0SubPtr {
public:
    CUnk0x00532ff0Sub* operator->() const { return m_object; }

    CUnk0x00532ff0Sub* m_object;
};

// What a menu state keeps.
// What the state has read or has to write: a text of its own and two numbers.
struct CUnkStateData {
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void Unk0x0c(void* p_buffer);

    char m_unk0x04[4];
    char m_unk0x08[4];
    int m_unk0x0c; // 0x0c
    int m_unk0x10; // 0x10

    char* Text() { return m_unk0x08; }
    int First() const { return m_unk0x0c; }
    int Second() const { return m_unk0x10; }
};

// The other half of the class of this state, as menu_state_changes.cpp names it.
class CUnk0x00533850 {
public:
    void Unk0x00533850();
    void Unk0x00533a90();
    void Unk0x00533eb0();
    void Unk0x00534120();
};

class CUnk0x00532ff0Device {
public:
    virtual void V00(); virtual void V01(); virtual void* Unk0x08(); virtual void V03(); virtual void V04();
    virtual bool Unk0x14(void* p_buffer, char* p_data, int p_first, int p_second); virtual void V06(); virtual bool Unk0x1c(char* p_data, int p_first, int p_second);
    virtual bool Unk0x20();
    virtual bool Unk0x24();
    virtual int Unk0x28();
    virtual void V0b();
    virtual bool Unk0x30();

    int m_unk0x04;
    int m_unk0x08;
};

class CUnk0x00532ff0 : public CUnkCallee0x004be8a0 {
public:
    void Unk0x00532ff0();
    void Unk0x005332e0();
    void Unk0x00533330();
    void Unk0x00533380();
    void Unk0x005333c0();
    void Unk0x00533680();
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
    void Unk0x00533070();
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
    void Unk0x00533420();
    void Unk0x00533550();
    void Unk0x00533b60();
    void Unk0x00533d60();
    void Unk0x00533dc0();
    void Unk0x00533fa0();
    void Unk0x00534060();
    void Unk0x005340c0();

    char m_unk0x00[0x14];
    bool m_unk0x14;
    char m_unk0x15[0x13];
    bool m_unk0x28;
    char m_unk0x29[0x3];
    int m_unk0x2c;
    CUnkStateData* m_unk0x30;
    CUnk0x00532ff0SubPtr m_unk0x34;
    CUnk0x00532ff0Device* m_unk0x38;
    void* m_unk0x3c;
    int m_unk0x40;
};

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x00533750
void CUnk0x00532ff0::Unk0x00533750()
{
    Unk0x004be8a0(13, 0);
}

// FUNCTION: KNIGHTRIDER 0x00533770
void CUnk0x00532ff0::Unk0x00533770()
{
    reinterpret_cast<CUnkDatabase*>(m_unk0x34.m_object)->Unk0x005324b0(0x186a3);
    Unk0x004be8a0(7, reinterpret_cast<CUnkHeld*>(reinterpret_cast<CUnk0x004a6b10*>(&m_unk0x34)->Unk0x004a6b10()));
}

// FUNCTION: KNIGHTRIDER 0x00533810
void CUnk0x00532ff0::Unk0x00533810()
{
    Unk0x004be8a0(2, 0);
}

// FUNCTION: KNIGHTRIDER 0x00533830
void CUnk0x00532ff0::Unk0x00533830()
{
    m_unk0x14 = true;
    Unk0x004be8a0(0x2e, 0);
}

// FUNCTION: KNIGHTRIDER 0x005339f0
void CUnk0x00532ff0::Unk0x005339f0()
{
    reinterpret_cast<CUnkDatabase*>(m_unk0x34.m_object)->Unk0x005324b0(0x186a1);
    Unk0x004be8a0(44, reinterpret_cast<CUnkHeld*>(reinterpret_cast<CUnk0x004a6b10*>(&m_unk0x34)->Unk0x004a6b10()));
}

// FUNCTION: KNIGHTRIDER 0x00533a30
void CUnk0x00532ff0::Unk0x00533a30()
{
    Unk0x004be8a0(45, 0);
}

// FUNCTION: KNIGHTRIDER 0x00533a50
void CUnk0x00532ff0::Unk0x00533a50()
{
    reinterpret_cast<CUnkDatabase*>(m_unk0x34.m_object)->Unk0x005324b0(0xc9);
    Unk0x004be8a0(5, reinterpret_cast<CUnkHeld*>(reinterpret_cast<CUnk0x004a6b10*>(&m_unk0x34)->Unk0x004a6b10()));
}

// FUNCTION: KNIGHTRIDER 0x00533ba0
void CUnk0x00532ff0::Unk0x00533ba0()
{
    Unk0x004be8a0(11, 0);
}

// FUNCTION: KNIGHTRIDER 0x00533c00
void CUnk0x00532ff0::Unk0x00533c00()
{
    Unk0x004be8a0(27, 0);
}

// FUNCTION: KNIGHTRIDER 0x00533cc0
void CUnk0x00532ff0::Unk0x00533cc0()
{
    reinterpret_cast<CUnkDatabase*>(m_unk0x34.m_object)->Unk0x005324b0(0x186a2);
    Unk0x004be8a0(20, reinterpret_cast<CUnkHeld*>(reinterpret_cast<CUnk0x004a6b10*>(&m_unk0x34)->Unk0x004a6b10()));
}

// FUNCTION: KNIGHTRIDER 0x00533d00
void CUnk0x00532ff0::Unk0x00533d00()
{
    Unk0x004be8a0(21, 0);
}

// FUNCTION: KNIGHTRIDER 0x00533d20
void CUnk0x00532ff0::Unk0x00533d20()
{
    Unk0x004be8a0(22, 0);
}

// FUNCTION: KNIGHTRIDER 0x00533d40
void CUnk0x00532ff0::Unk0x00533d40()
{
    Unk0x004be8a0(28, 0);
}

// FUNCTION: KNIGHTRIDER 0x00534040
void CUnk0x00532ff0::Unk0x00534040()
{
    Unk0x004be8a0(39, 0);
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

// FUNCTION: KNIGHTRIDER 0x005336b0
bool CUnk0x00532ff0::Unk0x005336b0()
{
    int count = m_unk0x38->Unk0x28();
    return !m_unk0x38->m_unk0x08 && count > m_unk0x40;
}

// FUNCTION: KNIGHTRIDER 0x005336e0
bool CUnk0x00532ff0::Unk0x005336e0()
{
    return m_unk0x28 || m_unk0x38->Unk0x20();
}

// FUNCTION: KNIGHTRIDER 0x00533710
void CUnk0x00532ff0::Unk0x00533710()
{
    reinterpret_cast<CUnkDatabase*>(m_unk0x34.m_object)->Unk0x005324b0(0x325);
    Unk0x004be8a0(12, reinterpret_cast<CUnkHeld*>(reinterpret_cast<CUnk0x004a6b10*>(&m_unk0x34)->Unk0x004a6b10()));
}

// FUNCTION: KNIGHTRIDER 0x005337b0
void CUnk0x00532ff0::Unk0x005337b0()
{
    Unk0x004be8a0(15, 0);
}

// FUNCTION: KNIGHTRIDER 0x00533890
void CUnk0x00532ff0::Unk0x00533890()
{
    m_unk0x28 = false;
    if (m_unk0x38->Unk0x30()) {
        reinterpret_cast<CUnkDatabase*>(m_unk0x34.m_object)->Unk0x00532480(0x323);
        Unk0x004be8a0(14, reinterpret_cast<CUnkHeld*>(reinterpret_cast<CUnk0x004a6b10*>(&m_unk0x34)->Unk0x004a6b10()));
    }
    else {
        reinterpret_cast<CUnk0x00533850*>(this)->Unk0x00533850();
    }
}

// FUNCTION: KNIGHTRIDER 0x00533ad0
void CUnk0x00532ff0::Unk0x00533ad0()
{
    if (!m_unk0x2c) {
        reinterpret_cast<CUnkDatabase*>(m_unk0x34.m_object)->Unk0x00532810(0x186a4);
        Unk0x004be8a0(4, reinterpret_cast<CUnkHeld*>(reinterpret_cast<CUnk0x004a6b10*>(&m_unk0x34)->Unk0x004a6b10()));
    }
    else {
        reinterpret_cast<CUnk0x00533850*>(this)->Unk0x00533a90();
    }
}

// FUNCTION: KNIGHTRIDER 0x00533b60
void CUnk0x00532ff0::Unk0x00533b60()
{
    reinterpret_cast<CUnkDatabase*>(m_unk0x34.m_object)->Unk0x005324b0(0x321);
    Unk0x004be8a0(10, reinterpret_cast<CUnkHeld*>(reinterpret_cast<CUnk0x004a6b10*>(&m_unk0x34)->Unk0x004a6b10()));
}

// FUNCTION: KNIGHTRIDER 0x00533d60
void CUnk0x00532ff0::Unk0x00533d60()
{
    reinterpret_cast<CUnkDatabase*>(m_unk0x34.m_object)->Unk0x005324b0(0xca);
    Unk0x004be8a0(0x17, reinterpret_cast<CUnkHeld*>(reinterpret_cast<CUnk0x004a6b10*>(&m_unk0x34)->Unk0x004a6b10()));
}

// FUNCTION: KNIGHTRIDER 0x00533dc0
void CUnk0x00532ff0::Unk0x00533dc0()
{
    m_unk0x28 = false;
    m_unk0x3c = m_unk0x38->Unk0x08();
    m_unk0x30->Unk0x0c(m_unk0x3c);
    if (m_unk0x38->Unk0x14(m_unk0x3c, m_unk0x30->Text(), m_unk0x30->First(), m_unk0x30->Second())) {
        reinterpret_cast<CUnkDatabase*>(m_unk0x34.m_object)->Unk0x00532480(0x137);
        Unk0x004be8a0(29, reinterpret_cast<CUnkHeld*>(reinterpret_cast<CUnk0x004a6b10*>(&m_unk0x34)->Unk0x004a6b10()));
    }
    else {
        delete m_unk0x3c;
        m_unk0x3c = 0;
        reinterpret_cast<CUnk0x00533850*>(this)->Unk0x00533eb0();
    }
}

// FUNCTION: KNIGHTRIDER 0x00533fa0
void CUnk0x00532ff0::Unk0x00533fa0()
{
    Unk0x004be8a0(0x23, CDaviRCPtr<CUnkHeld>());
}

// FUNCTION: KNIGHTRIDER 0x00534060
void CUnk0x00532ff0::Unk0x00534060()
{
    m_unk0x28 = false;
    if (m_unk0x38->Unk0x1c(m_unk0x30->Text(), m_unk0x30->First(), m_unk0x30->Second())) {
        reinterpret_cast<CUnkDatabase*>(m_unk0x34.m_object)->Unk0x00532480(0x388);
        Unk0x004be8a0(40, reinterpret_cast<CUnkHeld*>(reinterpret_cast<CUnk0x004a6b10*>(&m_unk0x34)->Unk0x004a6b10()));
    }
    else {
        reinterpret_cast<CUnk0x00533850*>(this)->Unk0x00534120();
    }
}

// FUNCTION: KNIGHTRIDER 0x005340c0
void CUnk0x00532ff0::Unk0x005340c0()
{
    Unk0x004be8a0(0x29, CDaviRCPtr<CUnkHeld>());
}

class CUnk0x00533e50 { // name guessed
public:
    void Unk0x00533e50();
};

// FUNCTION: KNIGHTRIDER 0x00533680
void CUnk0x00532ff0::Unk0x00533680()
{
    if (Unk0x005336e0()) {
        m_unk0x34->m_unk0x28 = 1;
    }
    if (m_unk0x34->m_unk0x14) {
        reinterpret_cast<CUnk0x00533e50*>(this)->Unk0x00533e50();
    }
}

// FUNCTION: KNIGHTRIDER 0x00533420
void CUnk0x00532ff0::Unk0x00533420()
{
    if (m_unk0x34->m_unk0x14) {
        if (m_unk0x2c == 1) {
            Unk0x00533830();
        }
        else if (m_unk0x38->Unk0x24()) {
            Unk0x005339f0();
        }
        else {
            Unk0x00533ad0();
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x00533550
void CUnk0x00532ff0::Unk0x00533550()
{
    if (m_unk0x34->m_unk0x14) {
        if (m_unk0x2c == 1) {
            Unk0x00533830();
        }
        else if (m_unk0x38->Unk0x24()) {
            Unk0x00533b60();
        }
        else {
            Unk0x00533ad0();
        }
    }
}

struct CUnkStateDevice {
    virtual void V00();
    virtual void V01();
    virtual void* Unk0x08();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual bool Unk0x24();
};

struct CUnkStateOwner {
    char m_unk0x00[0x38];
    CUnkStateDevice* m_device; // 0x38
    char m_unk0x3c[0x44 - 0x3c];
    bool m_busy; // 0x44
    char m_unk0x45[3];
    bool* m_started; // 0x48
};

// FUNCTION: KNIGHTRIDER 0x00533070
void CUnk0x00532ff0::Unk0x00533070()
{
    CUnkStateOwner* owner = reinterpret_cast<CUnkStateOwner*>(this);
    if (!*owner->m_started && (!owner->m_device->Unk0x24() || !owner->m_busy)) {
        Unk0x00533830();
    }
    else {
        *owner->m_started = true;
        Unk0x00533810();
    }
}

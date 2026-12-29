// Methods of a menu state that ask the database for something and go to another state. All names are ours.
// A STUB is not written yet.

#include "davi_rc_ptr.h"

#pragma auto_inline(off)

class CUnkHeld {
public:
    void AddRef() { m_count++; }
    void Release();

    virtual void V00();
    int m_count;
};

class CUnkCallee0x004be8a0 {
public:
    void Unk0x004be8a0(int p_unk, CDaviRCPtr<CUnkHeld> p_held);
};

class CUnkDatabase {
public:
    void Unk0x005324b0(int p_unk);
    void Unk0x00532810(int p_unk);
};

// Declared as in trivial_methods.cpp.
class CUnk0x004a6b10 {
public:
    int Unk0x004a6b10();

    int m_unk0x00;
};

class CUnk0x00533850 : public CUnkCallee0x004be8a0 {
public:
    void Unk0x00533850();
    void Unk0x005338e0();
    void Unk0x00533a90();
    void Unk0x00533b20();
    void Unk0x00533bc0();
    void Unk0x00533c40();
    void Unk0x00533c80();
    void Unk0x00533e70();
    void Unk0x00533eb0();
    void Unk0x00533fc0();
    void Unk0x00534000();
    void Unk0x005340e0();
    void Unk0x00534120();

    char m_unk0x00[0x34];
    CUnk0x004a6b10 m_unk0x34;
};


// The slots of the database that are called here.
struct CUnkDatabaseSlots {
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V0a();
    virtual void V0b();
    virtual void V0c();
    virtual void V0d();
    virtual void V0e();
    virtual void V0f();
    virtual float Unk0x40();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void Unk0x50(int p_unk);
    virtual void V15();
    virtual void V16();
    virtual void Unk0x5c();
};

extern const float g_unk0x00613b5c;

struct CUnkDatabaseFade {
    void Set(float p_value)
    {
        m_value = p_value;
        m_from = g_unk0x00613b5c;
        m_speed = 1.0f;
        m_running = true;
    }

    float m_value;
    float m_from;
    float m_speed;
    bool m_running;
};

// FUNCTION: KNIGHTRIDER 0x005324b0
void CUnkDatabase::Unk0x005324b0(int p_unk)
{
    reinterpret_cast<CUnkDatabaseSlots*>(this)->Unk0x5c();
    CUnkDatabaseFade* fade = reinterpret_cast<CUnkDatabaseFade*>(reinterpret_cast<char*>(this) + 0x38);
    fade->Set(0.01f);
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(4, 0);
    reinterpret_cast<CUnkDatabaseSlots*>(this)->Unk0x50(p_unk);
}

// FUNCTION: KNIGHTRIDER 0x00532810
void CUnkDatabase::Unk0x00532810(int p_unk)
{
    reinterpret_cast<CUnkDatabaseSlots*>(this)->Unk0x5c();
    CUnkDatabaseFade* fade = reinterpret_cast<CUnkDatabaseFade*>(reinterpret_cast<char*>(this) + 0x38);
    fade->Set(reinterpret_cast<CUnkDatabaseSlots*>(this)->Unk0x40());
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(4, 0);
    reinterpret_cast<CUnkDatabaseSlots*>(this)->Unk0x50(p_unk);
}

// FUNCTION: KNIGHTRIDER 0x00533850
void CUnk0x00533850::Unk0x00533850()
{
    reinterpret_cast<CUnkDatabase*>(m_unk0x34.m_unk0x00)->Unk0x005324b0(0x327);
    Unk0x004be8a0(16, reinterpret_cast<CUnkHeld*>(m_unk0x34.Unk0x004a6b10()));
}

// FUNCTION: KNIGHTRIDER 0x005338e0
void CUnk0x00533850::Unk0x005338e0()
{
    reinterpret_cast<CUnkDatabase*>(m_unk0x34.m_unk0x00)->Unk0x00532810(0x326);
    Unk0x004be8a0(17, reinterpret_cast<CUnkHeld*>(m_unk0x34.Unk0x004a6b10()));
}

// FUNCTION: KNIGHTRIDER 0x00533a90
void CUnk0x00533850::Unk0x00533a90()
{
    reinterpret_cast<CUnkDatabase*>(m_unk0x34.m_unk0x00)->Unk0x005324b0(0x193);
    Unk0x004be8a0(3, reinterpret_cast<CUnkHeld*>(m_unk0x34.Unk0x004a6b10()));
}

// FUNCTION: KNIGHTRIDER 0x00533b20
void CUnk0x00533850::Unk0x00533b20()
{
    reinterpret_cast<CUnkDatabase*>(m_unk0x34.m_unk0x00)->Unk0x005324b0(0x192);
    Unk0x004be8a0(9, reinterpret_cast<CUnkHeld*>(m_unk0x34.Unk0x004a6b10()));
}

// FUNCTION: KNIGHTRIDER 0x00533bc0
void CUnk0x00533850::Unk0x00533bc0()
{
    reinterpret_cast<CUnkDatabase*>(m_unk0x34.m_unk0x00)->Unk0x005324b0(0x138);
    Unk0x004be8a0(26, reinterpret_cast<CUnkHeld*>(m_unk0x34.Unk0x004a6b10()));
}

// FUNCTION: KNIGHTRIDER 0x00533c40
void CUnk0x00533850::Unk0x00533c40()
{
    reinterpret_cast<CUnkDatabase*>(m_unk0x34.m_unk0x00)->Unk0x005324b0(0x191);
    Unk0x004be8a0(19, reinterpret_cast<CUnkHeld*>(m_unk0x34.Unk0x004a6b10()));
}

// FUNCTION: KNIGHTRIDER 0x00533c80
void CUnk0x00533850::Unk0x00533c80()
{
    reinterpret_cast<CUnkDatabase*>(m_unk0x34.m_unk0x00)->Unk0x00532810(0x191);
    Unk0x004be8a0(18, reinterpret_cast<CUnkHeld*>(m_unk0x34.Unk0x004a6b10()));
}

// FUNCTION: KNIGHTRIDER 0x00533e70
void CUnk0x00533850::Unk0x00533e70()
{
    reinterpret_cast<CUnkDatabase*>(m_unk0x34.m_unk0x00)->Unk0x00532810(0x139);
    Unk0x004be8a0(31, reinterpret_cast<CUnkHeld*>(m_unk0x34.Unk0x004a6b10()));
}

// FUNCTION: KNIGHTRIDER 0x00533eb0
void CUnk0x00533850::Unk0x00533eb0()
{
    reinterpret_cast<CUnkDatabase*>(m_unk0x34.m_unk0x00)->Unk0x005324b0(0x135);
    Unk0x004be8a0(32, reinterpret_cast<CUnkHeld*>(m_unk0x34.Unk0x004a6b10()));
}

// FUNCTION: KNIGHTRIDER 0x00533fc0
void CUnk0x00533850::Unk0x00533fc0()
{
    reinterpret_cast<CUnkDatabase*>(m_unk0x34.m_unk0x00)->Unk0x00532810(0x198);
    Unk0x004be8a0(36, reinterpret_cast<CUnkHeld*>(m_unk0x34.Unk0x004a6b10()));
}

// FUNCTION: KNIGHTRIDER 0x00534000
void CUnk0x00533850::Unk0x00534000()
{
    reinterpret_cast<CUnkDatabase*>(m_unk0x34.m_unk0x00)->Unk0x005324b0(0x196);
    Unk0x004be8a0(37, reinterpret_cast<CUnkHeld*>(m_unk0x34.Unk0x004a6b10()));
}

// FUNCTION: KNIGHTRIDER 0x005340e0
void CUnk0x00533850::Unk0x005340e0()
{
    reinterpret_cast<CUnkDatabase*>(m_unk0x34.m_unk0x00)->Unk0x00532810(0x389);
    Unk0x004be8a0(42, reinterpret_cast<CUnkHeld*>(m_unk0x34.Unk0x004a6b10()));
}

// FUNCTION: KNIGHTRIDER 0x00534120
void CUnk0x00533850::Unk0x00534120()
{
    reinterpret_cast<CUnkDatabase*>(m_unk0x34.m_unk0x00)->Unk0x005324b0(0x38a);
    Unk0x004be8a0(43, reinterpret_cast<CUnkHeld*>(m_unk0x34.Unk0x004a6b10()));
}

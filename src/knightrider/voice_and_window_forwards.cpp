// Two forwards. The names are ours.

#include "davi_rc_ptr.h"

#pragma auto_inline(off)

class CUnkSoundUser {
public:
    void Unk0x004d5b00(int p_value);

    char m_unk0x00[0x20];
};

class CUnk0x004d6360 {
public:
    void Unk0x004d6360(int p_value);

    CUnkSoundUser* m_items; // 0x00
    int m_count;            // 0x04
    char m_unk0x08[0x2c];
    int m_unk0x34;
    bool m_unk0x38;
};

// FUNCTION: KNIGHTRIDER 0x004d6360
void CUnk0x004d6360::Unk0x004d6360(int p_value)
{
    if (m_unk0x34 && !m_unk0x38) {
        for (int i = 0; i < m_count; i++) {
            m_items[i].Unk0x004d5b00(p_value);
        }
    }
}

class CUnkHeld {
public:
    void AddRef() { m_refs++; }
    void Release();

    int m_unk0x00;
    int m_refs; // 0x04
};

class CUnkCallee0x004be8a0 {
public:
    void Unk0x004be8a0(int p_unk, CDaviRCPtr<CUnkHeld> p_held);
};

class CUnkWindowOwner0x0051d660 {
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
    virtual CUnkHeld* Unk0x40();

    void Unk0x0051d660(int p_unused);
};

// FUNCTION: KNIGHTRIDER 0x0051d660
void CUnkWindowOwner0x0051d660::Unk0x0051d660(int p_unused)
{
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(3, Unk0x40());
}

// Small functions of one shape each: setters, forwards and the like. Which class a function belongs to is not
// known, so every one has a class of its own. All names are ours. A STUB is not written yet.

#include "davi_string.h"

#pragma auto_inline(off)

class CUnkTable0x24_250 {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void Unk0x24(int p_unk);
};

class CUnkTable0x50_250 {
public:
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
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void Unk0x50(int p_unk);
};

class CUnkTable0x14_250 {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void Unk0x14(int p_unk);
};

class CUnkTable0x8_250 {
public:
    virtual void V00();
    virtual void V01();
    virtual void Unk0x8(int p_unk);
};

class CUnkCallee0x004397e0 {
public:
    void Unk0x004397e0();
};

class CUnkCallee0x004583d0 {
public:
    void Unk0x004583d0(int p_unk);
};

class CUnkCallee0x004a4630 {
public:
    void Unk0x004a4630();
};

class CUnkCallee0x004d7860 {
public:
    void Unk0x004d7860(int p_unk);
};

class CUnkCallee0x004f2a90 {
public:
    void Unk0x004f2a90(int p_unk);
};

class CUnkCallee0x004ffad0 {
public:
    void Unk0x004ffad0(int p_unk);
};

class CUnkCallee0x0050b470 {
public:
    void Unk0x0050b470(int p_unk);
};

class CUnkCallee0x0053b9a0 {
public:
    bool Unk0x0053b9a0(int p_unk);
};

class CUnkControlsForm {
public:
    void Unk0x0054f9c0(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x004397e0
void CUnkCallee0x004397e0::Unk0x004397e0()
{
    *(unsigned char*)((char*)this + 4) = 1;
    *(unsigned char*)((char*)this + 0x34) = 1;
}

// STUB: KNIGHTRIDER 0x004583d0
void CUnkCallee0x004583d0::Unk0x004583d0(int p_unk)
{
}

// STUB: KNIGHTRIDER 0x004a4630
void CUnkCallee0x004a4630::Unk0x004a4630()
{
}

// STUB: KNIGHTRIDER 0x004f2a90
void CUnkCallee0x004f2a90::Unk0x004f2a90(int p_unk)
{
}

// STUB: KNIGHTRIDER 0x004ffad0
void CUnkCallee0x004ffad0::Unk0x004ffad0(int p_unk)
{
}

// FUNCTION: KNIGHTRIDER 0x0050b470
void CUnkCallee0x0050b470::Unk0x0050b470(int p_unk)
{
    float value = *reinterpret_cast<float*>(&p_unk); // the callers pass the bits on
    *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x260) = value;
    if (value >= 1.0f) {
        *reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x264) = true;
        *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x260) = 1.0f;
    }
}

class CUnkFormSlider {
public:
    const char* Unk0x0053b940(int p_sound); // menu_sound_plays.cpp
};

class CUnkMenuSounds {
public:
    bool Unk0x0053b7a0(const DaviString& p_name); // menu_sound_plays.cpp
};

// Plays the sound with the name that belongs to the number.
// FUNCTION: KNIGHTRIDER 0x0053b9a0
bool CUnkCallee0x0053b9a0::Unk0x0053b9a0(int p_unk)
{
    return reinterpret_cast<CUnkMenuSounds*>(this)->Unk0x0053b7a0(
        reinterpret_cast<CUnkFormSlider*>(this)->Unk0x0053b940(p_unk));
}

class CUnk0x00403f00 {
public:
    int Unk0x00403f00();
};

// FUNCTION: KNIGHTRIDER 0x00403f00
int CUnk0x00403f00::Unk0x00403f00()
{
    return 9;
}

class CUnk0x00403f50 {
public:
    int Unk0x00403f50();
};

// FUNCTION: KNIGHTRIDER 0x00403f50
int CUnk0x00403f50::Unk0x00403f50()
{
    return 0xb;
}

class CUnk0x0040ad80 {
public:
    void Unk0x0040ad80();

    char m_unk0x00[0x50];
    char m_unk0x50;
};

// FUNCTION: KNIGHTRIDER 0x0040ad80
void CUnk0x0040ad80::Unk0x0040ad80()
{
    m_unk0x50 = 1;
}

class CUnk0x0040ad90 {
public:
    void Unk0x0040ad90();

    char m_unk0x00[0x50];
    char m_unk0x50;
};

// FUNCTION: KNIGHTRIDER 0x0040ad90
void CUnk0x0040ad90::Unk0x0040ad90()
{
    m_unk0x50 = 0;
}

class CUnk0x0041fd00 {
public:
    int Unk0x0041fd00();
};

// FUNCTION: KNIGHTRIDER 0x0041fd00
int CUnk0x0041fd00::Unk0x0041fd00()
{
    return 2;
}

class CUnk0x004288a0 {
public:
    int Unk0x004288a0();
};

// FUNCTION: KNIGHTRIDER 0x004288a0
int CUnk0x004288a0::Unk0x004288a0()
{
    return 0x1f4;
}

class CUnk0x004305f0 {
public:
    void Unk0x004305f0();

    char m_unk0x00[0x45d];
    char m_unk0x45d;
};

// FUNCTION: KNIGHTRIDER 0x004305f0
void CUnk0x004305f0::Unk0x004305f0()
{
    m_unk0x45d = 0;
}

class CUnk0x004397f0 {
public:
    void Unk0x004397f0();

    char m_unk0x00[0x5];
    char m_unk0x05;
};

// FUNCTION: KNIGHTRIDER 0x004397f0
void CUnk0x004397f0::Unk0x004397f0()
{
    m_unk0x05 = 0;
}

class CUnk0x00439800 {
public:
    void Unk0x00439800();

    char m_unk0x00[0x4];
    char m_unk0x04;
};

// FUNCTION: KNIGHTRIDER 0x00439800
void CUnk0x00439800::Unk0x00439800()
{
    m_unk0x04 = 0;
}

class CUnk0x0043a2c0 {
public:
    void Unk0x0043a2c0();

    char m_unk0x00[0x598];
    CUnkCallee0x004397e0 m_unk0x598;
};

// FUNCTION: KNIGHTRIDER 0x0043a2c0
void CUnk0x0043a2c0::Unk0x0043a2c0()
{
    m_unk0x598.Unk0x004397e0();
}

class CUnk0x0043af20 {
public:
    void Unk0x0043af20();

    char m_unk0x00[0xc8];
    char m_unk0xc8;
};

// FUNCTION: KNIGHTRIDER 0x0043af20
void CUnk0x0043af20::Unk0x0043af20()
{
    m_unk0xc8 = 1;
}

class CUnk0x0048a140 {
public:
    int Unk0x0048a140();
};

// FUNCTION: KNIGHTRIDER 0x0048a140
int CUnk0x0048a140::Unk0x0048a140()
{
    return 0xa;
}

class CUnk0x004bcf10 : public CUnkTable0x8_250 {
public:
    void Unk0x004bcf10(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x004bcf10
void CUnk0x004bcf10::Unk0x004bcf10(int p_unk)
{
    Unk0x8(p_unk);
}

// Makes an object by the slot 0x14 of its table and gives it.
class CUnk0x004bdeb0 {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void* Unk0x14(int p_unk);
    void* Unk0x004bdeb0(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x004bdeb0
void* CUnk0x004bdeb0::Unk0x004bdeb0(int p_unk)
{
    return Unk0x14(p_unk);
}

class CUnk0x004c9ab0 {
public:
    void Unk0x004c9ab0(const int& p_value);

    char m_unk0x00[0xc];
    int m_unk0x0c;
};

// FUNCTION: KNIGHTRIDER 0x004c9ab0
void CUnk0x004c9ab0::Unk0x004c9ab0(const int& p_value)
{
    m_unk0x0c = p_value;
}

class CUnk0x004c9d50 {
public:
    void Unk0x004c9d50(const int& p_value);

    char m_unk0x00[0x8];
    int m_unk0x08;
};

// FUNCTION: KNIGHTRIDER 0x004c9d50
void CUnk0x004c9d50::Unk0x004c9d50(const int& p_value)
{
    m_unk0x08 = p_value;
}

class CUnk0x004ca630 {
public:
    void Unk0x004ca630(const int& p_value);

    char m_unk0x00[0x18];
    int m_unk0x18;
};

// FUNCTION: KNIGHTRIDER 0x004ca630
void CUnk0x004ca630::Unk0x004ca630(const int& p_value)
{
    m_unk0x18 = p_value;
}

class CUnk0x004cafe0 {
public:
    void Unk0x004cafe0(const int& p_value);

    char m_unk0x00[0x14];
    int m_unk0x14;
};

// FUNCTION: KNIGHTRIDER 0x004cafe0
void CUnk0x004cafe0::Unk0x004cafe0(const int& p_value)
{
    m_unk0x14 = p_value;
}

class CUnk0x004d0970 {
public:
    void Unk0x004d0970(int p_unk);

    char m_unk0x00[0x14];
    CUnkCallee0x004583d0* m_unk0x14;
};

// FUNCTION: KNIGHTRIDER 0x004d0970
void CUnk0x004d0970::Unk0x004d0970(int p_unk)
{
    m_unk0x14->Unk0x004583d0(p_unk);
}

class CUnk0x004d1ae0 {
public:
    void Unk0x004d1ae0();

    char m_unk0x00[0xc];
    char m_unk0x0c;
};

// FUNCTION: KNIGHTRIDER 0x004d1ae0
void CUnk0x004d1ae0::Unk0x004d1ae0()
{
    m_unk0x0c = 0;
}

class CUnk0x004d7400 {
public:
    void Unk0x004d7400(int p_unk);

    char m_unk0x00[0x268];
    CUnkCallee0x004d7860 m_unk0x268;
};

// FUNCTION: KNIGHTRIDER 0x004d7400
void CUnk0x004d7400::Unk0x004d7400(int p_unk)
{
    m_unk0x268.Unk0x004d7860(p_unk);
}

class CUnk0x004e9ce0 {
public:
    void Unk0x004e9ce0();

    char m_unk0x00[0xe3];
    char m_unk0xe3;
};

// FUNCTION: KNIGHTRIDER 0x004e9ce0
void CUnk0x004e9ce0::Unk0x004e9ce0()
{
    m_unk0xe3 = 0;
}

class CUnk0x004f2a50 {
public:
    int Unk0x004f2a50();
};

// FUNCTION: KNIGHTRIDER 0x004f2a50
int CUnk0x004f2a50::Unk0x004f2a50()
{
    return 7;
}

class CUnk0x004f7ad0 {
public:
    void Unk0x004f7ad0(int p_unk);

    char m_unk0x00[0x44];
    CUnkCallee0x004f2a90* m_unk0x44;
};

// FUNCTION: KNIGHTRIDER 0x004f7ad0
void CUnk0x004f7ad0::Unk0x004f7ad0(int p_unk)
{
    m_unk0x44->Unk0x004f2a90(p_unk);
}

class CUnk0x00509940 {
public:
    void Unk0x00509940();

    char m_unk0x00[0x3ac];
    char m_unk0x3ac;
};

// FUNCTION: KNIGHTRIDER 0x00509940
void CUnk0x00509940::Unk0x00509940()
{
    m_unk0x3ac = 1;
}

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4;

struct CUnk0x0050a630Global {
    char m_unk0x00[0x38];
    bool m_unk0x38;
};

class CUnk0x0050a630Target {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void Unk0x10(int p_unk);
};

class CUnk0x0050a630 {
public:
    void Unk0x0050a630(int p_unk);

    char m_unk0x00[0x274];
    CUnkTable0x8_250* m_unk0x274;
    CUnk0x0050a630Target* m_unk0x278;
    char m_unk0x27c[0x9a];
    bool m_unk0x316;
};

// FUNCTION: KNIGHTRIDER 0x0050a630 // name guessed
void CUnk0x0050a630::Unk0x0050a630(int p_unk)
{
    if (m_unk0x316) {
        if (reinterpret_cast<CUnk0x0050a630Global*>(g_unk0x0065b5f4)->m_unk0x38) {
            m_unk0x278->Unk0x10(p_unk);
        }
        m_unk0x274->Unk0x8(p_unk);
    }
}

class CUnk0x0050a740 {
public:
    void Unk0x0050a740(int p_unk);

    char m_unk0x00[0x274];
    CUnkCallee0x0050b470* m_unk0x274;
};

// FUNCTION: KNIGHTRIDER 0x0050a740
void CUnk0x0050a740::Unk0x0050a740(int p_unk)
{
    m_unk0x274->Unk0x0050b470(p_unk);
}

class CUnk0x0050af10 {
public:
    void Unk0x0050af10(int p_unk);

    char m_unk0x00[0xd0];
    CUnkCallee0x004ffad0* m_unk0xd0;
};

// FUNCTION: KNIGHTRIDER 0x0050af10
void CUnk0x0050af10::Unk0x0050af10(int p_unk)
{
    m_unk0xd0->Unk0x004ffad0(p_unk);
}

class CUnk0x0050e060 : public CUnkTable0x50_250 {
public:
    void Unk0x0050e060(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0050e060
void CUnk0x0050e060::Unk0x0050e060(int p_unk)
{
    Unk0x50(p_unk);
}

class CUnk0x00527ff0 : public CUnkTable0x24_250 {
public:
    void Unk0x00527ff0(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x00527ff0
void CUnk0x00527ff0::Unk0x00527ff0(int p_unk)
{
    Unk0x24(p_unk);
}

class CUnk0x0052d740 {
public:
    void Unk0x0052d740();

    char m_unk0x00[0xd0];
    char m_unk0xd0;
};

// FUNCTION: KNIGHTRIDER 0x0052d740
void CUnk0x0052d740::Unk0x0052d740()
{
    m_unk0xd0 = 1;
}

class CUnk0x00530950 {
public:
    void Unk0x00530950(const int& p_value);

    char m_unk0x00[0x14];
    int m_unk0x14;
};

// FUNCTION: KNIGHTRIDER 0x00530950
void CUnk0x00530950::Unk0x00530950(const int& p_value)
{
    if (p_value != m_unk0x14) {
        m_unk0x14 = p_value;
    }
}

class CUnk0x00530970 {
public:
    void Unk0x00530970(const int& p_value);

    char m_unk0x00[0x1c];
    int m_unk0x1c;
};

// FUNCTION: KNIGHTRIDER 0x00530970
void CUnk0x00530970::Unk0x00530970(const int& p_value)
{
    if (p_value != m_unk0x1c) {
        m_unk0x1c = p_value;
    }
}

class CUnk0x00530990 {
public:
    void Unk0x00530990(const int& p_value);

    char m_unk0x00[0x20];
    int m_unk0x20;
};

// FUNCTION: KNIGHTRIDER 0x00530990
void CUnk0x00530990::Unk0x00530990(const int& p_value)
{
    if (p_value != m_unk0x20) {
        m_unk0x20 = p_value;
    }
}

class CUnk0x005309b0 {
public:
    void Unk0x005309b0(const int& p_value);

    char m_unk0x00[0x24];
    int m_unk0x24;
};

// FUNCTION: KNIGHTRIDER 0x005309b0
void CUnk0x005309b0::Unk0x005309b0(const int& p_value)
{
    if (p_value != m_unk0x24) {
        m_unk0x24 = p_value;
    }
}

class CUnk0x005309d0 {
public:
    void Unk0x005309d0(const int& p_value);

    char m_unk0x00[0x28];
    int m_unk0x28;
};

// FUNCTION: KNIGHTRIDER 0x005309d0
void CUnk0x005309d0::Unk0x005309d0(const int& p_value)
{
    if (p_value != m_unk0x28) {
        m_unk0x28 = p_value;
    }
}

class CUnk0x005309f0 {
public:
    void Unk0x005309f0(const int& p_value);

    char m_unk0x00[0x2c];
    int m_unk0x2c;
};

// FUNCTION: KNIGHTRIDER 0x005309f0
void CUnk0x005309f0::Unk0x005309f0(const int& p_value)
{
    if (p_value != m_unk0x2c) {
        m_unk0x2c = p_value;
    }
}

class CUnk0x00530a10 {
public:
    void Unk0x00530a10(const int& p_value);

    char m_unk0x00[0x30];
    int m_unk0x30;
};

// FUNCTION: KNIGHTRIDER 0x00530a10
void CUnk0x00530a10::Unk0x00530a10(const int& p_value)
{
    if (p_value != m_unk0x30) {
        m_unk0x30 = p_value;
    }
}

class CUnk0x00530f70 {
public:
    void Unk0x00530f70(const short& p_value);

    char m_unk0x00[0x8];
    short m_unk0x08;
};

// FUNCTION: KNIGHTRIDER 0x00530f70
void CUnk0x00530f70::Unk0x00530f70(const short& p_value)
{
    if (p_value != m_unk0x08) {
        m_unk0x08 = p_value;
    }
}

class CUnk0x00530f90 {
public:
    void Unk0x00530f90(const short& p_value);

    char m_unk0x00[0x10];
    short m_unk0x10;
};

// FUNCTION: KNIGHTRIDER 0x00530f90
void CUnk0x00530f90::Unk0x00530f90(const short& p_value)
{
    if (p_value != m_unk0x10) {
        m_unk0x10 = p_value;
    }
}

class CUnk0x00530fb0 {
public:
    void Unk0x00530fb0(const short& p_value);

    char m_unk0x00[0x18];
    short m_unk0x18;
};

// FUNCTION: KNIGHTRIDER 0x00530fb0
void CUnk0x00530fb0::Unk0x00530fb0(const short& p_value)
{
    if (p_value != m_unk0x18) {
        m_unk0x18 = p_value;
    }
}

class CUnk0x00530fd0 {
public:
    void Unk0x00530fd0(const short& p_value);

    char m_unk0x00[0x20];
    short m_unk0x20;
};

// FUNCTION: KNIGHTRIDER 0x00530fd0
void CUnk0x00530fd0::Unk0x00530fd0(const short& p_value)
{
    if (p_value != m_unk0x20) {
        m_unk0x20 = p_value;
    }
}

class CUnk0x00530ff0 {
public:
    void Unk0x00530ff0(const short& p_value);

    char m_unk0x00[0x28];
    short m_unk0x28;
};

// FUNCTION: KNIGHTRIDER 0x00530ff0
void CUnk0x00530ff0::Unk0x00530ff0(const short& p_value)
{
    if (p_value != m_unk0x28) {
        m_unk0x28 = p_value;
    }
}

class CUnk0x00531010 {
public:
    void Unk0x00531010(const short& p_value);

    char m_unk0x00[0x30];
    short m_unk0x30;
};

// FUNCTION: KNIGHTRIDER 0x00531010
void CUnk0x00531010::Unk0x00531010(const short& p_value)
{
    if (p_value != m_unk0x30) {
        m_unk0x30 = p_value;
    }
}

class CUnk0x00531030 {
public:
    void Unk0x00531030(const int& p_value);

    char m_unk0x00[0x34];
    int m_unk0x34;
};

// FUNCTION: KNIGHTRIDER 0x00531030
void CUnk0x00531030::Unk0x00531030(const int& p_value)
{
    if (p_value != m_unk0x34) {
        m_unk0x34 = p_value;
    }
}

class CUnk0x00531050 {
public:
    void Unk0x00531050(const short& p_value);

    char m_unk0x00[0x38];
    short m_unk0x38;
};

// FUNCTION: KNIGHTRIDER 0x00531050
void CUnk0x00531050::Unk0x00531050(const short& p_value)
{
    if (p_value != m_unk0x38) {
        m_unk0x38 = p_value;
    }
}

class CUnk0x00531070 {
public:
    void Unk0x00531070(const int& p_value);

    char m_unk0x00[0x3c];
    int m_unk0x3c;
};

// FUNCTION: KNIGHTRIDER 0x00531070
void CUnk0x00531070::Unk0x00531070(const int& p_value)
{
    if (p_value != m_unk0x3c) {
        m_unk0x3c = p_value;
    }
}

class CUnk0x00531090 {
public:
    void Unk0x00531090(const short& p_value);

    char m_unk0x00[0x40];
    short m_unk0x40;
};

// FUNCTION: KNIGHTRIDER 0x00531090
void CUnk0x00531090::Unk0x00531090(const short& p_value)
{
    if (p_value != m_unk0x40) {
        m_unk0x40 = p_value;
    }
}

class CUnk0x005310b0 {
public:
    void Unk0x005310b0(const int& p_value);

    char m_unk0x00[0x44];
    int m_unk0x44;
};

// FUNCTION: KNIGHTRIDER 0x005310b0
void CUnk0x005310b0::Unk0x005310b0(const int& p_value)
{
    if (p_value != m_unk0x44) {
        m_unk0x44 = p_value;
    }
}

class CUnk0x005310d0 {
public:
    void Unk0x005310d0(const short& p_value);

    char m_unk0x00[0x48];
    short m_unk0x48;
};

// FUNCTION: KNIGHTRIDER 0x005310d0
void CUnk0x005310d0::Unk0x005310d0(const short& p_value)
{
    if (p_value != m_unk0x48) {
        m_unk0x48 = p_value;
    }
}

class CUnk0x005310f0 {
public:
    void Unk0x005310f0(const int& p_value);

    char m_unk0x00[0x4c];
    int m_unk0x4c;
};

// FUNCTION: KNIGHTRIDER 0x005310f0
void CUnk0x005310f0::Unk0x005310f0(const int& p_value)
{
    if (p_value != m_unk0x4c) {
        m_unk0x4c = p_value;
    }
}

class CUnk0x00531110 {
public:
    void Unk0x00531110(const short& p_value);

    char m_unk0x00[0x50];
    short m_unk0x50;
};

// FUNCTION: KNIGHTRIDER 0x00531110
void CUnk0x00531110::Unk0x00531110(const short& p_value)
{
    if (p_value != m_unk0x50) {
        m_unk0x50 = p_value;
    }
}

class CUnk0x00531130 {
public:
    void Unk0x00531130(const int& p_value);

    char m_unk0x00[0x54];
    int m_unk0x54;
};

// FUNCTION: KNIGHTRIDER 0x00531130
void CUnk0x00531130::Unk0x00531130(const int& p_value)
{
    if (p_value != m_unk0x54) {
        m_unk0x54 = p_value;
    }
}

class CUnk0x00531150 {
public:
    void Unk0x00531150(const short& p_value);

    char m_unk0x00[0x58];
    short m_unk0x58;
};

// FUNCTION: KNIGHTRIDER 0x00531150
void CUnk0x00531150::Unk0x00531150(const short& p_value)
{
    if (p_value != m_unk0x58) {
        m_unk0x58 = p_value;
    }
}

class CUnk0x00531170 {
public:
    void Unk0x00531170(const int& p_value);

    char m_unk0x00[0x5c];
    int m_unk0x5c;
};

// FUNCTION: KNIGHTRIDER 0x00531170
void CUnk0x00531170::Unk0x00531170(const int& p_value)
{
    if (p_value != m_unk0x5c) {
        m_unk0x5c = p_value;
    }
}

class CUnk0x00531190 {
public:
    void Unk0x00531190(const short& p_value);

    char m_unk0x00[0x60];
    short m_unk0x60;
};

// FUNCTION: KNIGHTRIDER 0x00531190
void CUnk0x00531190::Unk0x00531190(const short& p_value)
{
    if (p_value != m_unk0x60) {
        m_unk0x60 = p_value;
    }
}

class CUnk0x005311b0 {
public:
    void Unk0x005311b0(const int& p_value);

    char m_unk0x00[0x64];
    int m_unk0x64;
};

// FUNCTION: KNIGHTRIDER 0x005311b0
void CUnk0x005311b0::Unk0x005311b0(const int& p_value)
{
    if (p_value != m_unk0x64) {
        m_unk0x64 = p_value;
    }
}

class CUnk0x005311d0 {
public:
    void Unk0x005311d0(const short& p_value);

    char m_unk0x00[0x68];
    short m_unk0x68;
};

// FUNCTION: KNIGHTRIDER 0x005311d0
void CUnk0x005311d0::Unk0x005311d0(const short& p_value)
{
    if (p_value != m_unk0x68) {
        m_unk0x68 = p_value;
    }
}

class CUnk0x005311f0 {
public:
    void Unk0x005311f0(const int& p_value);

    char m_unk0x00[0x6c];
    int m_unk0x6c;
};

// FUNCTION: KNIGHTRIDER 0x005311f0
void CUnk0x005311f0::Unk0x005311f0(const int& p_value)
{
    if (p_value != m_unk0x6c) {
        m_unk0x6c = p_value;
    }
}

class CUnk0x00531210 {
public:
    void Unk0x00531210(const short& p_value);

    char m_unk0x00[0x70];
    short m_unk0x70;
};

// FUNCTION: KNIGHTRIDER 0x00531210
void CUnk0x00531210::Unk0x00531210(const short& p_value)
{
    if (p_value != m_unk0x70) {
        m_unk0x70 = p_value;
    }
}

class CUnk0x00531230 {
public:
    void Unk0x00531230(const int& p_value);

    char m_unk0x00[0x74];
    int m_unk0x74;
};

// FUNCTION: KNIGHTRIDER 0x00531230
void CUnk0x00531230::Unk0x00531230(const int& p_value)
{
    if (p_value != m_unk0x74) {
        m_unk0x74 = p_value;
    }
}

class CUnk0x00531250 {
public:
    void Unk0x00531250(const short& p_value);

    char m_unk0x00[0x78];
    short m_unk0x78;
};

// FUNCTION: KNIGHTRIDER 0x00531250
void CUnk0x00531250::Unk0x00531250(const short& p_value)
{
    if (p_value != m_unk0x78) {
        m_unk0x78 = p_value;
    }
}

class CUnk0x00531270 {
public:
    void Unk0x00531270(const int& p_value);

    char m_unk0x00[0x7c];
    int m_unk0x7c;
};

// FUNCTION: KNIGHTRIDER 0x00531270
void CUnk0x00531270::Unk0x00531270(const int& p_value)
{
    if (p_value != m_unk0x7c) {
        m_unk0x7c = p_value;
    }
}

class CUnk0x00531290 {
public:
    void Unk0x00531290(const short& p_value);

    char m_unk0x00[0x80];
    short m_unk0x80;
};

// FUNCTION: KNIGHTRIDER 0x00531290
void CUnk0x00531290::Unk0x00531290(const short& p_value)
{
    if (p_value != m_unk0x80) {
        m_unk0x80 = p_value;
    }
}

class CUnk0x005312b0 {
public:
    void Unk0x005312b0(const int& p_value);

    char m_unk0x00[0x84];
    int m_unk0x84;
};

// FUNCTION: KNIGHTRIDER 0x005312b0
void CUnk0x005312b0::Unk0x005312b0(const int& p_value)
{
    if (p_value != m_unk0x84) {
        m_unk0x84 = p_value;
    }
}

class CUnk0x00531490 {
public:
    void Unk0x00531490(const int& p_value);

    char m_unk0x00[0x9c];
    int m_unk0x9c;
};

// FUNCTION: KNIGHTRIDER 0x00531490
void CUnk0x00531490::Unk0x00531490(const int& p_value)
{
    if (p_value != m_unk0x9c) {
        m_unk0x9c = p_value;
    }
}

class CUnk0x005314b0 {
public:
    void Unk0x005314b0(const int& p_value);

    char m_unk0x00[0xa0];
    int m_unk0xa0;
};

// FUNCTION: KNIGHTRIDER 0x005314b0
void CUnk0x005314b0::Unk0x005314b0(const int& p_value)
{
    if (p_value != m_unk0xa0) {
        m_unk0xa0 = p_value;
    }
}

class CUnk0x005314d0 {
public:
    void Unk0x005314d0(const int& p_value);

    char m_unk0x00[0xa4];
    int m_unk0xa4;
};

// FUNCTION: KNIGHTRIDER 0x005314d0
void CUnk0x005314d0::Unk0x005314d0(const int& p_value)
{
    if (p_value != m_unk0xa4) {
        m_unk0xa4 = p_value;
    }
}

class CUnk0x005314f0 {
public:
    void Unk0x005314f0(const int& p_value);

    char m_unk0x00[0xa8];
    int m_unk0xa8;
};

// FUNCTION: KNIGHTRIDER 0x005314f0
void CUnk0x005314f0::Unk0x005314f0(const int& p_value)
{
    if (p_value != m_unk0xa8) {
        m_unk0xa8 = p_value;
    }
}

class CUnk0x00531510 {
public:
    void Unk0x00531510(const int& p_value);

    char m_unk0x00[0xac];
    int m_unk0xac;
};

// FUNCTION: KNIGHTRIDER 0x00531510
void CUnk0x00531510::Unk0x00531510(const int& p_value)
{
    if (p_value != m_unk0xac) {
        m_unk0xac = p_value;
    }
}

class CUnk0x00531530 {
public:
    void Unk0x00531530(const int& p_value);

    char m_unk0x00[0xb0];
    int m_unk0xb0;
};

// FUNCTION: KNIGHTRIDER 0x00531530
void CUnk0x00531530::Unk0x00531530(const int& p_value)
{
    if (p_value != m_unk0xb0) {
        m_unk0xb0 = p_value;
    }
}

class CUnk0x00531550 {
public:
    void Unk0x00531550(const int& p_value);

    char m_unk0x00[0xb4];
    int m_unk0xb4;
};

// FUNCTION: KNIGHTRIDER 0x00531550
void CUnk0x00531550::Unk0x00531550(const int& p_value)
{
    if (p_value != m_unk0xb4) {
        m_unk0xb4 = p_value;
    }
}

class CUnk0x00531570 {
public:
    void Unk0x00531570(const int& p_value);

    char m_unk0x00[0xb8];
    int m_unk0xb8;
};

// FUNCTION: KNIGHTRIDER 0x00531570
void CUnk0x00531570::Unk0x00531570(const int& p_value)
{
    if (p_value != m_unk0xb8) {
        m_unk0xb8 = p_value;
    }
}

class CUnk0x00531590 {
public:
    void Unk0x00531590(const int& p_value);

    char m_unk0x00[0xbc];
    int m_unk0xbc;
};

// FUNCTION: KNIGHTRIDER 0x00531590
void CUnk0x00531590::Unk0x00531590(const int& p_value)
{
    if (p_value != m_unk0xbc) {
        m_unk0xbc = p_value;
    }
}

class CUnk0x005315b0 {
public:
    void Unk0x005315b0(const int& p_value);

    char m_unk0x00[0xc0];
    int m_unk0xc0;
};

// FUNCTION: KNIGHTRIDER 0x005315b0
void CUnk0x005315b0::Unk0x005315b0(const int& p_value)
{
    if (p_value != m_unk0xc0) {
        m_unk0xc0 = p_value;
    }
}

class CUnk0x00531600 {
public:
    void Unk0x00531600(const int& p_value);

    char m_unk0x00[0xc8];
    int m_unk0xc8;
};

// FUNCTION: KNIGHTRIDER 0x00531600
void CUnk0x00531600::Unk0x00531600(const int& p_value)
{
    if (p_value != m_unk0xc8) {
        m_unk0xc8 = p_value;
    }
}

class CUnk0x00532000 {
public:
    void Unk0x00532000(const int& p_value);

    char m_unk0x00[0x10];
    int m_unk0x10;
};

// FUNCTION: KNIGHTRIDER 0x00532000
void CUnk0x00532000::Unk0x00532000(const int& p_value)
{
    if (p_value != m_unk0x10) {
        m_unk0x10 = p_value;
    }
}

class CUnk0x0053bb80 : public CUnkCallee0x0053b9a0 {
public:
    void Unk0x0053bb80();
};

// FUNCTION: KNIGHTRIDER 0x0053bb80
void CUnk0x0053bb80::Unk0x0053bb80()
{
    Unk0x0053b9a0(1);
}

class CUnk0x0053bb90 : public CUnkCallee0x0053b9a0 {
public:
    void Unk0x0053bb90();
};

// FUNCTION: KNIGHTRIDER 0x0053bb90
void CUnk0x0053bb90::Unk0x0053bb90()
{
    Unk0x0053b9a0(0);
}

class CUnk0x0053bba0 : public CUnkCallee0x0053b9a0 {
public:
    void Unk0x0053bba0();
};

// FUNCTION: KNIGHTRIDER 0x0053bba0
void CUnk0x0053bba0::Unk0x0053bba0()
{
    Unk0x0053b9a0(6);
}

class CUnk0x0053bbc0 : public CUnkCallee0x0053b9a0 {
public:
    void Unk0x0053bbc0();
};

// FUNCTION: KNIGHTRIDER 0x0053bbc0
void CUnk0x0053bbc0::Unk0x0053bbc0()
{
    Unk0x0053b9a0(10);
}

class CUnk0x0053bbd0 : public CUnkCallee0x0053b9a0 {
public:
    void Unk0x0053bbd0();
};

// FUNCTION: KNIGHTRIDER 0x0053bbd0
void CUnk0x0053bbd0::Unk0x0053bbd0()
{
    Unk0x0053b9a0(11);
}

class CUnk0x0054f8e0 : public CUnkControlsForm {
public:
    void Unk0x0054f8e0(int p_unused);
};

// FUNCTION: KNIGHTRIDER 0x0054f8e0
void CUnk0x0054f8e0::Unk0x0054f8e0(int p_unused)
{
    Unk0x0054f9c0(0);
}

class CUnk0x0054f8f0 : public CUnkControlsForm {
public:
    void Unk0x0054f8f0(int p_unused);
};

// FUNCTION: KNIGHTRIDER 0x0054f8f0
void CUnk0x0054f8f0::Unk0x0054f8f0(int p_unused)
{
    Unk0x0054f9c0(1);
}

class CUnk0x0054f900 : public CUnkControlsForm {
public:
    void Unk0x0054f900(int p_unused);
};

// FUNCTION: KNIGHTRIDER 0x0054f900
void CUnk0x0054f900::Unk0x0054f900(int p_unused)
{
    Unk0x0054f9c0(2);
}

class CUnk0x0054f910 : public CUnkControlsForm {
public:
    void Unk0x0054f910(int p_unused);
};

// FUNCTION: KNIGHTRIDER 0x0054f910
void CUnk0x0054f910::Unk0x0054f910(int p_unused)
{
    Unk0x0054f9c0(3);
}

class CUnk0x0054f920 : public CUnkControlsForm {
public:
    void Unk0x0054f920(int p_unused);
};

// FUNCTION: KNIGHTRIDER 0x0054f920
void CUnk0x0054f920::Unk0x0054f920(int p_unused)
{
    Unk0x0054f9c0(4);
}

class CUnk0x0054f930 : public CUnkControlsForm {
public:
    void Unk0x0054f930(int p_unused);
};

// FUNCTION: KNIGHTRIDER 0x0054f930
void CUnk0x0054f930::Unk0x0054f930(int p_unused)
{
    Unk0x0054f9c0(5);
}

class CUnk0x0054f940 : public CUnkControlsForm {
public:
    void Unk0x0054f940(int p_unused);
};

// FUNCTION: KNIGHTRIDER 0x0054f940
void CUnk0x0054f940::Unk0x0054f940(int p_unused)
{
    Unk0x0054f9c0(6);
}

class CUnk0x0054f950 : public CUnkControlsForm {
public:
    void Unk0x0054f950(int p_unused);
};

// FUNCTION: KNIGHTRIDER 0x0054f950
void CUnk0x0054f950::Unk0x0054f950(int p_unused)
{
    Unk0x0054f9c0(7);
}

class CUnk0x0054f960 : public CUnkControlsForm {
public:
    void Unk0x0054f960(int p_unused);
};

// FUNCTION: KNIGHTRIDER 0x0054f960
void CUnk0x0054f960::Unk0x0054f960(int p_unused)
{
    Unk0x0054f9c0(8);
}

class CUnk0x0054f970 : public CUnkControlsForm {
public:
    void Unk0x0054f970(int p_unused);
};

// FUNCTION: KNIGHTRIDER 0x0054f970
void CUnk0x0054f970::Unk0x0054f970(int p_unused)
{
    Unk0x0054f9c0(9);
}

class CUnk0x0054f980 : public CUnkControlsForm {
public:
    void Unk0x0054f980(int p_unused);
};

// FUNCTION: KNIGHTRIDER 0x0054f980
void CUnk0x0054f980::Unk0x0054f980(int p_unused)
{
    Unk0x0054f9c0(10);
}

class CUnk0x0054f990 : public CUnkControlsForm {
public:
    void Unk0x0054f990(int p_unused);
};

// FUNCTION: KNIGHTRIDER 0x0054f990
void CUnk0x0054f990::Unk0x0054f990(int p_unused)
{
    Unk0x0054f9c0(11);
}

class CUnk0x0054f9a0 : public CUnkControlsForm {
public:
    void Unk0x0054f9a0(int p_unused);
};

// FUNCTION: KNIGHTRIDER 0x0054f9a0
void CUnk0x0054f9a0::Unk0x0054f9a0(int p_unused)
{
    Unk0x0054f9c0(12);
}

class CUnk0x0054f9b0 : public CUnkControlsForm {
public:
    void Unk0x0054f9b0(int p_unused);
};

// FUNCTION: KNIGHTRIDER 0x0054f9b0
void CUnk0x0054f9b0::Unk0x0054f9b0(int p_unused)
{
    Unk0x0054f9c0(13);
}

class CUnk0x005527f0 {
public:
    void Unk0x005527f0();

    char m_unk0x00[0xe8];
    CUnkCallee0x004a4630 m_unk0xe8;
};

// FUNCTION: KNIGHTRIDER 0x005527f0
void CUnk0x005527f0::Unk0x005527f0()
{
    m_unk0xe8.Unk0x004a4630();
}

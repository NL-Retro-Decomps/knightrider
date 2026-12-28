// Small leaf functions. Class names are ours, marked guessed; all
// function names and members are ours, marked guessed. Layouts are
// only as far as each function shows them.

#include <math.h>

// GLOBAL: KNIGHTRIDER 0x00659438
unsigned char g_unk0x00659438;

// GLOBAL: KNIGHTRIDER 0x0065944c
int g_unk0x0065944c;

// GLOBAL: KNIGHTRIDER 0x0065aaf0
unsigned char g_unk0x0065aaf0;

// GLOBAL: KNIGHTRIDER 0x0065aaf1
unsigned char g_unk0x0065aaf1;

// GLOBAL: KNIGHTRIDER 0x0063b0b4
int g_unk0x0063b0b4;

// GLOBAL: KNIGHTRIDER 0x0065bc58
int g_unk0x0065bc58;

// GLOBAL: KNIGHTRIDER 0x0065bc5c
int g_unk0x0065bc5c;

// GLOBAL: KNIGHTRIDER 0x00675748
int g_unk0x00675748;

// GLOBAL: KNIGHTRIDER 0x00675744
int g_unk0x00675744;

// GLOBAL: KNIGHTRIDER 0x0060f610
extern const float g_unk0x0060f610 = 0.0f;

extern const float g_unk0x00614968;
extern const float g_unk0x0061496c;
extern const float g_unk0x0061497c;

struct CRefCounted { // name guessed
    char m_unk0x00[0x04];
    int m_unk0x04; // name guessed
};

struct CByte0x48 { // name guessed
    char m_unk0x00[0x48];
    unsigned char m_unk0x48; // name guessed
};

struct CInt0 { // name guessed
    int m_unk0x00; // name guessed
};

struct CInt8 { // name guessed
    char m_unk0x00[0x08];
    int m_unk0x08; // name guessed
};

struct CInt8c { // name guessed
    char m_unk0x00[0x8c];
    int m_unk0x8c; // name guessed
};

struct CInt14 { // name guessed
    char m_unk0x00[0x14];
    int m_unk0x14; // name guessed
};

struct CInt20 { // name guessed
    char m_unk0x00[0x20];
    int m_unk0x20; // name guessed
};

struct CIntC { // name guessed
    char m_unk0x00[0x0c];
    int m_unk0x0c; // name guessed
};

struct CInt18 { // name guessed
    char m_unk0x00[0x18];
    int m_unk0x18; // name guessed
};

struct CByte14 { // name guessed
    char m_unk0x00[0x14];
    unsigned char m_unk0x14; // name guessed
};

struct CChainA4 { // name guessed
    char m_unk0x00[0xa4];
    int m_unk0xa4; // name guessed
};

struct CChain30 { // name guessed
    char m_unk0x00[0x30];
    CChainA4* m_unk0x30; // name guessed
};

struct CChain34 { // name guessed
    char m_unk0x00[0x34];
    CChainA4* m_unk0x34; // name guessed
};

struct CChain0_30 { // name guessed
    char m_unk0x00[0x08];
    CChain30* m_unk0x08; // name guessed
};

struct CChain0_34 { // name guessed
    char m_unk0x00[0x08];
    CChain34* m_unk0x08; // name guessed
};

class CLeaf0x004034b0 { // name guessed
public:
    void Unk0x004034b0(float p_unk); // name guessed

    char m_unk0x00[0x58];
    float m_unk0x58; // name guessed
    char m_unk0x5c[0x4];
    float m_unk0x60; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004034b0
void CLeaf0x004034b0::Unk0x004034b0(float p_unk)
{
    m_unk0x58 = p_unk * m_unk0x60;
}

class CLeaf0x0040ada0 { // name guessed
public:
    void Unk0x0040ada0(); // name guessed

    char m_unk0x00[0x24];
    int m_unk0x24; // name guessed
    char m_unk0x28[0x29];
    unsigned char m_unk0x51; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x0040ada0
void CLeaf0x0040ada0::Unk0x0040ada0()
{
    if (m_unk0x24) m_unk0x51 = 1;
}

class CLeaf0x0040adb0 { // name guessed
public:
    void Unk0x0040adb0(); // name guessed

    char m_unk0x00[0x24];
    int m_unk0x24; // name guessed
    char m_unk0x28[0x29];
    unsigned char m_unk0x51; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x0040adb0
void CLeaf0x0040adb0::Unk0x0040adb0()
{
    if (m_unk0x24) m_unk0x51 = 0;
}

class CLeaf0x00415ae0 { // name guessed
public:
    void Unk0x00415ae0(); // name guessed

    char m_unk0x00[0x2c];
    CByte0x48* m_unk0x2c; // name guessed
    char m_unk0x30[0x4c];
    unsigned char m_unk0x7c; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00415ae0
void CLeaf0x00415ae0::Unk0x00415ae0()
{
    m_unk0x7c = m_unk0x2c->m_unk0x48; m_unk0x2c->m_unk0x48 = 0;
}

class CLeaf0x00415af0 { // name guessed
public:
    void Unk0x00415af0(); // name guessed

    char m_unk0x00[0x2c];
    CByte0x48* m_unk0x2c; // name guessed
    char m_unk0x30[0x4c];
    unsigned char m_unk0x7c; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00415af0
void CLeaf0x00415af0::Unk0x00415af0()
{
    m_unk0x2c->m_unk0x48 = m_unk0x7c;
}

class CLeaf0x00416b90 { // name guessed
public:
    int Unk0x00416b90(int p_unk); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x00416b90
int CLeaf0x00416b90::Unk0x00416b90(int p_unk)
{
    g_unk0x00659438 = 1; return 0;
}

class CLeaf0x004177b0 { // name guessed
public:
    int Unk0x004177b0(int p_unk); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x004177b0
int CLeaf0x004177b0::Unk0x004177b0(int p_unk)
{
    return 2;
}

class CLeaf0x00419ea0 { // name guessed
public:
    void Unk0x00419ea0(unsigned char* p_unk); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x00419ea0
void CLeaf0x00419ea0::Unk0x00419ea0(unsigned char* p_unk)
{
    p_unk[0x0d] = 1;
}

class CLeaf0x0041a880 { // name guessed
public:
    int Unk0x0041a880(int p_unk); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x0041a880
int CLeaf0x0041a880::Unk0x0041a880(int p_unk)
{
    return p_unk ? p_unk : 1;
}

class CLeaf0x0041e1d0 { // name guessed
public:
    void Unk0x0041e1d0(int p_unk); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x0041e1d0
void CLeaf0x0041e1d0::Unk0x0041e1d0(int p_unk)
{
    g_unk0x0065944c = p_unk;
}

class CLeaf0x00420500 { // name guessed
public:
    int Unk0x00420500(); // name guessed

    char m_unk0x00[0xc4];
    int* m_unk0xc4; // name guessed
    char m_unk0xc8[0x14];
    int m_unk0xdc; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00420500
int CLeaf0x00420500::Unk0x00420500()
{
    return m_unk0xc4[m_unk0xdc];
}

class CLeaf0x00420510 { // name guessed
public:
    int Unk0x00420510(); // name guessed

    char m_unk0x00[0xc4];
    int* m_unk0xc4; // name guessed
    char m_unk0xc8[0x18];
    int m_unk0xe0; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00420510
int CLeaf0x00420510::Unk0x00420510()
{
    return m_unk0xc4[m_unk0xe0];
}

class CLeaf0x00423470 { // name guessed
public:
    int Unk0x00423470(); // name guessed

    char m_unk0x00[0x94];
    unsigned char m_unk0x94; // name guessed
    char m_unk0x95[0x3];
    int m_unk0x98; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00423470
int CLeaf0x00423470::Unk0x00423470()
{
    return m_unk0x94 ? m_unk0x98 : 0;
}

class CLeaf0x0043b0f0 { // name guessed
public:
    void* Unk0x0043b0f0(int p_unk); // name guessed

    void* m_unk0x00; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x0043b0f0
void* CLeaf0x0043b0f0::Unk0x0043b0f0(int p_unk)
{
    return (char*)m_unk0x00 + p_unk * 24;
}

class CLeaf0x0043c410 { // name guessed
public:
    void* Unk0x0043c410(int p_unk); // name guessed

    void* m_unk0x00; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x0043c410
void* CLeaf0x0043c410::Unk0x0043c410(int p_unk)
{
    return (char*)m_unk0x00 + p_unk * 12;
}

class CLeaf0x00484da0 { // name guessed
public:
    void Unk0x00484da0(); // name guessed

    char m_unk0x00[0x380];
    CInt0* m_unk0x380; // name guessed
    char m_unk0x384[0x8];
    int m_unk0x38c; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00484da0
void CLeaf0x00484da0::Unk0x00484da0()
{
    m_unk0x38c = m_unk0x380->m_unk0x00;
}

class CLeaf0x00485c40 { // name guessed
public:
    int Unk0x00485c40(); // name guessed

    int m_unk0x00; // name guessed
    char m_unk0x04[0x4];
    int* m_unk0x08; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00485c40
int CLeaf0x00485c40::Unk0x00485c40()
{
    return m_unk0x08[m_unk0x00];
}

class CLeaf0x004a6a80 { // name guessed
public:
    int* Unk0x004a6a80(int p_unk); // name guessed

    int* m_unk0x00; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004a6a80
int* CLeaf0x004a6a80::Unk0x004a6a80(int p_unk)
{
    return &m_unk0x00[p_unk];
}

class CLeaf0x004b04b0 { // name guessed
public:
    void Unk0x004b04b0(); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x004b04b0
void CLeaf0x004b04b0::Unk0x004b04b0()
{
    g_unk0x0065aaf0 = 1; g_unk0x0065aaf1 = 0;
}

class CLeaf0x004b4340 { // name guessed
public:
    void Unk0x004b4340(CRefCounted** p_unk); // name guessed

    CRefCounted* m_unk0x00; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004b4340
void CLeaf0x004b4340::Unk0x004b4340(CRefCounted** p_unk)
{
    m_unk0x00 = *p_unk; if (m_unk0x00) m_unk0x00->m_unk0x04++;
}

class CLeaf0x004b5ea0 { // name guessed
public:
    int Unk0x004b5ea0(unsigned char p_unk); // name guessed

    char m_unk0x00[0x4];
    unsigned char m_unk0x04; // name guessed
    char m_unk0x05[0x3];
    int m_unk0x08; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004b5ea0
int CLeaf0x004b5ea0::Unk0x004b5ea0(unsigned char p_unk)
{
    if (p_unk) m_unk0x04 = 0; return m_unk0x08;
}

class CLeaf0x004bb460 { // name guessed
public:
    void Unk0x004bb460(); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x004bb460
void CLeaf0x004bb460::Unk0x004bb460()
{
    g_unk0x0063b0b4 = 0x800;
}

class CLeaf0x004bdf30 { // name guessed
public:
    void Unk0x004bdf30(unsigned char p_unk); // name guessed

    char m_unk0x00[0x15];
    unsigned char m_unk0x15; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004bdf30
void CLeaf0x004bdf30::Unk0x004bdf30(unsigned char p_unk)
{
    if (p_unk != m_unk0x15) m_unk0x15 = p_unk;
}

class CLeaf0x004bfba0 { // name guessed
public:
    bool Unk0x004bfba0(); // name guessed

    char m_unk0x00[0x8];
    int m_unk0x08; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004bfba0
bool CLeaf0x004bfba0::Unk0x004bfba0()
{
    m_unk0x08 = 0; return true;
}

class CLeaf0x004bfbb0 { // name guessed
public:
    int Unk0x004bfbb0(); // name guessed

    char m_unk0x00[0x8];
    int m_unk0x08; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004bfbb0
int CLeaf0x004bfbb0::Unk0x004bfbb0()
{
    m_unk0x08 = 0; return 0x7fffffff;
}

class CLeaf0x004bfbc0 { // name guessed
public:
    bool Unk0x004bfbc0(); // name guessed

    char m_unk0x00[0x8];
    int m_unk0x08; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004bfbc0
bool CLeaf0x004bfbc0::Unk0x004bfbc0()
{
    m_unk0x08 = 0; return false;
}

class CLeaf0x004c98d0 { // name guessed
public:
    int* Unk0x004c98d0(int p_unk); // name guessed

    char m_unk0x00[0x14];
    int* m_unk0x14; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004c98d0
int* CLeaf0x004c98d0::Unk0x004c98d0(int p_unk)
{
    return &m_unk0x14[p_unk];
}

class CLeaf0x004c9a90 { // name guessed
public:
    void Unk0x004c9a90(); // name guessed

    float m_unk0x00; // name guessed
    float m_unk0x04; // name guessed
    float m_unk0x08; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004c9a90
void CLeaf0x004c9a90::Unk0x004c9a90()
{
    m_unk0x04 = m_unk0x08 * m_unk0x00;
}

class CLeaf0x004c9aa0 { // name guessed
public:
    void Unk0x004c9aa0(); // name guessed

    float m_unk0x00; // name guessed
    char m_unk0x04[0x8];
    float m_unk0x0c; // name guessed
    float m_unk0x10; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004c9aa0
void CLeaf0x004c9aa0::Unk0x004c9aa0()
{
    m_unk0x10 = m_unk0x0c * m_unk0x00;
}

class CLeaf0x004c9d60 { // name guessed
public:
    int* Unk0x004c9d60(int p_unk); // name guessed

    char m_unk0x00[0xc];
    int* m_unk0x0c; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004c9d60
int* CLeaf0x004c9d60::Unk0x004c9d60(int p_unk)
{
    return &m_unk0x0c[p_unk];
}

class CLeaf0x004ca400 { // name guessed
public:
    void Unk0x004ca400(int p_unk1, unsigned char p_unk2); // name guessed

    char m_unk0x00[0x14];
    int m_unk0x14; // name guessed
    unsigned char m_unk0x18; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004ca400
void CLeaf0x004ca400::Unk0x004ca400(int p_unk1, unsigned char p_unk2)
{
    m_unk0x14 = p_unk1; m_unk0x18 = p_unk2;
}

class CLeaf0x004ca6e0 { // name guessed
public:
    void Unk0x004ca6e0(int p_unk1, int p_unk2); // name guessed

    int m_unk0x00; // name guessed
    char m_unk0x04[0x4];
    int m_unk0x08; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004ca6e0
void CLeaf0x004ca6e0::Unk0x004ca6e0(int p_unk1, int p_unk2)
{
    m_unk0x08 = p_unk1; m_unk0x00 = p_unk2;
}

class CLeaf0x004cafa0 { // name guessed
public:
    void Unk0x004cafa0(); // name guessed

    int m_unk0x00; // name guessed
    char m_unk0x04[0x4];
    float m_unk0x08; // name guessed
    float m_unk0x0c; // name guessed
    float m_unk0x10; // name guessed
    char m_unk0x14[0x8];
    float* m_unk0x1c; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004cafa0
void CLeaf0x004cafa0::Unk0x004cafa0()
{
    m_unk0x10 = m_unk0x1c[m_unk0x00] * m_unk0x0c * m_unk0x08;
}

class CLeaf0x004cafc0 { // name guessed
public:
    void Unk0x004cafc0(); // name guessed

    int m_unk0x00; // name guessed
    char m_unk0x04[0x4];
    float m_unk0x08; // name guessed
    char m_unk0x0c[0x8];
    float m_unk0x14; // name guessed
    float m_unk0x18; // name guessed
    float* m_unk0x1c; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004cafc0
void CLeaf0x004cafc0::Unk0x004cafc0()
{
    m_unk0x18 = fabs(m_unk0x1c[m_unk0x00] * m_unk0x14 * m_unk0x08);
}

class CLeaf0x004cbfa0 { // name guessed
public:
    float Unk0x004cbfa0(); // name guessed

    float* m_unk0x00; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004cbfa0
float CLeaf0x004cbfa0::Unk0x004cbfa0()
{
    return *m_unk0x00;
}

class CLeaf0x004cc090 { // name guessed
public:
    int Unk0x004cc090(); // name guessed

    CChain0_30* m_unk0x00; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004cc090
int CLeaf0x004cc090::Unk0x004cc090()
{
    return m_unk0x00->m_unk0x08->m_unk0x30->m_unk0xa4;
}

class CLeaf0x004cc0a0 { // name guessed
public:
    int Unk0x004cc0a0(); // name guessed

    CChain0_34* m_unk0x00; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004cc0a0
int CLeaf0x004cc0a0::Unk0x004cc0a0()
{
    return m_unk0x00->m_unk0x08->m_unk0x34->m_unk0xa4;
}

class CLeaf0x004cc740 { // name guessed
public:
    void Unk0x004cc740(int p_unk); // name guessed

    char m_unk0x00[0x4];
    int m_unk0x04; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004cc740
void CLeaf0x004cc740::Unk0x004cc740(int p_unk)
{
    m_unk0x04 = 0;
}

class CLeaf0x004cd320 { // name guessed
public:
    void Unk0x004cd320(int p_unk); // name guessed

    char m_unk0x00[0x54];
    int m_unk0x54; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004cd320
void CLeaf0x004cd320::Unk0x004cd320(int p_unk)
{
    if (!m_unk0x54) m_unk0x54 = p_unk;
}

class CLeaf0x004d18f0 { // name guessed
public:
    void Unk0x004d18f0(); // name guessed

    char m_unk0x00[0x10];
    unsigned char m_unk0x10; // name guessed
    unsigned char m_unk0x11; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004d18f0
void CLeaf0x004d18f0::Unk0x004d18f0()
{
    m_unk0x10 = 0; m_unk0x11 = 0;
}

class CLeaf0x004d7090 { // name guessed
public:
    char* Unk0x004d7090(int p_unk); // name guessed

    char m_unk0x00[0x20];
    int* m_unk0x20; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004d7090
char* CLeaf0x004d7090::Unk0x004d7090(int p_unk)
{
    return (char*)this + 0x20 + p_unk * 4;
}

class CLeaf0x004e32b0 { // name guessed
public:
    int Unk0x004e32b0(); // name guessed

    char m_unk0x00[0x14];
    unsigned short m_unk0x14; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004e32b0
int CLeaf0x004e32b0::Unk0x004e32b0()
{
    return (m_unk0x14 >> 8) & 1;
}

class CLeaf0x004e8a00 { // name guessed
public:
    void Unk0x004e8a00(); // name guessed

    char m_unk0x00[0x34];
    int m_unk0x34; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004e8a00
void CLeaf0x004e8a00::Unk0x004e8a00()
{
    m_unk0x34++;
}

class CLeaf0x004eed90 { // name guessed
public:
    void Unk0x004eed90(); // name guessed

    char m_unk0x00[0x18];
    int m_unk0x18; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004eed90
void CLeaf0x004eed90::Unk0x004eed90()
{
    m_unk0x18++;
}

class CLeaf0x004eeda0 { // name guessed
public:
    void Unk0x004eeda0(); // name guessed

    char m_unk0x00[0x18];
    int m_unk0x18; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004eeda0
void CLeaf0x004eeda0::Unk0x004eeda0()
{
    m_unk0x18--;
}

class CLeaf0x004f1840 { // name guessed
public:
    int Unk0x004f1840(); // name guessed

    char m_unk0x00[0x88];
    int m_unk0x88; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004f1840
int CLeaf0x004f1840::Unk0x004f1840()
{
    return m_unk0x88 + 0x60;
}

class CLeaf0x004f5830 { // name guessed
public:
    int Unk0x004f5830(); // name guessed

    char m_unk0x00[0x14];
    short m_unk0x14; // name guessed
    char m_unk0x18[0x4];
    CInt14* m_unk0x1c; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004f5830
int CLeaf0x004f5830::Unk0x004f5830()
{
    return (int)m_unk0x14 * 16 + m_unk0x1c->m_unk0x14;
}

class CLeaf0x004f5840 { // name guessed
public:
    int Unk0x004f5840(); // name guessed

    char m_unk0x00[0x14];
    short m_unk0x14; // name guessed
    char m_unk0x18[0x4];
    CInt20* m_unk0x1c; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004f5840
int CLeaf0x004f5840::Unk0x004f5840()
{
    return (int)m_unk0x14 * 16 + m_unk0x1c->m_unk0x20;
}

class CLeaf0x004f5e80 { // name guessed
public:
    void Unk0x004f5e80(); // name guessed

    char m_unk0x00[0xc];
    int m_unk0x0c; // name guessed
    int m_unk0x10; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004f5e80
void CLeaf0x004f5e80::Unk0x004f5e80()
{
    m_unk0x0c = 0; m_unk0x10 = 0;
}

class CLeaf0x004fe600 { // name guessed
public:
    void Unk0x004fe600(int p_unk); // name guessed

    char m_unk0x00[0x38];
    unsigned char m_unk0x38; // name guessed
    char m_unk0x39[0xb];
    int m_unk0x44; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004fe600
void CLeaf0x004fe600::Unk0x004fe600(int p_unk)
{
    if (m_unk0x38) m_unk0x44 = p_unk;
}

class CLeaf0x004ffb50 { // name guessed
public:
    void Unk0x004ffb50(); // name guessed

    char m_unk0x00[0x110];
    int m_unk0x110; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004ffb50
void CLeaf0x004ffb50::Unk0x004ffb50()
{
    m_unk0x110 = 0;
}

class CLeaf0x00503070 { // name guessed
public:
    int Unk0x00503070(int p_unk); // name guessed

    char m_unk0x00[0xe4];
    int* m_unk0xe4; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00503070
int CLeaf0x00503070::Unk0x00503070(int p_unk)
{
    return m_unk0xe4[p_unk];
}

class CLeaf0x00506ef0 { // name guessed
public:
    void Unk0x00506ef0(); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x00506ef0
void CLeaf0x00506ef0::Unk0x00506ef0()
{
    g_unk0x0065bc58 = -1; g_unk0x0065bc5c = -1;
}

class CLeaf0x005173e0 { // name guessed
public:
    void Unk0x005173e0(float p_unk); // name guessed

    char m_unk0x00[0x8];
    float m_unk0x08; // name guessed
    float m_unk0x0c; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x005173e0
void CLeaf0x005173e0::Unk0x005173e0(float p_unk)
{
    m_unk0x08 = p_unk / g_unk0x0061497c + m_unk0x0c;
}

class CLeaf0x00523f50 { // name guessed
public:
    int Unk0x00523f50(CIntC* p_unk); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x00523f50
int CLeaf0x00523f50::Unk0x00523f50(CIntC* p_unk)
{
    return p_unk->m_unk0x0c + 0x8c;
}

class CLeaf0x00526300 { // name guessed
public:
    int Unk0x00526300(CIntC* p_unk); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x00526300
int CLeaf0x00526300::Unk0x00526300(CIntC* p_unk)
{
    return p_unk->m_unk0x0c + 0x80;
}

class CLeaf0x00530af0 { // name guessed
public:
    void Unk0x00530af0(); // name guessed

    char m_unk0x00[0x30];
    int m_unk0x30; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00530af0
void CLeaf0x00530af0::Unk0x00530af0()
{
    m_unk0x30++;
}

class CLeaf0x00533700 { // name guessed
public:
    unsigned char Unk0x00533700(); // name guessed

    char m_unk0x00[0x28];
    unsigned char m_unk0x28; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00533700
unsigned char CLeaf0x00533700::Unk0x00533700()
{
    unsigned char value = m_unk0x28; m_unk0x28 = 0; return value;
}

class CLeaf0x0053b580 { // name guessed
public:
    void Unk0x0053b580(CInt18* p_unk); // name guessed

    char m_unk0x00[0x18];
    int m_unk0x18; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x0053b580
void CLeaf0x0053b580::Unk0x0053b580(CInt18* p_unk)
{
    p_unk->m_unk0x18 = 2;
}

class CLeaf0x0053b590 { // name guessed
public:
    void Unk0x0053b590(CInt18* p_unk); // name guessed

    char m_unk0x00[0x18];
    int m_unk0x18; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x0053b590
void CLeaf0x0053b590::Unk0x0053b590(CInt18* p_unk)
{
    p_unk->m_unk0x18 = 1;
}

class CLeaf0x0053b5a0 { // name guessed
public:
    void Unk0x0053b5a0(CInt18* p_unk); // name guessed

    char m_unk0x00[0x18];
    int m_unk0x18; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x0053b5a0
void CLeaf0x0053b5a0::Unk0x0053b5a0(CInt18* p_unk)
{
    p_unk->m_unk0x18 = 3;
}

class CLeaf0x0053b5b0 { // name guessed
public:
    void Unk0x0053b5b0(CInt18* p_unk); // name guessed

    char m_unk0x00[0x18];
    int m_unk0x18; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x0053b5b0
void CLeaf0x0053b5b0::Unk0x0053b5b0(CInt18* p_unk)
{
    p_unk->m_unk0x18 = 0;
}

class CLeaf0x00540030 { // name guessed
public:
    void Unk0x00540030(int p_unk); // name guessed

    char m_unk0x00[0x2c];
    int m_unk0x2c; // name guessed
    char m_unk0x30[0x4];
    unsigned char m_unk0x34; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00540030
void CLeaf0x00540030::Unk0x00540030(int p_unk)
{
    m_unk0x34 = 1; m_unk0x2c = 0;
}

class CLeaf0x005499e0 { // name guessed
public:
    void Unk0x005499e0(); // name guessed

    char m_unk0x00[0x2ac];
    int m_unk0x2ac; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x005499e0
void CLeaf0x005499e0::Unk0x005499e0()
{
    m_unk0x2ac = 0;
}

class CLeaf0x005ff3d0 { // name guessed
public:
    int Unk0x005ff3d0(); // name guessed

    char m_unk0x00[0xf0];
    CInt0* m_unk0xf0; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x005ff3d0
int CLeaf0x005ff3d0::Unk0x005ff3d0()
{
    return m_unk0xf0->m_unk0x00;
}

class CLeaf0x00602100 { // name guessed
public:
    void Unk0x00602100(); // name guessed

    char m_unk0x00[0x8];
    int m_unk0x08; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00602100
void CLeaf0x00602100::Unk0x00602100()
{
    if (m_unk0x08 == 3) m_unk0x08 = 1;
}

class CLeaf0x00602d70 { // name guessed
public:
    void Unk0x00602d70(); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x00602d70
void CLeaf0x00602d70::Unk0x00602d70()
{
    g_unk0x00675748 = 0; g_unk0x00675744 = 0;
}


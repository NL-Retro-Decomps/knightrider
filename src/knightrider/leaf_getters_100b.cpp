// Small leaf functions (batch 2). Class names are ours, marked guessed;
// all function names and members are ours, marked guessed.

#include <math.h>

extern const float g_unk0x0060e420;

extern const float g_unk0x0060e3cc;

extern const float g_unk0x0060e458;

extern const float g_unk0x0060e45c;

extern const float g_unk0x0060f700;

extern const float g_unk0x00614ee8;

extern const float g_unk0x00613428;

extern const float g_unk0x0061342c;

extern const float g_unk0x0063d6f4;

int g_unk0x0065bda0;

int g_unk0x0065bda4;

int g_unk0x0065bda8;

struct CInt254;
struct CInt8c_2;

struct CIntPtr { // name guessed
    int* m_unk0x00; // name guessed
};

struct CRefCounted { // name guessed
    char m_unk0x00[0x04];
    int m_unk0x04; // name guessed
};

struct CInt4 { // name guessed
    int m_unk0x00; // name guessed
    int m_unk0x04; // name guessed
};

struct CInt8 { // name guessed
    char m_unk0x00[0x08];
    int m_unk0x08; // name guessed
};

struct CInt8_254 { // name guessed
    char m_unk0x00[0x08];
    CInt254* m_unk0x08; // name guessed
};

struct CInt254 { // name guessed
    char m_unk0x00[0x254];
    int m_unk0x254; // name guessed
};

struct CIntC_8c { // name guessed
    char m_unk0x00[0x0c];
    CInt8c_2* m_unk0x0c; // name guessed
};

struct CInt8c_2 { // name guessed
    char m_unk0x00[0x8c];
    int* m_unk0x8c; // name guessed
};

struct CInt4Ptr { // name guessed
    char m_unk0x00[0x04];
    CRefCounted* m_unk0x04; // name guessed
};

struct CByteC { // name guessed
    char m_unk0x00[0x0c];
    unsigned char m_unk0x0c; // name guessed
};

struct CByte14 { // name guessed
    char m_unk0x00[0x14];
    unsigned char m_unk0x14; // name guessed
};

struct CInt1c { // name guessed
    char m_unk0x00[0x1c];
    int m_unk0x1c; // name guessed
};

struct CFloatC { // name guessed
    char m_unk0x00[0x0c];
    float m_unk0x0c; // name guessed
};

struct CIntA8_48 { // name guessed
    char m_unk0x00[0x48];
    unsigned char m_unk0x48; // name guessed
    char m_unk0x49[0x9f];
    int m_unk0xa8; // name guessed
};

class CLeaf0x0040bd90 { // name guessed
public:
    void Unk0x0040bd90(CRefCounted** p_out); // name guessed

    char m_unk0x00[0x8];
    CRefCounted* m_unk0x08; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x0040bd90
void CLeaf0x0040bd90::Unk0x0040bd90(CRefCounted** p_out)
{
    CRefCounted* value = m_unk0x08;
    *p_out = value;
    if (value) value->m_unk0x04++;;
}

class CLeaf0x004177c0 { // name guessed
public:
    void Unk0x004177c0(CRefCounted** p_out); // name guessed

    char m_unk0x00[0x28];
    CRefCounted* m_unk0x28; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004177c0
void CLeaf0x004177c0::Unk0x004177c0(CRefCounted** p_out)
{
    CRefCounted* value = m_unk0x28;
    *p_out = value;
    if (value) value->m_unk0x04++;;
}

class CLeaf0x004177e0 { // name guessed
public:
    void Unk0x004177e0(CRefCounted** p_out); // name guessed

    char m_unk0x00[0x38];
    CRefCounted* m_unk0x38; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004177e0
void CLeaf0x004177e0::Unk0x004177e0(CRefCounted** p_out)
{
    CRefCounted* value = m_unk0x38;
    *p_out = value;
    if (value) value->m_unk0x04++;;
}

class CLeaf0x004bebf0 { // name guessed
public:
    void Unk0x004bebf0(CRefCounted** p_out); // name guessed

    char m_unk0x00[0xc];
    CRefCounted* m_unk0x0c; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004bebf0
void CLeaf0x004bebf0::Unk0x004bebf0(CRefCounted** p_out)
{
    CRefCounted* value = m_unk0x0c;
    *p_out = value;
    if (value) value->m_unk0x04++;;
}

class CLeaf0x0053de60 { // name guessed
public:
    void Unk0x0053de60(CRefCounted** p_out); // name guessed

    char m_unk0x00[0x4];
    CRefCounted* m_unk0x04; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x0053de60
void CLeaf0x0053de60::Unk0x0053de60(CRefCounted** p_out)
{
    CRefCounted* value = m_unk0x04;
    *p_out = value;
    if (value) value->m_unk0x04++;;
}

class CLeaf0x0053de80 { // name guessed
public:
    void Unk0x0053de80(CRefCounted** p_out); // name guessed

    char m_unk0x00[0x28];
    CInt4Ptr* m_unk0x28; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x0053de80
void CLeaf0x0053de80::Unk0x0053de80(CRefCounted** p_out)
{
    CRefCounted* value = m_unk0x28->m_unk0x04;
    *p_out = value;
    if (value) value->m_unk0x04++;;
}

class CLeaf0x004a0650 { // name guessed
public:
    void Unk0x004a0650(CRefCounted** p_out); // name guessed

    char m_unk0x00[0xc4];
    CRefCounted* m_unk0xc4; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004a0650
void CLeaf0x004a0650::Unk0x004a0650(CRefCounted** p_out)
{
    CRefCounted* value = m_unk0xc4;
    *p_out = value;
    if (value) value->m_unk0x04++;;
}







class CLeaf0x00490320 { // name guessed
public:
    int Unk0x00490320(int p_unk); // name guessed

    char m_unk0x00[0x4];
    int m_unk0x04; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00490320
int CLeaf0x00490320::Unk0x00490320(int p_unk)
{
    int delta = p_unk - m_unk0x04;
    int offset = delta < m_unk0x04 ? m_unk0x04 : delta;
    int result = m_unk0x04 + offset;
    if (result > 0xaaaaaaa) return 0xaaaaaaa;
    return result;;
}

class CLeaf0x00518480 { // name guessed
public:
    int Unk0x00518480(int p_unk); // name guessed

    char m_unk0x00[0x4];
    int m_unk0x04; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00518480
int CLeaf0x00518480::Unk0x00518480(int p_unk)
{
    int delta = p_unk - m_unk0x04;
    int offset = delta < m_unk0x04 ? m_unk0x04 : delta;
    int result = m_unk0x04 + offset;
    if (result > 0x2e8ba2e) return 0x2e8ba2e;
    return result;;
}

class CLeaf0x00518830 { // name guessed
public:
    int Unk0x00518830(int p_unk); // name guessed

    char m_unk0x00[0x4];
    int m_unk0x04; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00518830
int CLeaf0x00518830::Unk0x00518830(int p_unk)
{
    int delta = p_unk - m_unk0x04;
    int offset = delta < m_unk0x04 ? m_unk0x04 : delta;
    int result = m_unk0x04 + offset;
    if (result > 0x5555555) return 0x5555555;
    return result;;
}

class CLeaf0x00518940 { // name guessed
public:
    int Unk0x00518940(int p_unk); // name guessed

    char m_unk0x00[0x4];
    int m_unk0x04; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00518940
int CLeaf0x00518940::Unk0x00518940(int p_unk)
{
    int delta = p_unk - m_unk0x04;
    int offset = delta < m_unk0x04 ? m_unk0x04 : delta;
    int result = m_unk0x04 + offset;
    if (result > 0x7ffffff) return 0x7ffffff;
    return result;;
}

class CLeaf0x0052ef10 { // name guessed
public:
    int Unk0x0052ef10(int p_unk); // name guessed

    char m_unk0x00[0x4];
    int m_unk0x04; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x0052ef10
int CLeaf0x0052ef10::Unk0x0052ef10(int p_unk)
{
    int delta = p_unk - m_unk0x04;
    int offset = delta < m_unk0x04 ? m_unk0x04 : delta;
    int result = m_unk0x04 + offset;
    if (result > 0x1fffffff) return 0x1fffffff;
    return result;;
}



class CLeaf0x004c9d00 { // name guessed
public:
    void Unk0x004c9d00(); // name guessed

    int m_unk0x00; // name guessed
    char m_unk0x04[0x4];
    float m_unk0x08; // name guessed
    float* m_unk0x0c; // name guessed
    char m_unk0x10[0x8];
    float* m_unk0x18; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004c9d00
void CLeaf0x004c9d00::Unk0x004c9d00()
{
    for (int i = 0;
    i < m_unk0x00;
    i++) { m_unk0x0c[i] = m_unk0x18[i] * m_unk0x08;
    };
}

class CLeaf0x004c9d70 { // name guessed
public:
    void Unk0x004c9d70(CIntPtr* p_unk); // name guessed

    int m_unk0x00; // name guessed
    char m_unk0x04[0x20];
    int* m_unk0x24; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004c9d70
void CLeaf0x004c9d70::Unk0x004c9d70(CIntPtr* p_unk)
{
    for (int i = 0;
    i < m_unk0x00;
    i++) { m_unk0x24[i] = p_unk->m_unk0x00[i];
    };
}



class CLeaf0x00509cc0 { // name guessed
public:
    void Unk0x00509cc0(); // name guessed

    char m_unk0x00[0x80];
    unsigned char m_unk0x80; // name guessed
    char m_unk0x81[0x3];
    int m_unk0x84; // name guessed
    int m_unk0x88; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00509cc0
void CLeaf0x00509cc0::Unk0x00509cc0()
{
    m_unk0x80 = 1;
    m_unk0x84 = 0;
    m_unk0x88 = 0;;
}





class CLeaf0x00530aa0 { // name guessed
public:
    void Unk0x00530aa0(); // name guessed

    char m_unk0x00[0x14];
    int m_unk0x14; // name guessed
    int m_unk0x18; // name guessed
    int m_unk0x1c; // name guessed
    int m_unk0x20; // name guessed
    int m_unk0x24; // name guessed
    char m_unk0x28[0x8];
    int m_unk0x30; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00530aa0
void CLeaf0x00530aa0::Unk0x00530aa0()
{
    m_unk0x14 = 0;
    m_unk0x18 = 0;
    m_unk0x1c = 0;
    m_unk0x20 = 0;
    m_unk0x24 = 0;
    m_unk0x30 = 0;;
}





class CLeaf0x0051a6b0 { // name guessed
public:
    float Unk0x0051a6b0(float p_unk1, float p_unk2, float p_unk3); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x0051a6b0
float CLeaf0x0051a6b0::Unk0x0051a6b0(float p_unk1, float p_unk2, float p_unk3)
{
    return (p_unk1 + p_unk2) * g_unk0x0060e45c / p_unk3 * (p_unk2 - p_unk1);;
}


class CLeaf0x005095c0 { // name guessed
public:
    float Unk0x005095c0(float* p_unk); // name guessed

    char m_unk0x00[0x58];
    float m_unk0x58; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x005095c0
float CLeaf0x005095c0::Unk0x005095c0(float* p_unk)
{
    if (m_unk0x58 < g_unk0x0060f700) return g_unk0x0060e3cc;
    return *p_unk - m_unk0x58;;
}







class CLeaf0x004d3720 { // name guessed
public:
    int Unk0x004d3720(int p_unk); // name guessed

    char m_unk0x00[0x1c];
    int m_unk0x1c; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004d3720
int CLeaf0x004d3720::Unk0x004d3720(int p_unk)
{
    return m_unk0x1c * p_unk / 100;;
}







class CLeaf0x0054b210 { // name guessed
public:
    int Unk0x0054b210(int p_unk); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x0054b210
int CLeaf0x0054b210::Unk0x0054b210(int p_unk)
{
    switch (p_unk) { case 0: return 1;
    case 1: return 2;
    case 2: return 0;
    default: return 1;
    };
}


class CLeaf0x00530b10 { // name guessed
public:
    void Unk0x00530b10(); // name guessed

    char m_unk0x00[0x18];
    int m_unk0x18; // name guessed
    int m_unk0x1c; // name guessed
    char m_unk0x20[0x4];
    int m_unk0x24; // name guessed
    char m_unk0x28[0x8];
    int m_unk0x30; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00530b10
void CLeaf0x00530b10::Unk0x00530b10()
{
    int value = m_unk0x24;
    m_unk0x24 = value + 1;
    m_unk0x1c = m_unk0x1c + m_unk0x18;
    m_unk0x18 = 0;
    m_unk0x30 = 0;;
}


class CLeaf0x00512b60 { // name guessed
public:
    void Unk0x00512b60(); // name guessed

    char m_unk0x00[0x20];
    unsigned char* m_unk0x20; // name guessed
    int m_unk0x24; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00512b60
void CLeaf0x00512b60::Unk0x00512b60()
{
    for (int i = 0;
    i < m_unk0x24;
    i++) { m_unk0x20[8 + i * 0x2c] = 1;
    };
}











class CLeaf0x006020e0 { // name guessed
public:
    void Unk0x006020e0(int p_unk1, int p_unk2); // name guessed

    char m_unk0x00[0x8];
    int m_unk0x08; // name guessed
    char m_unk0x0c[0x10];
    int m_unk0x1c; // name guessed
    char m_unk0x20[0xc];
    int m_unk0x2c; // name guessed
    int m_unk0x30; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x006020e0
void CLeaf0x006020e0::Unk0x006020e0(int p_unk1, int p_unk2)
{
    m_unk0x2c = p_unk1;
    m_unk0x30 = p_unk2;
    m_unk0x1c = 0;
    m_unk0x08 = 1;;
}

class CLeaf0x004c8dc0 { // name guessed
public:
    void Unk0x004c8dc0(int* p_unk1, int p_unk2, int p_unk3); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x004c8dc0
void CLeaf0x004c8dc0::Unk0x004c8dc0(int* p_unk1, int p_unk2, int p_unk3)
{
    if (*p_unk1 < p_unk2) *p_unk1 = p_unk2;
    if (*p_unk1 > p_unk3) *p_unk1 = p_unk3;;
}

class CLeaf0x004c8e10 { // name guessed
public:
    float Unk0x004c8e10(); // name guessed

    char m_unk0x00[0xc0];
    float m_unk0xc0; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004c8e10
float CLeaf0x004c8e10::Unk0x004c8e10()
{
    return (g_unk0x0061342c - g_unk0x00613428) * m_unk0xc0 + g_unk0x00613428;;
}






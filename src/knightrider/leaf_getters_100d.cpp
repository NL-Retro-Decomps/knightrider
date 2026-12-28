// Small leaf functions (batch 4). Class names are ours, marked guessed;
// all function names and members are ours, marked guessed.

extern int g_unk0x006593a0;

extern int g_unk0x006593a4;

extern int g_unk0x00675760;

extern const float g_unk0x0060e3cc;

extern const float g_unk0x0060e458;

extern const float g_unk0x0060f514;

extern const float g_unk0x00614ee8;

struct CInt30;
struct CIntPtr0;

struct CPtr30 { // name guessed
    char m_unk0x00[0x30];
    int m_unk0x30; // name guessed
};

struct CInt4 { // name guessed
    int m_unk0x00; // name guessed
    int m_unk0x04; // name guessed
};

struct CInt8 { // name guessed
    char m_unk0x00[0x08];
    int m_unk0x08; // name guessed
};

struct CInt8c { // name guessed
    char m_unk0x00[0x8c];
    int m_unk0x8c; // name guessed
};

struct CIntA4 { // name guessed
    char m_unk0x00[0xa4];
    CInt30* m_unk0xa4; // name guessed
};

struct CInt30 { // name guessed
    char m_unk0x00[0x30];
    int m_unk0x30; // name guessed
};

struct CByteC { // name guessed
    char m_unk0x00[0x0c];
    unsigned char m_unk0x0c; // name guessed
};

struct CInt44 { // name guessed
    char m_unk0x00[0x44];
    CByteC* m_unk0x44; // name guessed
};

struct CWord2 { // name guessed
    char m_unk0x00[0x02];
    unsigned short m_unk0x02; // name guessed
};

struct CByte14 { // name guessed
    char m_unk0x00[0x14];
    unsigned char m_unk0x14; // name guessed
};

struct CIntDc { // name guessed
    char m_unk0x00[0xdc];
    CInt8* m_unk0xdc; // name guessed
};

struct CInt8c2 { // name guessed
    char m_unk0x00[0x8c];
    CIntPtr0* m_unk0x8c; // name guessed
};

struct CIntPtr0 { // name guessed
    CInt8* m_unk0x00; // name guessed
};

struct CInt38c { // name guessed
    char m_unk0x00[0x38c];
    int m_unk0x38c; // name guessed
};

class CLeaf0x00401c60 { // name guessed
public:
    int Unk0x00401c60(); // name guessed

    char m_unk0x00[0x4];
    CInt4* m_unk0x04; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00401c60
int CLeaf0x00401c60::Unk0x00401c60()
{
    int value = (int)m_unk0x04;
    if (!value) return value;
    return ((CInt4*)value)->m_unk0x04 - 1;;
}



class CLeaf0x004a8580 { // name guessed
public:
    int Unk0x004a8580(); // name guessed

    CInt8* m_unk0x00; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004a8580
int CLeaf0x004a8580::Unk0x004a8580()
{
    int value = (int)m_unk0x00;
    if (!value) return value;
    return ((CInt8*)value)->m_unk0x08;;
}

class CLeaf0x004b7e80 { // name guessed
public:
    int Unk0x004b7e80(); // name guessed

    char m_unk0x00[0x90];
    CInt8* m_unk0x90; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004b7e80
int CLeaf0x004b7e80::Unk0x004b7e80()
{
    int value = (int)m_unk0x90;
    if (!value) return value;
    return ((CInt8*)value)->m_unk0x08;;
}

class CLeaf0x0050c170 { // name guessed
public:
    int Unk0x0050c170(); // name guessed

    char m_unk0x00[0x1c];
    CInt8* m_unk0x1c; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x0050c170
int CLeaf0x0050c170::Unk0x0050c170()
{
    int value = (int)m_unk0x1c;
    if (!value) return value;
    return ((CInt8*)value)->m_unk0x08;;
}

class CLeaf0x005207c0 { // name guessed
public:
    int Unk0x005207c0(); // name guessed

    char m_unk0x00[0x254];
    int m_unk0x254; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x005207c0
int CLeaf0x005207c0::Unk0x005207c0()
{
    int value = m_unk0x254;
    if (!value) return -1;
    return ((CInt8*)value)->m_unk0x08;;
}


class CLeaf0x00432aa0 { // name guessed
public:
    int Unk0x00432aa0(); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x00432aa0
int CLeaf0x00432aa0::Unk0x00432aa0()
{
    int count = g_unk0x006593a4;
    if (!count) return count;
    return ((int*)g_unk0x006593a0)[count - 1];;
}


class CLeaf0x004c77b0 { // name guessed
public:
    float Unk0x004c77b0(); // name guessed

    char m_unk0x00[0xc];
    CByteC* m_unk0x0c; // name guessed
    char m_unk0x10[0x4];
    float m_unk0x14; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004c77b0
float CLeaf0x004c77b0::Unk0x004c77b0()
{
    if (!m_unk0x0c->m_unk0x0c) return g_unk0x0060e3cc;
    return m_unk0x14;;
}

class CLeaf0x004c77d0 { // name guessed
public:
    float Unk0x004c77d0(); // name guessed

    char m_unk0x00[0xc];
    CByteC* m_unk0x0c; // name guessed
    float m_unk0x10; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004c77d0
float CLeaf0x004c77d0::Unk0x004c77d0()
{
    if (!m_unk0x0c->m_unk0x0c) return g_unk0x0060e3cc;
    return m_unk0x10;;
}





// FUNCTION: KNIGHTRIDER 0x005191e0
int Unk0x005191e0(int p_unk1, int p_unk2, int p_unk3)
{
    if (p_unk1 < p_unk2) return p_unk2;
    if (p_unk1 > p_unk3) return p_unk3;
    return p_unk1;;
}

class CLeaf0x00517450 { // name guessed
public:
    void Unk0x00517450(); // name guessed

    char m_unk0x00[0x4];
    int m_unk0x04; // name guessed
    int m_unk0x08; // name guessed
    int m_unk0x0c; // name guessed
    char m_unk0x10[0x4];
    int m_unk0x14; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00517450
void CLeaf0x00517450::Unk0x00517450()
{
    if (m_unk0x14 == 1) m_unk0x04 = m_unk0x08;
    else m_unk0x04 = m_unk0x0c;;
}













class CLeaf0x005140d0 { // name guessed
public:
    CLeaf0x005140d0* Unk0x005140d0(unsigned char p_unk); // name guessed

    int m_unk0x00; // name guessed
    int m_unk0x04; // name guessed
    int m_unk0x08; // name guessed
    unsigned char m_unk0x0c; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x005140d0
CLeaf0x005140d0* CLeaf0x005140d0::Unk0x005140d0(unsigned char p_unk)
{
    m_unk0x00 = 0;
    m_unk0x04 = 0;
    m_unk0x08 = 0;
    m_unk0x0c = p_unk;;
    return this;
}

class CLeaf0x00515cb0 { // name guessed
public:
    CLeaf0x00515cb0* Unk0x00515cb0(); // name guessed

    int m_unk0x00; // name guessed
    int m_unk0x04; // name guessed
    int m_unk0x08; // name guessed
    unsigned char m_unk0x0c; // name guessed
    char m_unk0x0d[0x3];
    int m_unk0x10; // name guessed
    int m_unk0x14; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00515cb0
CLeaf0x00515cb0* CLeaf0x00515cb0::Unk0x00515cb0()
{
    m_unk0x00 = 0;
    m_unk0x04 = 0;
    m_unk0x08 = 0;
    m_unk0x0c = 0;
    m_unk0x10 = 0;
    m_unk0x14 = 0;;
    return this;
}






class CLeaf0x00513200 { // name guessed
public:
    void Unk0x00513200(); // name guessed

    char m_unk0x00[0x24];
    int m_unk0x24; // name guessed
    char m_unk0x28[0x10];
    int m_unk0x38; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00513200
void CLeaf0x00513200::Unk0x00513200()
{
    int* limit = (int*)((char*)this + 0x24);
    m_unk0x38++;
    if (m_unk0x38 == *limit) m_unk0x38 = 0;
}

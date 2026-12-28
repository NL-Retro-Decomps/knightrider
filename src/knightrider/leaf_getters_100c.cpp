// Small leaf functions (batch 3). Class names are ours, marked guessed;
// all function names and members are ours, marked guessed.

#include <math.h>

extern int g_unk0x006593a0;

extern int g_unk0x006593a4;

int g_unk0x00659468;

extern const float g_unk0x0060f514;

extern const float g_unk0x0060f610;

extern const float g_unk0x0061497c;

int g_unk0x00615418;

int g_unk0x0061541c;

struct CInt8 { // name guessed
    char m_unk0x00[0x08];
    int m_unk0x08; // name guessed
};

struct CRefCounted { // name guessed
    char m_unk0x00[0x04];
    int m_unk0x04; // name guessed
};

struct CInt0 { // name guessed
    int m_unk0x00; // name guessed
};

struct CNode { // name guessed
    int m_unk0x00; // name guessed
    int m_unk0x04; // name guessed
    int m_unk0x08; // name guessed
};

struct CInt8c { // name guessed
    char m_unk0x00[0x8c];
    int m_unk0x8c; // name guessed
};

struct CIntC4 { // name guessed
    char m_unk0x00[0xc4];
    int* m_unk0xc4; // name guessed
};

struct CFloat50 { // name guessed
    char m_unk0x00[0x50];
    float m_unk0x50; // name guessed
};

struct CInt104 { // name guessed
    char m_unk0x00[0x104];
    int m_unk0x104; // name guessed
};

struct CInt4c { // name guessed
    char m_unk0x00[0x4c];
    int m_unk0x4c; // name guessed
};

struct CStr { // name guessed
    CRefCounted* m_unk0x00; // name guessed
    int m_unk0x04; // name guessed
};

class CLeaf0x004023f0 { // name guessed
public:
    float Unk0x004023f0(); // name guessed

    float m_unk0x00; // name guessed
    float m_unk0x04; // name guessed
    float m_unk0x08; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004023f0
float CLeaf0x004023f0::Unk0x004023f0()
{
    return sqrt(m_unk0x00 * m_unk0x00 + m_unk0x04 * m_unk0x04 + m_unk0x08 * m_unk0x08);;
}




class CLeaf0x00424d80 { // name guessed
public:
    bool Unk0x00424d80(); // name guessed

    char m_unk0x00[0xd8];
    int m_unk0xd8; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00424d80
bool CLeaf0x00424d80::Unk0x00424d80()
{
    return m_unk0xd8 != 4;;
}

class CLeaf0x00425c80 { // name guessed
public:
    bool Unk0x00425c80(); // name guessed

    char m_unk0x00[0xcc];
    int m_unk0xcc; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00425c80
bool CLeaf0x00425c80::Unk0x00425c80()
{
    return m_unk0xcc != 3;;
}


class CLeaf0x004a1f60 { // name guessed
public:
    int Unk0x004a1f60(int p_unk); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x004a1f60
int CLeaf0x004a1f60::Unk0x004a1f60(int p_unk)
{
    int* value = (int*)((int*)((char*)this + 0x2c))[p_unk];
    if (value) return ((CInt8*)value)->m_unk0x08;
    return 0;
}

class CLeaf0x004a3810 { // name guessed
public:
    int* Unk0x004a3810(int** p_unk1, int p_unk2); // name guessed

    char m_unk0x00[0x3c];
    int* m_unk0x3c; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004a3810
int* CLeaf0x004a3810::Unk0x004a3810(int** p_unk1, int p_unk2)
{
    unsigned char value = ((unsigned char*)*p_unk1)[p_unk2 + 6];
    return (int*)((char*)m_unk0x3c + 0xc + value * 20);;
}



class CLeaf0x004aeb10 { // name guessed
public:
    int Unk0x004aeb10(int p_unk1, int p_unk2); // name guessed

    char m_unk0x00[0xc];
    int m_unk0x0c; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004aeb10
int CLeaf0x004aeb10::Unk0x004aeb10(int p_unk1, int p_unk2)
{
    return (p_unk1 + p_unk2 + m_unk0x0c * 10) % m_unk0x0c;;
}

class CLeaf0x004af680 { // name guessed
public:
    void Unk0x004af680(int* p_unk); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x004af680
void CLeaf0x004af680::Unk0x004af680(int* p_unk)
{
    p_unk[0] = *(short*)this;
    p_unk[1] = *(short*)((char*)this + 2);
    p_unk[2] = *(short*)((char*)this + 4);;
}


class CLeaf0x004bf8f0 { // name guessed
public:
    void Unk0x004bf8f0(unsigned char p_unk1, unsigned char p_unk2); // name guessed

    char m_unk0x00[0x14];
    unsigned short m_unk0x14; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004bf8f0
void CLeaf0x004bf8f0::Unk0x004bf8f0(unsigned char p_unk1, unsigned char p_unk2)
{
    if (p_unk1) m_unk0x14 |= (unsigned short)(1 << p_unk2);
    else m_unk0x14 &= (unsigned short)~(1 << p_unk2);;
}


class CLeaf0x004c5830 { // name guessed
public:
    void Unk0x004c5830(CNode* p_unk); // name guessed

    int m_unk0x00; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004c5830
void CLeaf0x004c5830::Unk0x004c5830(CNode* p_unk)
{
    int next = p_unk->m_unk0x08;
    int prev = p_unk->m_unk0x04;
    if (next) ((CNode*)next)->m_unk0x04 = prev;
    if (prev) ((CNode*)prev)->m_unk0x08 = next;
    if (m_unk0x00 == (int)p_unk) m_unk0x00 = prev;;
}

class CLeaf0x004c5870 { // name guessed
public:
    CLeaf0x004c5870* Unk0x004c5870(CInt0* p_unk); // name guessed

    int m_unk0x00; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004c5870
CLeaf0x004c5870* CLeaf0x004c5870::Unk0x004c5870(CInt0* p_unk)
{
    m_unk0x00 = p_unk->m_unk0x00;;
    return this;
}

class CLeaf0x004c7860 { // name guessed
public:
    CLeaf0x004c7860* Unk0x004c7860(int p_unk1, int p_unk2); // name guessed

    char m_unk0x00[0x4];
    int m_unk0x04; // name guessed
    int m_unk0x08; // name guessed
    int m_unk0x0c; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004c7860
CLeaf0x004c7860* CLeaf0x004c7860::Unk0x004c7860(int p_unk1, int p_unk2)
{
    m_unk0x04 = 0;
    m_unk0x08 = p_unk2;
    m_unk0x0c = p_unk1;
    *(int*)this = 0x6134ac;;
    return this;
}


class CLeaf0x004c9a80 { // name guessed
public:
    CLeaf0x004c9a80* Unk0x004c9a80(); // name guessed

    int m_unk0x00; // name guessed
    int m_unk0x04; // name guessed
    char m_unk0x08[0x4];
    int m_unk0x0c; // name guessed
    int m_unk0x10; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004c9a80
CLeaf0x004c9a80* CLeaf0x004c9a80::Unk0x004c9a80()
{
    m_unk0x00 = 0;
    m_unk0x04 = 0;
    m_unk0x0c = 0;
    m_unk0x10 = 0;;
    return this;
}





class CLeaf0x004cd350 { // name guessed
public:
    void Unk0x004cd350(unsigned char p_unk); // name guessed

    char m_unk0x00[0xb4];
    int m_unk0xb4; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004cd350
void CLeaf0x004cd350::Unk0x004cd350(unsigned char p_unk)
{
    if (p_unk) m_unk0xb4++;
    else m_unk0xb4--;;
}

class CLeaf0x004cd3d0 { // name guessed
public:
    CLeaf0x004cd3d0* Unk0x004cd3d0(int p_unk); // name guessed

    char m_unk0x00[0x4];
    int m_unk0x04; // name guessed
    int m_unk0x08; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004cd3d0
CLeaf0x004cd3d0* CLeaf0x004cd3d0::Unk0x004cd3d0(int p_unk)
{
    m_unk0x04 = 5;
    *(int*)this = 0x613678;
    m_unk0x08 = p_unk;;
    return this;
}

class CLeaf0x004cec70 { // name guessed
public:
    float Unk0x004cec70(float p_unk); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x004cec70
float CLeaf0x004cec70::Unk0x004cec70(float p_unk)
{
    return p_unk * g_unk0x0060f610;;
}

class CLeaf0x004d1700 { // name guessed
public:
    CLeaf0x004d1700* Unk0x004d1700(int p_unk1, int p_unk2); // name guessed

    char m_unk0x00[0x4];
    int m_unk0x04; // name guessed
    int m_unk0x08; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004d1700
CLeaf0x004d1700* CLeaf0x004d1700::Unk0x004d1700(int p_unk1, int p_unk2)
{
    *(int*)this = 0x6137b8;
    m_unk0x04 = p_unk1;
    m_unk0x08 = p_unk2;;
    return this;
}

class CLeaf0x004d1850 { // name guessed
public:
    float Unk0x004d1850(); // name guessed

    char m_unk0x00[0x4];
    CIntC4* m_unk0x04; // name guessed
    int m_unk0x08; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004d1850
float CLeaf0x004d1850::Unk0x004d1850()
{
    return ((float*)((char*)m_unk0x04->m_unk0xc4 + 0x54))[m_unk0x08 * 35];;
}

class CLeaf0x004d1870 { // name guessed
public:
    float Unk0x004d1870(); // name guessed

    char m_unk0x00[0x4];
    CIntC4* m_unk0x04; // name guessed
    int m_unk0x08; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004d1870
float CLeaf0x004d1870::Unk0x004d1870()
{
    return ((float*)((char*)m_unk0x04->m_unk0xc4 + 0x5c))[m_unk0x08 * 35];;
}

class CLeaf0x004d1890 { // name guessed
public:
    int Unk0x004d1890(); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x004d1890
int CLeaf0x004d1890::Unk0x004d1890()
{
    return -1;;
}

class CLeaf0x004d18c0 { // name guessed
public:
    void Unk0x004d18c0(float p_unk); // name guessed

    char m_unk0x00[0x4];
    CIntC4* m_unk0x04; // name guessed
    int m_unk0x08; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004d18c0
void CLeaf0x004d18c0::Unk0x004d18c0(float p_unk)
{
    ((float*)((char*)m_unk0x04->m_unk0xc4 + 0x5c))[m_unk0x08 * 35] = p_unk;;
}

class CLeaf0x004d21d0 { // name guessed
public:
    CLeaf0x004d21d0* Unk0x004d21d0(int p_unk); // name guessed

    char m_unk0x00[0x4];
    int m_unk0x04; // name guessed
    int m_unk0x08; // name guessed
    int m_unk0x0c; // name guessed
    int m_unk0x10; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004d21d0
CLeaf0x004d21d0* CLeaf0x004d21d0::Unk0x004d21d0(int p_unk)
{
    m_unk0x08 = 0;
    m_unk0x0c = 0;
    m_unk0x10 = 0;
    *(int*)this = 0x613930;
    m_unk0x04 = p_unk;;
    return this;
}


class CLeaf0x004d3460 { // name guessed
public:
    CLeaf0x004d3460* Unk0x004d3460(); // name guessed

    int m_unk0x00; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004d3460
CLeaf0x004d3460* CLeaf0x004d3460::Unk0x004d3460()
{
    m_unk0x00 = -1;;
    return this;
}

class CLeaf0x004d7dc0 { // name guessed
public:
    CLeaf0x004d7dc0* Unk0x004d7dc0(); // name guessed

    char m_unk0x00[0x4];
    int m_unk0x04; // name guessed
    int m_unk0x08; // name guessed
    unsigned char m_unk0x0c; // name guessed
    unsigned char m_unk0x0d; // name guessed
    char m_unk0x0e[0x2];
    int m_unk0x10; // name guessed
    int m_unk0x14; // name guessed
    int m_unk0x18; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004d7dc0
CLeaf0x004d7dc0* CLeaf0x004d7dc0::Unk0x004d7dc0()
{
    m_unk0x04 = 0;
    m_unk0x08 = 1;
    m_unk0x0c = 0;
    m_unk0x0d = 0;
    m_unk0x10 = 0x64;
    m_unk0x14 = 0;
    m_unk0x18 = 0;
    *(int*)this = 0x613a74;;
    return this;
}




class CLeaf0x004e15c0 { // name guessed
public:
    CLeaf0x004e15c0* Unk0x004e15c0(unsigned char p_unk); // name guessed

    char m_unk0x00[0x4];
    unsigned char m_unk0x04; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004e15c0
CLeaf0x004e15c0* CLeaf0x004e15c0::Unk0x004e15c0(unsigned char p_unk)
{
    m_unk0x04 = p_unk;
    *(int*)this = 0x613c0c;;
    return this;
}

class CLeaf0x004e23e0 { // name guessed
public:
    CLeaf0x004e23e0* Unk0x004e23e0(); // name guessed

    char m_unk0x00[0x4];
    int m_unk0x04; // name guessed
    unsigned char m_unk0x08; // name guessed
    unsigned char m_unk0x09; // name guessed
    char m_unk0x0a[0xa];
    int m_unk0x14; // name guessed
    int m_unk0x18; // name guessed
    int m_unk0x1c; // name guessed
    int m_unk0x20; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004e23e0
CLeaf0x004e23e0* CLeaf0x004e23e0::Unk0x004e23e0()
{
    m_unk0x04 = 0;
    m_unk0x08 = 0;
    m_unk0x09 = 0;
    m_unk0x14 = 0;
    m_unk0x18 = 0;
    m_unk0x1c = 0;
    m_unk0x20 = 0;
    *(int*)this = 0x613c90;;
    return this;
}


class CLeaf0x004e7b20 { // name guessed
public:
    CLeaf0x004e7b20* Unk0x004e7b20(); // name guessed

    float m_unk0x00; // name guessed
    float m_unk0x04; // name guessed
    float m_unk0x08; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004e7b20
CLeaf0x004e7b20* CLeaf0x004e7b20::Unk0x004e7b20()
{
    m_unk0x00 = 1.0f;
    m_unk0x04 = 1.0f;
    m_unk0x08 = 1.0f;;
    return this;
}

class CLeaf0x004efe90 { // name guessed
public:
    void Unk0x004efe90(int p_unk1, CFloat50* p_unk2); // name guessed

    char m_unk0x00[0x14];
    float m_unk0x14; // name guessed
    float m_unk0x18; // name guessed
    unsigned char m_unk0x1c; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004efe90
void CLeaf0x004efe90::Unk0x004efe90(int p_unk1, CFloat50* p_unk2)
{
    float value = p_unk2->m_unk0x50;
    m_unk0x18 = value;
    if (!m_unk0x1c) m_unk0x14 = value;
    m_unk0x1c = 1;;
}


class CLeaf0x004f5950 { // name guessed
public:
    CLeaf0x004f5950* Unk0x004f5950(); // name guessed

    char m_unk0x00[0x4];
    int m_unk0x04; // name guessed
    int m_unk0x08; // name guessed
    int m_unk0x0c; // name guessed
    int m_unk0x10; // name guessed
    int m_unk0x14; // name guessed
    int m_unk0x18; // name guessed
    int m_unk0x1c; // name guessed
    int m_unk0x20; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004f5950
CLeaf0x004f5950* CLeaf0x004f5950::Unk0x004f5950()
{
    m_unk0x04 = 0;
    m_unk0x08 = 0;
    m_unk0x0c = 0;
    m_unk0x10 = 0;
    m_unk0x14 = 0;
    m_unk0x18 = 0;
    m_unk0x1c = 0;
    m_unk0x20 = 0;
    *(int*)this = 0x614694;;
    return this;
}



class CLeaf0x004fe7f0 { // name guessed
public:
    CLeaf0x004fe7f0* Unk0x004fe7f0(); // name guessed

    char m_unk0x00[0x4];
    int m_unk0x04; // name guessed
    int m_unk0x08; // name guessed
    int m_unk0x0c; // name guessed
    int m_unk0x10; // name guessed
    int m_unk0x14; // name guessed
    int m_unk0x18; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004fe7f0
CLeaf0x004fe7f0* CLeaf0x004fe7f0::Unk0x004fe7f0()
{
    m_unk0x04 = 0;
    m_unk0x08 = 0;
    m_unk0x0c = 0;
    m_unk0x10 = 0;
    m_unk0x14 = 0;
    m_unk0x18 = 0;
    *(int*)this = 0x614b54;;
    return this;
}

class CLeaf0x004fed40 { // name guessed
public:
    CLeaf0x004fed40* Unk0x004fed40(CInt0* p_unk1, int p_unk2, int p_unk3); // name guessed

    int m_unk0x00; // name guessed
    int m_unk0x04; // name guessed
    int m_unk0x08; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004fed40
CLeaf0x004fed40* CLeaf0x004fed40::Unk0x004fed40(CInt0* p_unk1, int p_unk2, int p_unk3)
{
    m_unk0x00 = p_unk1->m_unk0x00;
    m_unk0x04 = p_unk2;
    m_unk0x08 = p_unk3;;
    return this;
}



class CLeaf0x00502980 { // name guessed
public:
    CLeaf0x00502980* Unk0x00502980(int p_unk); // name guessed

    char m_unk0x00[0x4];
    int m_unk0x04; // name guessed
    int m_unk0x08; // name guessed
    unsigned char m_unk0x0c; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00502980
CLeaf0x00502980* CLeaf0x00502980::Unk0x00502980(int p_unk)
{
    m_unk0x04 = 0;
    m_unk0x08 = p_unk;
    m_unk0x0c = 0;
    *(int*)this = 0x614dc0;;
    return this;
}

class CLeaf0x00506b90 { // name guessed
public:
    void Unk0x00506b90(unsigned char p_unk); // name guessed

    char m_unk0x00[0x1d4];
    unsigned char m_unk0x1d4; // name guessed
    char m_unk0x1d5[0x14];
    unsigned char m_unk0x1e9; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00506b90
void CLeaf0x00506b90::Unk0x00506b90(unsigned char p_unk)
{
    if (m_unk0x1e9 != p_unk) { m_unk0x1e9 = p_unk;
    m_unk0x1d4 = 1;
    };
}




class CLeaf0x005105c0 { // name guessed
public:
    void Unk0x005105c0(int p_unk1, unsigned char p_unk2); // name guessed

    char m_unk0x00[0x308];
    unsigned char m_unk0x308; // name guessed
    char m_unk0x309[0x3];
    int m_unk0x30c; // name guessed
    unsigned char m_unk0x310; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x005105c0
void CLeaf0x005105c0::Unk0x005105c0(int p_unk1, unsigned char p_unk2)
{
    m_unk0x30c = p_unk1;
    m_unk0x310 = p_unk2;
    m_unk0x308 = 1;;
}



class CLeaf0x00519b70 { // name guessed
public:
    CLeaf0x00519b70* Unk0x00519b70(); // name guessed

    unsigned char m_unk0x00; // name guessed
    char m_unk0x01[0x3];
    int m_unk0x04; // name guessed
    int m_unk0x08; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00519b70
CLeaf0x00519b70* CLeaf0x00519b70::Unk0x00519b70()
{
    m_unk0x00 = 1;
    m_unk0x04 = g_unk0x00615418;
    m_unk0x08 = g_unk0x0061541c;;
    return this;
}

class CLeaf0x0051c7a0 { // name guessed
public:
    CLeaf0x0051c7a0* Unk0x0051c7a0(); // name guessed

    char m_unk0x00[0x4];
    int m_unk0x04; // name guessed
    int m_unk0x08; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x0051c7a0
CLeaf0x0051c7a0* CLeaf0x0051c7a0::Unk0x0051c7a0()
{
    m_unk0x04 = 0;
    *(int*)this = 0x615594;
    m_unk0x08 = -1;;
    return this;
}



class CLeaf0x00531fb0 { // name guessed
public:
    CLeaf0x00531fb0* Unk0x00531fb0(); // name guessed

    unsigned char m_unk0x00; // name guessed
    char m_unk0x01[0x3];
    int m_unk0x04; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00531fb0
CLeaf0x00531fb0* CLeaf0x00531fb0::Unk0x00531fb0()
{
    m_unk0x00 = 1;
    m_unk0x04 = -1;;
    return this;
}



class CLeaf0x00550f10 { // name guessed
public:
    void Unk0x00550f10(); // name guessed

    char m_unk0x00[0x34];
    CInt4c* m_unk0x34; // name guessed
    char m_unk0x38[0x854];
    unsigned char m_unk0x88c; // name guessed
    unsigned char m_unk0x88d; // name guessed
    char m_unk0x88e[0x2];
    int m_unk0x890; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00550f10
void CLeaf0x00550f10::Unk0x00550f10()
{
    if (m_unk0x88d && m_unk0x34->m_unk0x4c > m_unk0x890) m_unk0x88c = 0;;
}



class CLeaf0x00485990 { // name guessed
public:
    CLeaf0x00485990* Unk0x00485990(); // name guessed

    int m_unk0x00; // name guessed
    unsigned char m_unk0x04; // name guessed
    char m_unk0x05[0x3];
    int m_unk0x08; // name guessed
    int m_unk0x0c; // name guessed
    int m_unk0x10; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00485990
CLeaf0x00485990* CLeaf0x00485990::Unk0x00485990()
{
    m_unk0x00 = 0;
    m_unk0x04 = 0;
    m_unk0x08 = 0;
    m_unk0x0c = 0;
    m_unk0x10 = 0;;
    return this;
}

class CLeaf0x00481750 { // name guessed
public:
    CLeaf0x00481750* Unk0x00481750(); // name guessed

    int m_unk0x00; // name guessed
    int m_unk0x04; // name guessed
    int m_unk0x08; // name guessed
    int m_unk0x0c; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00481750
CLeaf0x00481750* CLeaf0x00481750::Unk0x00481750()
{
    m_unk0x00 = 0;
    m_unk0x04 = 0;
    m_unk0x08 = 0;
    m_unk0x0c = 0;
    return this;
}

class CLeaf0x00439ae0 { // name guessed
public:
    CLeaf0x00439ae0* Unk0x00439ae0(int p_unk); // name guessed

    char m_unk0x00[0x4];
    int m_unk0x04; // name guessed
    int m_unk0x08; // name guessed
    int m_unk0x0c; // name guessed
    int m_unk0x10; // name guessed
    int m_unk0x14; // name guessed
    int m_unk0x18; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00439ae0
CLeaf0x00439ae0* CLeaf0x00439ae0::Unk0x00439ae0(int p_unk)
{
    m_unk0x04 = 0;
    m_unk0x08 = 0;
    m_unk0x0c = 0;
    m_unk0x10 = 0;
    m_unk0x14 = 0;
    m_unk0x18 = p_unk;
    *(int*)this = 0x60fba0;;
    return this;
}



class CLeaf0x00490050 { // name guessed
public:
    CLeaf0x00490050* Unk0x00490050(CRefCounted* p_unk); // name guessed

    CRefCounted* m_unk0x00; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00490050
CLeaf0x00490050* CLeaf0x00490050::Unk0x00490050(CRefCounted* p_unk)
{
    m_unk0x00 = p_unk;
    if (p_unk) p_unk->m_unk0x04++;;
    return this;
}


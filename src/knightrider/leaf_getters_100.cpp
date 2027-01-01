// Small leaf functions. Class names are ours, marked guessed; all
// function names and members are ours, marked guessed.

int g_unk0x00659200;

// GLOBAL: KNIGHTRIDER 0x0065aaf8
int g_unk0x0065aaf8;

// GLOBAL: KNIGHTRIDER 0x0065aafc
int g_unk0x0065aafc;

extern int g_unk0x00675744;

// GLOBAL: KNIGHTRIDER 0x00675760
int g_unk0x00675760;

// GLOBAL: KNIGHTRIDER 0x00675764
int g_unk0x00675764;

struct CIntA0;
struct CInt30;
struct CInt0;
struct CByteC;
struct CInt98;
struct CWord2;
struct CInt8;
struct CInt8_3ac;
struct CInt4;
struct CPtr0_8;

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

struct CArg8_3ac { // name guessed
    char m_unk0x00[0x08];
    CInt8_3ac* m_unk0x08; // name guessed
};

struct CPtr30 { // name guessed
    char m_unk0x00[0x30];
    int* m_unk0x30; // name guessed
};

struct CFloat3c8 { // name guessed
    char m_unk0x00[0x3c8];
    float m_unk0x3c8; // name guessed
};

struct CArg8_3c8 { // name guessed
    char m_unk0x00[0x08];
    CFloat3c8* m_unk0x08; // name guessed
};

struct CPtr0 { // name guessed
    CInt4* m_unk0x00; // name guessed
};

struct CInt8_3ac { // name guessed
    char m_unk0x00[0x3ac];
    CIntA0* m_unk0x3ac; // name guessed
};

struct CIntA0 { // name guessed
    char m_unk0x00[0xa0];
    int m_unk0xa0; // name guessed
};

struct CIntA4 { // name guessed
    char m_unk0x00[0xa4];
    CInt30* m_unk0xa4; // name guessed
};

struct CInt30 { // name guessed
    char m_unk0x00[0x30];
    int m_unk0x30; // name guessed
};

struct CIntDc { // name guessed
    char m_unk0x00[0xdc];
    CInt8* m_unk0xdc; // name guessed
};

struct CInt8c { // name guessed
    char m_unk0x00[0x8c];
    CPtr0_8* m_unk0x8c; // name guessed
};

struct CPtr0_8 { // name guessed
    CInt8* m_unk0x00; // name guessed
};

struct CInt0 { // name guessed
    int m_unk0x00; // name guessed
};

struct CInt38c { // name guessed
    char m_unk0x00[0x38c];
    int m_unk0x38c; // name guessed
};

struct CInt44 { // name guessed
    char m_unk0x00[0x44];
    CByteC* m_unk0x44; // name guessed
};

struct CByteC { // name guessed
    char m_unk0x00[0x0c];
    unsigned char m_unk0x0c; // name guessed
};

struct CIntC_98 { // name guessed
    char m_unk0x00[0x0c];
    CInt98* m_unk0x0c; // name guessed
};

struct CInt98 { // name guessed
    char m_unk0x00[0x98];
    int m_unk0x98; // name guessed
};

struct CWord2 { // name guessed
    char m_unk0x00[0x02];
    unsigned short m_unk0x02; // name guessed
};

struct CByte18 { // name guessed
    char m_unk0x00[0x0c];
    int m_unk0x0c; // name guessed
    int m_unk0x10; // name guessed
    int m_unk0x14; // name guessed
    unsigned char m_unk0x18; // name guessed
    unsigned char m_unk0x19; // name guessed
};

struct CInt8_3c8 { // name guessed
    char m_unk0x00[0x08];
    float m_unk0x3c8; // name guessed
};




class CLeaf0x00417bb0 { // name guessed
public:
    void Unk0x00417bb0(CArg8_3ac* p_unk); // name guessed

    char m_unk0x00[0x120];
    int m_unk0x120; // name guessed
    char m_unk0x124[0x1c];
    int m_unk0x140; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00417bb0
void CLeaf0x00417bb0::Unk0x00417bb0(CArg8_3ac* p_unk)
{
    m_unk0x120 = p_unk->m_unk0x08->m_unk0x3ac->m_unk0xa0;
    m_unk0x140 = 0;;
}

class CLeaf0x004196e0 { // name guessed
public:
    void Unk0x004196e0(int p_unk); // name guessed

    char m_unk0x00[0x2ac];
    int m_unk0x2ac; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004196e0
void CLeaf0x004196e0::Unk0x004196e0(int p_unk)
{
    m_unk0x2ac = 0;;
}





class CLeaf0x004321e0 { // name guessed
public:
    float Unk0x004321e0(CArg8_3c8* p_unk); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x004321e0
float CLeaf0x004321e0::Unk0x004321e0(CArg8_3c8* p_unk)
{
    return p_unk->m_unk0x08->m_unk0x3c8;;
}



class CLeaf0x00436cf0 { // name guessed
public:
    void Unk0x00436cf0(); // name guessed

    char m_unk0x00[0xc8];
    unsigned char m_unk0xc8; // name guessed
    char m_unk0xc9[0xb];
    int m_unk0xd4; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00436cf0
void CLeaf0x00436cf0::Unk0x00436cf0()
{
    if (!m_unk0xc8) { m_unk0xd4 = 0;
    m_unk0xc8 = 1;
    };
}

class CLeaf0x00436d10 { // name guessed
public:
    void Unk0x00436d10(); // name guessed

    char m_unk0x00[0xc8];
    unsigned char m_unk0xc8; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00436d10
void CLeaf0x00436d10::Unk0x00436d10()
{
    if (m_unk0xc8) m_unk0xc8 = 0;;
}

class CLeaf0x004397d0 { // name guessed
public:
    void Unk0x004397d0(); // name guessed

    char m_unk0x00[0x5];
    unsigned char m_unk0x05; // name guessed
    char m_unk0x06[0x2f];
    unsigned char m_unk0x35; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004397d0
void CLeaf0x004397d0::Unk0x004397d0()
{
    m_unk0x05 = 1;
    m_unk0x35 = 1;;
}




class CLeaf0x00481e50 { // name guessed
public:
    int Unk0x00481e50(); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x00481e50
int CLeaf0x00481e50::Unk0x00481e50()
{
    int count = 0;
    for (int* p = (int*)((char*)this + 0x31c);
    count < 0x20;
    p += 4) { if (*p == 0) return count;
    count++;
    } return -1;;
}


class CLeaf0x004a5140 { // name guessed
public:
    void Unk0x004a5140(int p_unk); // name guessed

    char m_unk0x00[0x4c];
    int m_unk0x4c; // name guessed
    char m_unk0x50[0x1];
    unsigned char m_unk0x51; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004a5140
void CLeaf0x004a5140::Unk0x004a5140(int p_unk)
{
    if (m_unk0x4c != p_unk) { m_unk0x4c = p_unk;
    m_unk0x51 = 1;
    };
}

class CLeaf0x004a5160 { // name guessed
public:
    void Unk0x004a5160(unsigned char p_unk); // name guessed

    char m_unk0x00[0x50];
    unsigned char m_unk0x50; // name guessed
    unsigned char m_unk0x51; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004a5160
void CLeaf0x004a5160::Unk0x004a5160(unsigned char p_unk)
{
    if (m_unk0x50 != p_unk) { m_unk0x50 = p_unk;
    m_unk0x51 = 1;
    };
}


class CFixedProperty {
public:
    void* m_unk0x00;
    int m_refs; // 0x04
};

// The counted pointer of davi_rc_ptr.h, as far as used here. The function below returns one by value.
template <class T>
class CDaviRCPtr;

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    CDaviRCPtr(const CDaviRCPtr<CFixedProperty>& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->m_refs++;
        }
    }

    CFixedProperty* m_object; // 0x00
};

class CLeaf0x004a8090 { // name guessed
public:
    CDaviRCPtr<CFixedProperty> Unk0x004a8090(int p_unk); // name guessed

    char m_unk0x00[0x2c];
    CDaviRCPtr<CFixedProperty> m_unk0x2c[1]; // name guessed; how many there are is not known
};

// FUNCTION: KNIGHTRIDER 0x004a8090
CDaviRCPtr<CFixedProperty> CLeaf0x004a8090::Unk0x004a8090(int p_unk)
{
    return m_unk0x2c[p_unk];
}

class CLeaf0x004a9840 { // name guessed
public:
    void Unk0x004a9840(); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x004a9840
void CLeaf0x004a9840::Unk0x004a9840()
{
    g_unk0x0065aaf8 = (int)&g_unk0x0065aafc;;
}

class CLeaf0x004aa1a0 { // name guessed
public:
    int Unk0x004aa1a0(); // name guessed

    char m_unk0x00[0x24];
    CPtr0* m_unk0x24; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004aa1a0
int CLeaf0x004aa1a0::Unk0x004aa1a0()
{
    return m_unk0x24->m_unk0x00 ? m_unk0x24->m_unk0x00->m_unk0x04 : 0;;
}

class CLeaf0x004aac50 { // name guessed
public:
    void Unk0x004aac50(int p_unk); // name guessed

    char m_unk0x00[0x19c];
    int m_unk0x19c; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004aac50
void CLeaf0x004aac50::Unk0x004aac50(int p_unk)
{
    if (p_unk == 0 || p_unk == 1 || p_unk == 2) m_unk0x19c = p_unk;;
}


class CLeaf0x004b4010 { // name guessed
public:
    int Unk0x004b4010(int p_unk); // name guessed

    char m_unk0x00[0x4];
    int m_unk0x04; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004b4010
int CLeaf0x004b4010::Unk0x004b4010(int p_unk)
{
    int value = p_unk - m_unk0x04;
    int offset = value < m_unk0x04 ? m_unk0x04 : value;
    int result = m_unk0x04 + offset;
    return result > 0xfffffff ? 0xfffffff : result;;
}



class CLeaf0x004b84f0 { // name guessed
public:
    void Unk0x004b84f0(CByte18* p_unk); // name guessed

    char m_unk0x00[0xc];
    int m_unk0x0c; // name guessed
    int m_unk0x10; // name guessed
    int m_unk0x14; // name guessed
    unsigned char m_unk0x18; // name guessed
    unsigned char m_unk0x19; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004b84f0
void CLeaf0x004b84f0::Unk0x004b84f0(CByte18* p_unk)
{
    m_unk0x0c = p_unk->m_unk0x0c;
    m_unk0x10 = p_unk->m_unk0x10;
    m_unk0x14 = p_unk->m_unk0x14;
    m_unk0x18 = p_unk->m_unk0x18;
    m_unk0x19 = p_unk->m_unk0x19;;
}




class CLeaf0x004c0d20 { // name guessed
public:
    bool Unk0x004c0d20(int p_unk); // name guessed

    char m_unk0x00[0x104];
    int m_unk0x104; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004c0d20
bool CLeaf0x004c0d20::Unk0x004c0d20(int p_unk)
{
    return p_unk >= 0 && p_unk < m_unk0x104 ? true : false;;
}

class CLeaf0x004d7070 { // name guessed
public:
    bool Unk0x004d7070(int p_unk); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x004d7070
bool CLeaf0x004d7070::Unk0x004d7070(int p_unk)
{
    return p_unk >= 0 && p_unk <= 3 ? true : false;;
}

class CLeaf0x004d73e0 { // name guessed
public:
    bool Unk0x004d73e0(int p_unk); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x004d73e0
bool CLeaf0x004d73e0::Unk0x004d73e0(int p_unk)
{
    return p_unk >= 0 && p_unk <= 0xd ? true : false;;
}






















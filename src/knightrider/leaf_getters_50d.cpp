// Small leaf functions. Class names are ours, marked guessed; all
// function names and members are ours, marked guessed. Layouts are
// only as far as each function shows them.

#include <math.h>
#include "davi_string.h"

// GLOBAL: KNIGHTRIDER 0x006591f8
int g_unk0x006591f8[16];


class CLeaf0x00408250 { // name guessed
public:
    void Unk0x00408250(); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x00408250
void CLeaf0x00408250::Unk0x00408250() {
    int* p = g_unk0x006591f8;
    for (int n = 4; n; --n) { *p = 0; *(p + 1) = 0; *(p + 2) = 0; *(p + 3) = 0; p += 4; }
}


class CLeaf0x00422820 { // name guessed
public:
    int Unk0x00422820(void* p_unk); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x00422820
int CLeaf0x00422820::Unk0x00422820(void* p_unk) {
    int result = 0;
    if (p_unk) { int* value = (int*)((char*)p_unk + 0x30); if (*value) result = *value; }
    return result;
}


class CLeaf0x004ad4e0 { // name guessed
public:
    bool Unk0x004ad4e0(int p_unk1, int p_unk2); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x004ad4e0
bool CLeaf0x004ad4e0::Unk0x004ad4e0(int p_unk1, int p_unk2) {
    return p_unk2 <= 3;
}


class CLeaf0x004cd340 { // name guessed
public:
    int Unk0x004cd340(); // name guessed

    char m_unk0x00[0xc];
    int* m_unk0x0c; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004cd340
int CLeaf0x004cd340::Unk0x004cd340() {
    int result = 0;
    int* p = m_unk0x0c;
    if (p) result = ((int*)((char*)p + 0x8c))[0];
    return result;
}


class CLeaf0x004c0540 { // name guessed
public:
    bool Unk0x004c0540(); // name guessed

    char m_unk0x00[8];
    unsigned char m_unk0x08; // name guessed
    char m_unk0x09[2];
    unsigned char m_unk0x0b; // name guessed
    char m_unk0x0c[4];
    int m_unk0x10; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004c0540
bool CLeaf0x004c0540::Unk0x004c0540() {
    return m_unk0x08 && m_unk0x10 != -1 && m_unk0x0b;
}


class CLeaf0x004f0090 { // name guessed
public:
    bool Unk0x004f0090(); // name guessed

    char m_unk0x00[0x1d];
    unsigned char m_unk0x1d; // name guessed
    char m_unk0x1e;
    unsigned char m_unk0x1f; // name guessed
    char m_unk0x20[0x14];
    int m_unk0x34; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004f0090
bool CLeaf0x004f0090::Unk0x004f0090() {
    return !m_unk0x1f && m_unk0x1d && m_unk0x34;
}


class CLeaf0x004f79b0 { // name guessed
public:
    void Unk0x004f79b0(); // name guessed

    char m_unk0x00[8];
    float m_unk0x08; // name guessed
    float m_unk0x0c; // name guessed
    float m_unk0x10; // name guessed
    float m_unk0x14; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004f79b0
void CLeaf0x004f79b0::Unk0x004f79b0() {
    m_unk0x0c = m_unk0x08 * m_unk0x08;
    m_unk0x14 = cos(m_unk0x10) * cos(m_unk0x10);
}


class CLeaf0x004d4460 { // name guessed
public:
    void Unk0x004d4460(); // name guessed

    char m_unk0x00[4];
    DaviString m_unk0x04; // name guessed
    char m_unk0x08[0x14];
    DaviString m_unk0x1c; // name guessed
    DaviString m_unk0x20; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004d4460
void CLeaf0x004d4460::Unk0x004d4460() {
    m_unk0x20.~DaviString();
    m_unk0x1c.~DaviString();
    m_unk0x04.~DaviString();
}


class CLeaf0x004d1d50 { // name guessed
public:
    void Unk0x004d1d50(); // name guessed

    char m_unk0x00[4];
    DaviString m_unk0x04; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004d1d50
void CLeaf0x004d1d50::Unk0x004d1d50() {
    m_unk0x04.~DaviString();
}


class CLeaf0x004de9f0 { // name guessed
public:
    CLeaf0x004de9f0* Unk0x004de9f0(); // name guessed

    DaviString m_unk0x00; // name guessed
    unsigned char m_unk0x04; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004de9f0
CLeaf0x004de9f0* CLeaf0x004de9f0::Unk0x004de9f0() {
    ((DaviString*)this)->DaviString::DaviString();
    m_unk0x04 = 0x2c;
    return this;
}


class CLeaf0x004ecbe0 { // name guessed
public:
    CLeaf0x004ecbe0* Unk0x004ecbe0(); // name guessed

    DaviString m_unk0x00; // name guessed
    float m_unk0x04; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004ecbe0
CLeaf0x004ecbe0* CLeaf0x004ecbe0::Unk0x004ecbe0() {
    ((DaviString*)this)->DaviString::DaviString();
    m_unk0x04 = 20.0f;
    return this;
}


// FUNCTION: KNIGHTRIDER 0x0040ac30
int Unk0x0040ac30(int p_unk1, int* p_unk2) {
    int value = *p_unk2;
    if (value > p_unk1) return -1;
    return value < p_unk1;
}


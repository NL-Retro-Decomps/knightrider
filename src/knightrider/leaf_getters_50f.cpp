// Small leaf functions. Class names are ours, marked guessed; all
// function names and members are ours, marked guessed. Layouts are
// only as far as each function shows them.

#include "davi_string.h"

extern int g_unk0x006593a0;
extern int g_unk0x006593a4;
extern int g_unk0x006593a8;
bool Unk0x0054d990();
bool Unk0x00432cd0();
class CUnk0x00510320 { public: int Unk0x00510320(); };
class CUnkCallee0x00489640 { public: void Unk0x00489640(); };
class CUnkCallee0x004c7580 { public: void Unk0x004c7580(); };
class CUnkCallee0x00488630 { public: void Unk0x00488630(const DaviString* p_unk); };


class CLeaf0x00421ca0 { // name guessed
public:
    unsigned char Unk0x00421ca0(unsigned char p_unk1, unsigned char* p_unk2); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x00421ca0
unsigned char CLeaf0x00421ca0::Unk0x00421ca0(unsigned char p_unk1, unsigned char* p_unk2) {
    unsigned char value;
    if (p_unk1) { value = *p_unk2; *p_unk2 = 1; if (!value) return 1; }
    else *p_unk2 = 0;
    return 0;
}


class CLeaf0x00431aa0 { // name guessed
public:
    void Unk0x00431aa0(const DaviString& p_unk); // name guessed

    char m_unk0x00[0x5c];
    DaviString m_unk0x5c; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00431aa0
void CLeaf0x00431aa0::Unk0x00431aa0(const DaviString& p_unk) {
    m_unk0x5c = p_unk;
}


class CLeaf0x0040ddb0 { // name guessed
public:
    void Unk0x004be9c0(int p_unk1, void* p_unk2, int p_unk3); // name guessed
    void Unk0x0040ddb0(void* p_unk, int p_unk2); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x0040ddb0
void CLeaf0x0040ddb0::Unk0x0040ddb0(void* p_unk, int p_unk2) {
    Unk0x004be9c0(5, p_unk, 1);
}


class CLeaf0x00411150 { // name guessed
public:
    void Unk0x004be9c0(int p_unk1, void* p_unk2, int p_unk3); // name guessed
    void Unk0x00411150(void* p_unk, int p_unk2); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x00411150
void CLeaf0x00411150::Unk0x00411150(void* p_unk, int p_unk2) {
    Unk0x004be9c0(10, p_unk, 1);
}


class CLeaf0x00414f10 { // name guessed
public:
    void Unk0x004be9c0(int p_unk1, void* p_unk2, int p_unk3); // name guessed
    void Unk0x00414f10(void* p_unk, int p_unk2); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x00414f10
void CLeaf0x00414f10::Unk0x00414f10(void* p_unk, int p_unk2) {
    Unk0x004be9c0(16, p_unk, 1);
}


class CLeaf0x004229c0 { // name guessed
public:
    unsigned char Unk0x004229c0(); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x004229c0
unsigned char CLeaf0x004229c0::Unk0x004229c0() {
    return ((CUnk0x00510320*)this)->Unk0x00510320() | 0x10;
}


class CLeaf0x00430460 { // name guessed
public:
    unsigned char Unk0x00430460(); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x00430460
unsigned char CLeaf0x00430460::Unk0x00430460() {
    return ((CUnk0x00510320*)this)->Unk0x00510320() | 8;
}


class CLeaf0x004329f0 { // name guessed
public:
    int Unk0x004329f0(); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x004329f0
int CLeaf0x004329f0::Unk0x004329f0() {
    Unk0x0054d990(); return 0;
}


class CLeaf0x00421e00 { // name guessed
public:
    void Unk0x00421dc0(void* p_unk); // name guessed
    void Unk0x00421e00(); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x00421e00
void CLeaf0x00421e00::Unk0x00421e00() {
    Unk0x00421dc0((void*)((char*)this + 0x1c));
}


class CLeaf0x00423af0 { // name guessed
public:
    void Unk0x00423af0(int p_unk); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x00423af0
void CLeaf0x00423af0::Unk0x00423af0(int p_unk) {
    reinterpret_cast<CUnkCallee0x00489640*>((char*)this + 0x34)->Unk0x00489640();
}


class CLeaf0x00415b00 { // name guessed
public:
    void Unk0x00415b00(void* p_unk); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x00415b00
void CLeaf0x00415b00::Unk0x00415b00(void* p_unk) {
    reinterpret_cast<CUnkCallee0x004c7580*>((char*)((int*)((char*)p_unk + 8))[0] + 0x7c)->Unk0x004c7580();
}


// FUNCTION: KNIGHTRIDER 0x00432a80
void Unk0x00432a80() {
    ::operator delete((void*)g_unk0x006593a0);
    g_unk0x006593a8 = 0;
    g_unk0x006593a4 = 0;
    g_unk0x006593a0 = 0;
}


// FUNCTION: KNIGHTRIDER 0x00432cb0
bool Unk0x00432cb0() {
    if (Unk0x00432cd0()) return 1;
    return Unk0x0054d990();
}


class CUnkTarget0x0041de70 { public: virtual void Unk0x0041de70_dummy(); virtual void Unk0x0041de70(void* p_unk); };
class CUnkStateTarget { // name guessed
public:
    void Unk0x0041de70(void* p_unk); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x0041de70
void CUnkStateTarget::Unk0x0041de70(void* p_unk) {
    ((CUnkTarget0x0041de70*)this)->Unk0x0041de70(p_unk);
}


class CUnkTarget0x0041b580 { public: virtual void Dummy0(); virtual void Dummy1(); virtual void Dummy2(); virtual void Dummy3(); virtual void Dummy4(); virtual void Dummy5(); virtual void Dummy6(); virtual void Dummy7(); virtual void Dummy8(); virtual void Dummy9(); virtual void Dummy10(); virtual void Dummy11(); virtual void Dummy12(); virtual void Dummy13(); virtual void Dummy14(); virtual void Dummy15(); virtual void Dummy16(); virtual void Dummy17(); virtual void Dummy18(); virtual void Dummy19(); virtual void Dummy20(); virtual void Dummy21(); virtual void Dummy22(); virtual void Dummy23(); virtual void Dummy24(); virtual void Dummy25(); virtual void Dummy26(); virtual void Dummy27(); virtual void Dummy28(); virtual void Dummy29(); virtual void Dummy30(); virtual void Dummy31(); virtual void Dummy32(); virtual void Dummy33(); virtual void Dummy34(); virtual void Unk0x0041b580(int p_unk); };
class CLeaf0x0041b580 { // name guessed
public:
    void Unk0x0041b580(); // name guessed

    char m_unk0x00[0x2fc];
    int m_unk0x2fc; // name guessed
    int m_unk0x300; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x0041b580
void CLeaf0x0041b580::Unk0x0041b580() {
    m_unk0x300 = 0;
    m_unk0x2fc = 0;
    ((CUnkTarget0x0041b580*)this)->Unk0x0041b580(1);
}


class CLeaf0x00420e00 { // name guessed
public:
    void Unk0x00420e00(const DaviString& p_unk); // name guessed

    char m_unk0x00[0x14];
    unsigned char m_unk0x14; // name guessed
    DaviString m_unk0x18; // name guessed
    char m_unk0x1c[4];
};

// FUNCTION: KNIGHTRIDER 0x00420e00
void CLeaf0x00420e00::Unk0x00420e00(const DaviString& p_unk) {
    if (m_unk0x14) reinterpret_cast<CUnkCallee0x00488630*>((char*)this + 0x1c)->Unk0x00488630(&p_unk);
    else m_unk0x18 = p_unk;
}

class CUnk0x0043fd30 { // name guessed
public:
    void Unk0x0043fd30(const DaviString& p_value);

    char m_unk0x00[0x1c];
    DaviString m_unk0x1c; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x0043fd30
void CUnk0x0043fd30::Unk0x0043fd30(const DaviString& p_value)
{
    m_unk0x1c = p_value;
}

class CUnk0x0052be00 { // name guessed
public:
    void Unk0x0052be00(const DaviString& p_value);

    char m_unk0x00[0xf8];
    DaviString m_unk0xf8; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x0052be00
void CUnk0x0052be00::Unk0x0052be00(const DaviString& p_value)
{
    m_unk0xf8 = p_value;
}

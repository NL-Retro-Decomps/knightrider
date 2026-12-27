// Small functions that only call others: or with their own arguments.
// All names are ours and the types of the arguments are not known.

#include <stddef.h>





class CUnk0x004d2870 {
public:
    virtual ~CUnk0x004d2870();
};

// GLOBAL: KNIGHTRIDER 0x0065b5f4
// g_unk0x0065b5f4
CUnk0x004d2870* g_unk0x0065b5f4;

class CUnk0x004ddfc0 {
public:
    virtual ~CUnk0x004ddfc0();
};

// GLOBAL: KNIGHTRIDER 0x0065b624
// g_unk0x0065b624
CUnk0x004ddfc0* g_unk0x0065b624;

class CUnk0x00430770 {
public:
    void Unk0x00430770(int p_unk0, int p_unk1);
    void Unk0x004b7740(int p_unk0, int p_unk1);
};

// FUNCTION: KNIGHTRIDER 0x00430770
void CUnk0x00430770::Unk0x00430770(int p_unk0, int p_unk1)
{
    Unk0x004b7740(p_unk0, p_unk1);
}

class CUnk0x004cd390 {
public:
    void Unk0x004cd390(int p_unk0, int p_unk1);
    void Unk0x004cc7e0(int p_unk0, int p_unk1);
};

// FUNCTION: KNIGHTRIDER 0x004cd390
void CUnk0x004cd390::Unk0x004cd390(int p_unk0, int p_unk1)
{
    Unk0x004cc7e0(p_unk0, p_unk1);
}

class CUnk0x004e7e80 {
public:
    void Unk0x004e7e80(int p_unk0, int p_unk1);
    void Unk0x004b5060(int p_unk0, int p_unk1);
};

// FUNCTION: KNIGHTRIDER 0x004e7e80
void CUnk0x004e7e80::Unk0x004e7e80(int p_unk0, int p_unk1)
{
    Unk0x004b5060(p_unk0, p_unk1);
}

class CUnk0x0053c130 {
public:
    void Unk0x0053c130(int p_unk0, int p_unk1);
    void Unk0x0040d690(int p_unk0, int p_unk1);
};

// FUNCTION: KNIGHTRIDER 0x0053c130
void CUnk0x0053c130::Unk0x0053c130(int p_unk0, int p_unk1)
{
    Unk0x0040d690(p_unk0, p_unk1);
}

// FUNCTION: KNIGHTRIDER 0x004d2870
void Unk0x004d2870()
{
    if (g_unk0x0065b5f4) {
        delete g_unk0x0065b5f4;
        g_unk0x0065b5f4 = NULL;
    }
}

// FUNCTION: KNIGHTRIDER 0x004ddfc0
void Unk0x004ddfc0()
{
    if (g_unk0x0065b624) {
        delete g_unk0x0065b624;
        g_unk0x0065b624 = NULL;
    }
}

// FUNCTION: KNIGHTRIDER 0x004d3fa0
CUnk0x004d2870* Unk0x004d3fa0()
{
    return g_unk0x0065b5f4;
}

// FUNCTION: KNIGHTRIDER 0x004d3fa0
CUnk0x004d2870* Unk0x004d3fa0()
{
    return g_unk0x0065b5f4;
}

// Small methods of classes whose names are not known. The names are ours.

#include "davi_string.h"

class CUnk0x005339d0 {
public:
    void Unk0x005339d0(DaviString p_value);

    char m_unk0x00[0x30];
    DaviString m_unk0x30;
};

// FUNCTION: KNIGHTRIDER 0x005339d0
void CUnk0x005339d0::Unk0x005339d0(DaviString p_value)
{
    m_unk0x30 = p_value;
}

class CUnk0x0050a360 {
public:
    void Unk0x0050a360(const DaviString& p_name, int p_value);

    char m_unk0x000[0x294];
    int m_unk0x294;
    char m_unk0x298[0xc];
    DaviString m_unk0x2a4;
};

// FUNCTION: KNIGHTRIDER 0x0050a360
void CUnk0x0050a360::Unk0x0050a360(const DaviString& p_name, int p_value)
{
    m_unk0x2a4 = p_name;
    m_unk0x294 = p_value;
}

struct CUnk0x0051e390Entry {
    int m_unk0x00;
    int m_unk0x04;
};

struct CUnkNumbered;

class CUnkNumberedList {
public:
    int Unk0x0051e390(int p_key);
    CUnkNumbered* Unk0x0051e210(int p_key);
};

// FUNCTION: KNIGHTRIDER 0x0051e390
int CUnkNumberedList::Unk0x0051e390(int p_key)
{
    CUnk0x0051e390Entry* entry = reinterpret_cast<CUnk0x0051e390Entry*>(Unk0x0051e210(p_key));
    if (entry) {
        return entry->m_unk0x04;
    }
    return 0;
}

class CLeaf0x004ffb50 {
public:
    void Unk0x004ffb50();
};

class CUnk0x0050a790 {
public:
    void Unk0x0050a790(bool p_on);

    char m_unk0x000[0xd0];
    CLeaf0x004ffb50* m_unk0xd0;
    char m_unk0x0d4[0x298 - 0xd4];
    bool m_unk0x298;
};

// FUNCTION: KNIGHTRIDER 0x0050a790
void CUnk0x0050a790::Unk0x0050a790(bool p_on)
{
    m_unk0x298 = p_on;
    if (!p_on) {
        m_unk0xd0->Unk0x004ffb50();
    }
}

struct CUnkNamedValue0x004fb390 {
    CUnkNamedValue0x004fb390(const CUnkNamedValue0x004fb390& p_other);

    DaviString m_name;
    int m_value;
};

// FUNCTION: KNIGHTRIDER 0x004fb390
CUnkNamedValue0x004fb390::CUnkNamedValue0x004fb390(const CUnkNamedValue0x004fb390& p_other)
    : m_name(p_other.m_name), m_value(p_other.m_value)
{
}

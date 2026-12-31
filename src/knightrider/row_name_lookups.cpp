// Finds an entry of a row by its name, without regard to case. The names are ours.

#include "davi_string.h"

struct CUnkNamedEntry0x004319e0 {
    char m_unk0x00[0xc8];
    DaviString m_name;

    const DaviString& Name() const { return m_name; }
};

class CUnkNamedRow0x004319e0 {
public:
    CUnkNamedEntry0x004319e0* Unk0x004319e0(const DaviString& p_name);

    char m_unk0x00[0x40];
    CUnkNamedEntry0x004319e0** m_items;
    int m_count;
};

// FUNCTION: KNIGHTRIDER 0x004319e0
CUnkNamedEntry0x004319e0* CUnkNamedRow0x004319e0::Unk0x004319e0(const DaviString& p_name)
{
    for (int i = 0; i < m_count; i++) {
        if (m_items[i]->Name().CompareNoCase(p_name) == 0) {
            return m_items[i];
        }
    }
    return 0;
}

struct CUnkNamedEntry0x00431a40 {
    char m_unk0x00[0xc4];
    DaviString m_name;

    const DaviString& Name() const { return m_name; }
};

class CUnkNamedRow0x00431a40 {
public:
    CUnkNamedEntry0x00431a40* Unk0x00431a40(const DaviString& p_name);

    char m_unk0x00[0x4c];
    CUnkNamedEntry0x00431a40** m_items;
    int m_count;
};

// FUNCTION: KNIGHTRIDER 0x00431a40
CUnkNamedEntry0x00431a40* CUnkNamedRow0x00431a40::Unk0x00431a40(const DaviString& p_name)
{
    for (int i = 0; i < m_count; i++) {
        if (m_items[i]->Name().CompareNoCase(p_name) == 0) {
            return m_items[i];
        }
    }
    return 0;
}

// Looks an item up by name without regard to case, and a character in a control's text the same way. The names
// are ours.

#include "davi_string.h"

#include <ctype.h>
#include <string.h>

static inline int CompareNames(const DaviString& p_left, const DaviString& p_right)
{
    return _strcmpi(p_left.Text(), p_right.Text());
}

#pragma auto_inline(off)

struct CUnkNamed43ad40 {
    char m_unk0x00[0xd0];
    const DaviString& Name() const { return m_name; }

    DaviString m_name;
};

class CUnkNamedList0x0043ad40 {
public:
    CUnkNamed43ad40* Unk0x0043ad40(const DaviString& p_name);

    char m_unk0x00[0x34];
    CUnkNamed43ad40** m_items;
    int m_count;
};

// FUNCTION: KNIGHTRIDER 0x0043ad40
CUnkNamed43ad40* CUnkNamedList0x0043ad40::Unk0x0043ad40(const DaviString& p_name)
{
    for (int i = 0; i < m_count; i++) {
        if (CompareNames(m_items[i]->Name(), p_name) == 0) {
            return m_items[i];
        }
    }
    return 0;
}

struct CUnkNamed4996d0 {
    char m_unk0x00[0x10];
    const DaviString& Name() const { return m_name; }

    DaviString m_name;
};

class CUnkNamedList0x004996d0 {
public:
    CUnkNamed4996d0* Unk0x004996d0(const DaviString& p_name);

    CUnkNamed4996d0** m_items;
    int m_count;
};

// FUNCTION: KNIGHTRIDER 0x004996d0
CUnkNamed4996d0* CUnkNamedList0x004996d0::Unk0x004996d0(const DaviString& p_name)
{
    for (int i = 0; i < m_count; i++) {
        if (CompareNames(m_items[i]->Name(), p_name) == 0) {
            return m_items[i];
        }
    }
    return 0;
}

// Whether two characters are the same without regard to case. Found by trying: written out in the two functions below, or with
// the two the other way round, the comparison has its operands swapped.
static inline bool SameLetter(char p_a, char p_b)
{
    return toupper(p_a) == toupper(p_b);
}

class CUnkControl4992c0 {
public:
    int Unk0x004992c0(char p_char);

    char m_unk0x00[0x430];
    DaviString m_text;
};

// FUNCTION: KNIGHTRIDER 0x004992c0
int CUnkControl4992c0::Unk0x004992c0(char p_char)
{
    DaviString text(m_text);
    for (unsigned int i = 0; i < text.Length(); i++) {
        if (SameLetter(p_char, text.Text()[i])) {
            return i;
        }
    }
    return -1;
}

class CUnkControl497470 {
public:
    int Unk0x00497470(char p_char);

    char m_unk0x00[0x49c];
    DaviString m_text;
};

// FUNCTION: KNIGHTRIDER 0x00497470
int CUnkControl497470::Unk0x00497470(char p_char)
{
    DaviString text(m_text);
    for (unsigned int i = 0; i < text.Length(); i++) {
        if (SameLetter(p_char, text.Text()[i])) {
            return i;
        }
    }
    return -1;
}

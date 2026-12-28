// Comparing the name of a counted entry with a key, for the sorted arrays. The linker kept one of each set of
// equal functions. All names here are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#include <string.h>

class CUnkNamedAt0x0c : public CDaviRC {
public:
    int m_unk0x08;
    DaviString m_name; // 0x0c
};

class CUnkNamedAt0x08 : public CDaviRC {
public:
    DaviString m_name; // 0x08
};

class CUnkNamedAt0x20 : public CDaviRC {
public:
    char m_unk0x08[0x20 - 0x08];
    DaviString m_name; // 0x20
};

// FUNCTION: KNIGHTRIDER 0x0040b4d0
int Unk0x0040b4d0(CDaviRCPtr<CUnkNamedAt0x0c> p_entry, const DaviString& p_key)
{
    const char* key = p_key.Text(); // read first, as the original does
    return _strcmpi(p_entry->m_name.Text(), key);
}

// FUNCTION: KNIGHTRIDER 0x005531b0
int Unk0x005531b0(CDaviRCPtr<CUnkNamedAt0x08> p_entry, const DaviString& p_key)
{
    const char* key = p_key.Text(); // read first, as the original does
    return _strcmpi(p_entry->m_name.Text(), key);
}

// FUNCTION: KNIGHTRIDER 0x00553200
int Unk0x00553200(CDaviRCPtr<CUnkNamedAt0x20> p_entry, const DaviString& p_key)
{
    const char* key = p_key.Text(); // read first, as the original does
    return _strcmpi(p_entry->m_name.Text(), key);
}

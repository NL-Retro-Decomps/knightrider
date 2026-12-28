#include "davi_archive.h"
#include "davi_string.h"

#include <string.h>

// FUNCTION: KNIGHTRIDER 0x004bf920
bool CUnkArchive::Unk0x004bf920(bool p_value)
{
    return Write(&p_value, 1);
}

// FUNCTION: KNIGHTRIDER 0x004bf930
bool CUnkArchive::Unk0x004bf930(int p_value)
{
    return Write(&p_value, 4);
}

// A string is written as its length and then its text with the ending zero.
// FUNCTION: KNIGHTRIDER 0x004bf940
bool CUnkArchive::Unk0x004bf940(const DaviString& p_value)
{
    const char* text = p_value.Text();
    int length = strlen(text);
    Write(&length, 4);
    return Write(text, length + 1);
}

// FUNCTION: KNIGHTRIDER 0x004bf980
bool CUnkArchive::Unk0x004bf980(bool& p_value)
{
    return Read(&p_value, 1);
}

// FUNCTION: KNIGHTRIDER 0x004bf990
bool CUnkArchive::Unk0x004bf990(int& p_value)
{
    return Read(&p_value, 4);
}

// FUNCTION: KNIGHTRIDER 0x004bf9a0
bool CUnkArchive::Unk0x004bf9a0(DaviString& p_value)
{
    int length;
    Read(&length, 4);
    char* text = new char[length + 1];
    bool read = Read(text, length + 1);
    p_value = text;
    delete[] text;
    return read;
}

// FUNCTION: KNIGHTRIDER 0x004bfa00
int CUnk0x004bf9f0::Unk0x004bfa00(int p_value)
{
    return 4;
}

// FUNCTION: KNIGHTRIDER 0x004bfa10
int CUnk0x004bf9f0::Unk0x004bfa10(const DaviString& p_value)
{
    return strlen(p_value.Text()) + 5;
}

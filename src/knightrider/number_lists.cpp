// Two lists of names that an object reads from its section of an ini file: the keys are the numbers from 0
// on, until a name is "NoName". The class and member names are ours; the section names are the game's.

#include "davi_array.h"
#include "ini_file.h"

#include <stdio.h>
#include <string.h>

// GLOBAL: KNIGHTRIDER 0x00631e20
const char* g_unk0x00631e20 = "ActivateList";

// GLOBAL: KNIGHTRIDER 0x00631e24
const char* g_unk0x00631e24 = "ExplodeList";

// A row whose growing is put in place where it is used, unlike that of a plain DaviArray<DaviString>.
class CUnkNameRow : public DaviArray<DaviString> {
public:
    __forceinline void Append(const DaviString& p_name)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (1 < m_count ? m_count : 1);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            DaviString* items = (DaviString*) operator new(capacity * sizeof(DaviString));
            DaviString* to = items;
            DaviString* end = m_items + m_count;
            for (DaviString* from = m_items; from != end; from++) {
                new (to) DaviString(*from);
                DestroyItem(from);
                to++;
            }
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) DaviString(p_name);
        m_count++;
    }
};

class CUnkNameLists {
public:
    void Unk0x00423f20(CDaviIniFile* p_file);
    void Unk0x004240d0(CDaviIniFile* p_file);

    char m_unk0x00[0x104];
    CUnkNameRow m_unk0x104;           // 0x104
    CUnkNameRow m_unk0x110;           // 0x110
};

// FUNCTION: KNIGHTRIDER 0x00423f20
void CUnkNameLists::Unk0x00423f20(CDaviIniFile* p_file)
{
    int i = 0;
    DaviString name;
    IniSection* section = p_file->FindSection(g_unk0x00631e20);
    if (!section) {
        return;
    }
    do {
        char key[8];
        sprintf(key, "%d", i);
        name = section->ReadString(key, "NoName");
        if (strcmpi(name.Text(), "NoName") != 0) {
            m_unk0x110.Append(name);
        }
        i++;
    } while (strcmpi(name.Text(), "NoName") != 0);
}

// FUNCTION: KNIGHTRIDER 0x004240d0
void CUnkNameLists::Unk0x004240d0(CDaviIniFile* p_file)
{
    int i = 0;
    DaviString name;
    IniSection* section = p_file->FindSection(g_unk0x00631e24);
    if (!section) {
        return;
    }
    do {
        char key[8];
        sprintf(key, "%d", i);
        name = section->ReadString(key, "NoName");
        if (strcmpi(name.Text(), "NoName") != 0) {
            m_unk0x104.Append(name);
        }
        i++;
    } while (strcmpi(name.Text(), "NoName") != 0);
}

// At this depth the end of an item in a template (davi_array.h) stays a call of the deleting destructor. The compiler
// makes the templates at the end of the file, so that is where the depth counts.
#pragma inline_depth(2)

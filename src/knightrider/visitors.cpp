#include "davi_archive.h"
#include "davi_list.h"
#include "davi_string.h"

// What the three visitors of the game's (from its RTTI) do with two kinds of lists: load, save and measure. The
// functions and the classes of the lists are ours.

class CDaviIniFile {
public:
    int SectionCount() const;
};

class CUnkFormSetting {
public:
    void Unk0x00531740(const int* p_value);
    void Unk0x00532050(const int* p_value);
};

class CUnk0x00530950 {
public:
    void Unk0x00530950(const int& p_value);
};

class CUnk0x00530990 {
public:
    void Unk0x00530990(const int& p_value);
};

class CUnk0x005309f0 {
public:
    void Unk0x005309f0(const int& p_value);
};

class CUnk0x00530970 {
public:
    void Unk0x00530970(const int& p_value);
};

class CUnk0x005309b0 {
public:
    void Unk0x005309b0(const int& p_value);
};

class CUnk0x005309d0 {
public:
    void Unk0x005309d0(const int& p_value);
};

class CUnk0x00530a10 {
public:
    void Unk0x00530a10(const int& p_value);
};

class CUnk0x00530900 {
public:
    void Unk0x00530900(const bool& p_value);

    char m_unk0x00[0x0c];
    bool m_unk0x0c; // 0x0c
};

class CUnk0x00530920 {
public:
    void Unk0x00530920(const DaviString& p_value);

    char m_unk0x00[0x10];
    DaviString m_unk0x10; // 0x10
};

class CUnk0x00531710 {
public:
    void Unk0x00531710(const DaviString& p_value);

    char m_unk0x00[0x08];
    DaviString m_unk0x08; // 0x08
};

// A record of the first kind of list.
class CUnkRecord {
public:
    char m_unk0x00[0x0c];
    bool m_unk0x0c;       // 0x0c
    DaviString m_unk0x10; // 0x10
    int m_unk0x14;
    int m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20;
    int m_unk0x24;
    int m_unk0x28;
    int m_unk0x2c;
    int m_unk0x30;
};

// A line with a name and a number.
class CUnkNameLine {
public:
    char m_unk0x00[0x08];
    DaviString m_unk0x08; // 0x08
    int m_unk0x0c;        // 0x0c
};

class CUnkNameGroup {
public:
    char m_unk0x00[0x20];
    int m_unk0x20; // 0x20
};

// Each item of the list has two flags.
class CUnkFlags {
public:
    int m_unk0x00;
    bool m_unk0x04; // 0x04
    bool m_unk0x05; // 0x05
};

class CUnk0x005323b0 {
public:
    bool Unk0x005323b0();
    void Unk0x005323c0(bool p_unk);

    CUnkFlags* Item(int p_index)
    {
        return static_cast<CUnkFlags*>(reinterpret_cast<CUnk0x00439c70*>(this)->Unk0x00439c70(p_index));
    }
    void SetValue(int p_index, int p_value) { Item(p_index)->m_unk0x00 = p_value; }
    void SetChosen(int p_index, bool p_chosen) { Item(p_index)->m_unk0x05 = p_chosen; }

    char m_unk0x00[0x08];
    CUnkFlags** m_unk0x08; // 0x08
    int m_count;           // 0x0c
    int m_unk0x10;
    bool m_unk0x14; // 0x14
};

class CLoadVisitor {
public:
    bool Unk0x0052f7d0(CUnk0x005323b0* p_list);
    bool Unk0x0052f930(CUnk0x00439c70* p_records);
    bool Unk0x0052fd20(CDaviIniFile* p_groups);

    char m_unk0x00[0x08];
    CUnkArchive* m_archive; // 0x08
};

class CSaveVisitor {
public:
    bool Unk0x0052f840(CUnk0x005323b0* p_list);
    bool Unk0x0052fad0(CUnk0x00439c70* p_records);
    bool Unk0x0052fe70(CDaviIniFile* p_groups);

    char m_unk0x00[0x08];
    CUnkArchive* m_archive; // 0x08
};

class CSizeOfVisitor {
public:
    bool Unk0x0052fbd0(CUnk0x00439c70* p_records);
    bool Unk0x0052ff60(CDaviIniFile* p_groups);

    char m_unk0x00[0x08];
    CUnk0x004bf9f0* m_sizer; // 0x08
    int m_size;              // 0x0c
};

static inline int Count(void* p_list)
{
    return static_cast<CUnk0x00530cd0*>(p_list)->Unk0x00530cd0();
}

// The function has the name of another class: two functions with the same code.
static inline CUnk0x00439c70* Lines(CDaviIniFile* p_groups)
{
    return reinterpret_cast<CUnk0x00439c70*>(p_groups->SectionCount());
}

// Not put in place in their callers.
#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x00530900
void CUnk0x00530900::Unk0x00530900(const bool& p_value)
{
    if (p_value != m_unk0x0c) {
        m_unk0x0c = p_value;
    }
}

// FUNCTION: KNIGHTRIDER 0x00530920
void CUnk0x00530920::Unk0x00530920(const DaviString& p_value)
{
    if (p_value != m_unk0x10) {
        m_unk0x10 = p_value;
    }
}

// FUNCTION: KNIGHTRIDER 0x00531710
void CUnk0x00531710::Unk0x00531710(const DaviString& p_value)
{
    if (p_value != m_unk0x08) {
        m_unk0x08 = p_value;
    }
}
#pragma auto_inline(on)

#pragma auto_inline(off)
// Effective match only: the original stores the flag before it loads the count.
// FUNCTION: KNIGHTRIDER 0x005323c0
void CUnk0x005323b0::Unk0x005323c0(bool p_unk)
{
    m_unk0x14 = p_unk;
    for (int i = 0; i < m_count; i++) {
        if (m_unk0x08[i]) {
            m_unk0x08[i]->m_unk0x04 = p_unk;
        }
    }
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0052f7d0
bool CLoadVisitor::Unk0x0052f7d0(CUnk0x005323b0* p_list)
{
    for (int i = 0; i < p_list->m_count; i++) {
        int value;
        bool flag;
        m_archive->Unk0x004bf990(value);
        m_archive->Unk0x004bf980(flag);
        p_list->SetValue(i, value);
        p_list->SetChosen(i, flag);
    }
    return true;
}

// Does not match yet (96%): the original passes the old flag to the last call in eax, ours in ecx.
// FUNCTION: KNIGHTRIDER 0x0052f840
bool CSaveVisitor::Unk0x0052f840(CUnk0x005323b0* p_list)
{
    bool changed = p_list->Unk0x005323b0();
    if (changed) {
        p_list->Unk0x005323c0(false);
    }
    for (int i = 0; i < p_list->m_count; i++) {
        m_archive->Unk0x004bf930(p_list->Item(i)->m_unk0x00);
        CUnkFlags* flags = p_list->Item(i);
        m_archive->Unk0x004bf920(flags->m_unk0x04 ? false : flags->m_unk0x05);
    }
    p_list->Unk0x005323c0(changed);
    return true;
}

// FUNCTION: KNIGHTRIDER 0x0052f930
bool CLoadVisitor::Unk0x0052f930(CUnk0x00439c70* records)
{
    DaviString text;
    for (int i = 0; i < Count(records); i++) {
        bool flag;
        m_archive->Unk0x004bf980(flag);
        static_cast<CUnk0x00530900*>(records->Unk0x00439c70(i))->Unk0x00530900(flag);
        m_archive->Unk0x004bf9a0(text);
        static_cast<CUnk0x00530920*>(records->Unk0x00439c70(i))->Unk0x00530920(text);
        int value;
        m_archive->Unk0x004bf990(value);
        static_cast<CUnk0x00530950*>(records->Unk0x00439c70(i))->Unk0x00530950(value);
        m_archive->Unk0x004bf990(value);
        static_cast<CUnk0x00530990*>(records->Unk0x00439c70(i))->Unk0x00530990(value);
        m_archive->Unk0x004bf990(value);
        static_cast<CUnk0x005309f0*>(records->Unk0x00439c70(i))->Unk0x005309f0(value);
        m_archive->Unk0x004bf990(value);
        static_cast<CUnkFormSetting*>(records->Unk0x00439c70(i))->Unk0x00532050(&value);
        m_archive->Unk0x004bf990(value);
        static_cast<CUnk0x00530970*>(records->Unk0x00439c70(i))->Unk0x00530970(value);
        m_archive->Unk0x004bf990(value);
        static_cast<CUnk0x005309b0*>(records->Unk0x00439c70(i))->Unk0x005309b0(value);
        m_archive->Unk0x004bf990(value);
        int copy = value;
        static_cast<CUnk0x005309d0*>(records->Unk0x00439c70(i))->Unk0x005309d0(copy);
        m_archive->Unk0x004bf990(value);
        static_cast<CUnk0x00530a10*>(records->Unk0x00439c70(i))->Unk0x00530a10(value);
    }
    return true;
}

// FUNCTION: KNIGHTRIDER 0x0052fad0
bool CSaveVisitor::Unk0x0052fad0(CUnk0x00439c70* records)
{
    for (int i = 0; i < Count(records); i++) {
        m_archive->Unk0x004bf920(static_cast<CUnkRecord*>(records->Unk0x00439c70(i))->m_unk0x0c);
        m_archive->Unk0x004bf940(static_cast<CUnkRecord*>(records->Unk0x00439c70(i))->m_unk0x10);
        m_archive->Unk0x004bf930(static_cast<CUnkRecord*>(records->Unk0x00439c70(i))->m_unk0x14);
        m_archive->Unk0x004bf930(static_cast<CUnkRecord*>(records->Unk0x00439c70(i))->m_unk0x20);
        m_archive->Unk0x004bf930(static_cast<CUnkRecord*>(records->Unk0x00439c70(i))->m_unk0x2c);
        m_archive->Unk0x004bf930(static_cast<CUnkRecord*>(records->Unk0x00439c70(i))->m_unk0x18);
        m_archive->Unk0x004bf930(static_cast<CUnkRecord*>(records->Unk0x00439c70(i))->m_unk0x1c);
        m_archive->Unk0x004bf930(static_cast<CUnkRecord*>(records->Unk0x00439c70(i))->m_unk0x24);
        m_archive->Unk0x004bf930(static_cast<CUnkRecord*>(records->Unk0x00439c70(i))->m_unk0x28);
        m_archive->Unk0x004bf930(static_cast<CUnkRecord*>(records->Unk0x00439c70(i))->m_unk0x30);
    }
    return true;
}

// FUNCTION: KNIGHTRIDER 0x0052fbd0
bool CSizeOfVisitor::Unk0x0052fbd0(CUnk0x00439c70* records)
{
    for (int i = 0; i < Count(records); i++) {
        m_size += m_sizer->Unk0x004bf9f0(static_cast<CUnkRecord*>(records->Unk0x00439c70(i))->m_unk0x0c);
        m_size += m_sizer->Unk0x004bfa10(static_cast<CUnkRecord*>(records->Unk0x00439c70(i))->m_unk0x10);
        m_size += m_sizer->Unk0x004bfa00(static_cast<CUnkRecord*>(records->Unk0x00439c70(i))->m_unk0x14);
        m_size += m_sizer->Unk0x004bfa00(static_cast<CUnkRecord*>(records->Unk0x00439c70(i))->m_unk0x20);
        m_size += m_sizer->Unk0x004bfa00(static_cast<CUnkRecord*>(records->Unk0x00439c70(i))->m_unk0x2c);
        m_size += m_sizer->Unk0x004bfa00(static_cast<CUnkRecord*>(records->Unk0x00439c70(i))->m_unk0x18);
        m_size += m_sizer->Unk0x004bfa00(static_cast<CUnkRecord*>(records->Unk0x00439c70(i))->m_unk0x1c);
        m_size += m_sizer->Unk0x004bfa00(static_cast<CUnkRecord*>(records->Unk0x00439c70(i))->m_unk0x24);
        m_size += m_sizer->Unk0x004bfa00(static_cast<CUnkRecord*>(records->Unk0x00439c70(i))->m_unk0x28);
        m_size += m_sizer->Unk0x004bfa00(static_cast<CUnkRecord*>(records->Unk0x00439c70(i))->m_unk0x30);
    }
    return true;
}

// FUNCTION: KNIGHTRIDER 0x0052fd20
bool CLoadVisitor::Unk0x0052fd20(CDaviIniFile* p_groups)
{
    DaviString text;
    CUnk0x00439c70* lines = Lines(p_groups);
    for (int i = 0; i < Count(lines); i++) {
        m_archive->Unk0x004bf9a0(text);
        static_cast<CUnk0x00531710*>(lines->Unk0x00439c70(i))->Unk0x00531710(text);
        int value;
        m_archive->Unk0x004bf990(value);
        int copy = value;
        static_cast<CUnkFormSetting*>(lines->Unk0x00439c70(i))->Unk0x00531740(&copy);
    }
    int count = Count(p_groups);
    for (int j = 0; j < count; j++) {
        void* group = reinterpret_cast<CUnk0x00439c70*>(p_groups)->Unk0x00439c70(j);
        int value;
        m_archive->Unk0x004bf990(value);
        static_cast<CUnk0x00530990*>(group)->Unk0x00530990(value);
        for (int k = 0; k < Count(group); k++) {
            m_archive->Unk0x004bf9a0(text);
            static_cast<CUnk0x00531710*>(static_cast<CUnk0x00439c70*>(group)->Unk0x00439c70(k))->Unk0x00531710(text);
            m_archive->Unk0x004bf990(value);
            int copy = value;
            static_cast<CUnkFormSetting*>(static_cast<CUnk0x00439c70*>(group)->Unk0x00439c70(k))->Unk0x00531740(&copy);
        }
    }
    return true;
}

// FUNCTION: KNIGHTRIDER 0x0052fe70
bool CSaveVisitor::Unk0x0052fe70(CDaviIniFile* p_groups)
{
    DaviString text;
    CUnk0x00439c70* lines = Lines(p_groups);
    for (int i = 0; i < Count(lines); i++) {
        m_archive->Unk0x004bf940(static_cast<CUnkNameLine*>(lines->Unk0x00439c70(i))->m_unk0x08);
        m_archive->Unk0x004bf930(static_cast<CUnkNameLine*>(lines->Unk0x00439c70(i))->m_unk0x0c);
    }
    int count = Count(p_groups);
    for (int j = 0; j < count; j++) {
        void* group = reinterpret_cast<CUnk0x00439c70*>(p_groups)->Unk0x00439c70(j);
        m_archive->Unk0x004bf930(static_cast<CUnkNameGroup*>(group)->m_unk0x20);
        CUnk0x00439c70* entries = static_cast<CUnk0x00439c70*>(group);
        for (int k = 0; k < Count(group); k++) {
            m_archive->Unk0x004bf940(static_cast<CUnkNameLine*>(entries->Unk0x00439c70(k))->m_unk0x08);
            m_archive->Unk0x004bf930(static_cast<CUnkNameLine*>(entries->Unk0x00439c70(k))->m_unk0x0c);
        }
    }
    return true;
}

// FUNCTION: KNIGHTRIDER 0x0052ff60
bool CSizeOfVisitor::Unk0x0052ff60(CDaviIniFile* p_groups)
{
    CUnk0x00439c70* lines = Lines(p_groups);
    for (int i = 0; i < Count(lines); i++) {
        m_size += m_sizer->Unk0x004bfa10(static_cast<CUnkNameLine*>(lines->Unk0x00439c70(i))->m_unk0x08);
        m_size += m_sizer->Unk0x004bfa00(static_cast<CUnkNameLine*>(lines->Unk0x00439c70(i))->m_unk0x0c);
    }
    int count = Count(p_groups);
    for (int j = 0; j < count; j++) {
        void* group = reinterpret_cast<CUnk0x00439c70*>(p_groups)->Unk0x00439c70(j);
        m_size += m_sizer->Unk0x004bfa00(static_cast<CUnkNameGroup*>(group)->m_unk0x20);
        CUnk0x00439c70* entries = static_cast<CUnk0x00439c70*>(group);
        for (int k = 0; k < Count(group); k++) {
            m_size += m_sizer->Unk0x004bfa10(static_cast<CUnkNameLine*>(entries->Unk0x00439c70(k))->m_unk0x08);
            m_size += m_sizer->Unk0x004bfa00(static_cast<CUnkNameLine*>(entries->Unk0x00439c70(k))->m_unk0x0c);
        }
    }
    return true;
}

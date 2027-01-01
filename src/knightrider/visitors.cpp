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

// The row at 0x08 of the class below.
struct CUnkFlagsRow {
    CUnkFlags** m_items; // 0x00
    int m_count;         // 0x04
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

class CUnkPairRecord {
public:
    char m_unk0x00[0x08 - 0x00];
    unsigned short m_unk0x08; // 0x08
    char m_unk0x0a[0x0c - 0x0a];
    int m_unk0x0c; // 0x0c
    unsigned short m_unk0x10; // 0x10
    char m_unk0x12[0x14 - 0x12];
    int m_unk0x14; // 0x14
    unsigned short m_unk0x18; // 0x18
    char m_unk0x1a[0x1c - 0x1a];
    int m_unk0x1c; // 0x1c
    unsigned short m_unk0x20; // 0x20
    char m_unk0x22[0x24 - 0x22];
    int m_unk0x24; // 0x24
    unsigned short m_unk0x28; // 0x28
    char m_unk0x2a[0x2c - 0x2a];
    int m_unk0x2c; // 0x2c
    unsigned short m_unk0x30; // 0x30
    char m_unk0x32[0x34 - 0x32];
    int m_unk0x34; // 0x34
    unsigned short m_unk0x38; // 0x38
    char m_unk0x3a[0x3c - 0x3a];
    int m_unk0x3c; // 0x3c
    unsigned short m_unk0x40; // 0x40
    char m_unk0x42[0x44 - 0x42];
    int m_unk0x44; // 0x44
    unsigned short m_unk0x48; // 0x48
    char m_unk0x4a[0x4c - 0x4a];
    int m_unk0x4c; // 0x4c
    unsigned short m_unk0x50; // 0x50
    char m_unk0x52[0x54 - 0x52];
    int m_unk0x54; // 0x54
    unsigned short m_unk0x58; // 0x58
    char m_unk0x5a[0x5c - 0x5a];
    int m_unk0x5c; // 0x5c
    unsigned short m_unk0x60; // 0x60
    char m_unk0x62[0x64 - 0x62];
    int m_unk0x64; // 0x64
    unsigned short m_unk0x68; // 0x68
    char m_unk0x6a[0x6c - 0x6a];
    int m_unk0x6c; // 0x6c
    unsigned short m_unk0x70; // 0x70
    char m_unk0x72[0x74 - 0x72];
    int m_unk0x74; // 0x74
    unsigned short m_unk0x78; // 0x78
    char m_unk0x7a[0x7c - 0x7a];
    int m_unk0x7c; // 0x7c
    unsigned short m_unk0x80; // 0x80
    char m_unk0x82[0x84 - 0x82];
    int m_unk0x84; // 0x84
};

class CUnk0x00530f70 {
public:
    void Unk0x00530f70(const short& p_value);
};

class CUnk0x00530f90 {
public:
    void Unk0x00530f90(const short& p_value);
};

class CUnk0x00530fb0 {
public:
    void Unk0x00530fb0(const short& p_value);
};

class CUnk0x00530fd0 {
public:
    void Unk0x00530fd0(const short& p_value);
};

class CUnk0x00530ff0 {
public:
    void Unk0x00530ff0(const short& p_value);
};

class CUnk0x00531010 {
public:
    void Unk0x00531010(const short& p_value);
};

class CUnk0x00531030 {
public:
    void Unk0x00531030(const int& p_value);
};

class CUnk0x00531050 {
public:
    void Unk0x00531050(const short& p_value);
};

class CUnk0x00531070 {
public:
    void Unk0x00531070(const int& p_value);
};

class CUnk0x00531090 {
public:
    void Unk0x00531090(const short& p_value);
};

class CUnk0x005310b0 {
public:
    void Unk0x005310b0(const int& p_value);
};

class CUnk0x005310d0 {
public:
    void Unk0x005310d0(const short& p_value);
};

class CUnk0x005310f0 {
public:
    void Unk0x005310f0(const int& p_value);
};

class CUnk0x00531110 {
public:
    void Unk0x00531110(const short& p_value);
};

class CUnk0x00531130 {
public:
    void Unk0x00531130(const int& p_value);
};

class CUnk0x00531150 {
public:
    void Unk0x00531150(const short& p_value);
};

class CUnk0x00531170 {
public:
    void Unk0x00531170(const int& p_value);
};

class CUnk0x00531190 {
public:
    void Unk0x00531190(const short& p_value);
};

class CUnk0x005311b0 {
public:
    void Unk0x005311b0(const int& p_value);
};

class CUnk0x005311d0 {
public:
    void Unk0x005311d0(const short& p_value);
};

class CUnk0x005311f0 {
public:
    void Unk0x005311f0(const int& p_value);
};

class CUnk0x00531210 {
public:
    void Unk0x00531210(const short& p_value);
};

class CUnk0x00531230 {
public:
    void Unk0x00531230(const int& p_value);
};

class CUnk0x00531250 {
public:
    void Unk0x00531250(const short& p_value);
};

class CUnk0x00531270 {
public:
    void Unk0x00531270(const int& p_value);
};

class CUnk0x00531290 {
public:
    void Unk0x00531290(const short& p_value);
};

class CUnk0x005312b0 {
public:
    void Unk0x005312b0(const int& p_value);
};

class CUnkProgress {
public:
    char m_unk0x00[0x9c - 0x00];
    int m_unk0x9c; // 0x9c
    int m_unk0xa0; // 0xa0
    int m_unk0xa4; // 0xa4
    int m_unk0xa8; // 0xa8
    int m_unk0xac; // 0xac
    int m_unk0xb0; // 0xb0
    int m_unk0xb4; // 0xb4
    int m_unk0xb8; // 0xb8
    int m_unk0xbc; // 0xbc
    int m_unk0xc0; // 0xc0
    DaviString m_unk0xc4; // 0xc4
    int m_unk0xc8; // 0xc8
};

class CUnk0x00531490 {
public:
    void Unk0x00531490(const int& p_value);
};

class CUnk0x005314b0 {
public:
    void Unk0x005314b0(const int& p_value);
};

class CUnk0x005314d0 {
public:
    void Unk0x005314d0(const int& p_value);
};

class CUnk0x005314f0 {
public:
    void Unk0x005314f0(const int& p_value);
};

class CUnk0x00531510 {
public:
    void Unk0x00531510(const int& p_value);
};

class CUnk0x00531530 {
public:
    void Unk0x00531530(const int& p_value);
};

class CUnk0x00531550 {
public:
    void Unk0x00531550(const int& p_value);
};

class CUnk0x00531570 {
public:
    void Unk0x00531570(const int& p_value);
};

class CUnk0x00531590 {
public:
    void Unk0x00531590(const int& p_value);
};

class CUnk0x005315b0 {
public:
    void Unk0x005315b0(const int& p_value);
};

class CUnk0x005315d0 {
public:
    void Unk0x005315d0(const DaviString& p_value);

    char m_unk0x00[0xc4];
    DaviString m_unk0xc4; // 0xc4
};

class CUnk0x00531600 {
public:
    void Unk0x00531600(const int& p_value);
};

class CLoadVisitor {
public:
    bool Unk0x0052f440(CUnkProgress* p_object);
    bool Unk0x00530060(CUnkPairRecord* p_object);
    bool Unk0x0052f7d0(CUnk0x005323b0* p_list);
    bool Unk0x0052f930(CUnk0x00439c70* p_records);
    bool Unk0x0052fd20(CDaviIniFile* p_groups);

    char m_unk0x00[0x08];
    CUnkArchive* m_archive; // 0x08
};

class CSaveVisitor {
public:
    bool Unk0x0052f5e0(CUnkProgress* p_object);
    bool Unk0x00530420(CUnkPairRecord* p_object);
    bool Unk0x0052f840(CUnk0x005323b0* p_list);
    bool Unk0x0052fad0(CUnk0x00439c70* p_records);
    bool Unk0x0052fe70(CDaviIniFile* p_groups);

    char m_unk0x00[0x08];
    CUnkArchive* m_archive; // 0x08
};

class CSizeOfVisitor {
public:
    bool Unk0x0052f8c0(CUnk0x005323b0* p_list);
    bool Unk0x0052f6b0(CUnkProgress* p_object);
    bool Unk0x005305f0(CUnkPairRecord* p_object);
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
    const CUnkFlagsRow& row = reinterpret_cast<const CUnkFlagsRow&>(m_unk0x08);
    for (int i = 0; i < row.m_count; i++) {
        if (row.m_items[i]) {
            row.m_items[i]->m_unk0x04 = p_unk;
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

// FUNCTION: KNIGHTRIDER 0x0052f840
bool CSaveVisitor::Unk0x0052f840(CUnk0x005323b0* p_list)
{
    bool changed = p_list->Unk0x005323b0();
    if (changed) {
        p_list->Unk0x005323c0(false);
    }
    for (int i = 0; i < p_list->m_count; i++) {
        int id = p_list->Item(i)->m_unk0x00;
        m_archive->Unk0x004bf930(id);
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
    bool flag;
    int value;
    for (int i = 0; i < Count(records); i++) {
        m_archive->Unk0x004bf980(flag);
        static_cast<CUnk0x00530900*>(records->Unk0x00439c70(i))->Unk0x00530900(flag);
        m_archive->Unk0x004bf9a0(text);
        static_cast<CUnk0x00530920*>(records->Unk0x00439c70(i))->Unk0x00530920(text);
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
    int value;
    CUnk0x00439c70* lines = Lines(p_groups);
    for (int i = 0; i < Count(lines); i++) {
        m_archive->Unk0x004bf9a0(text);
        static_cast<CUnk0x00531710*>(lines->Unk0x00439c70(i))->Unk0x00531710(text);
        m_archive->Unk0x004bf990(value);
        int copy = value;
        static_cast<CUnkFormSetting*>(lines->Unk0x00439c70(i))->Unk0x00531740(&copy);
    }
    int count = Count(p_groups);
    for (int j = 0; j < count; j++) {
        void* group = reinterpret_cast<CUnk0x00439c70*>(p_groups)->Unk0x00439c70(j);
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

// FUNCTION: KNIGHTRIDER 0x00530060
bool CLoadVisitor::Unk0x00530060(CUnkPairRecord* p_object)
{
    int number8;
    int numberc;
    m_archive->Unk0x004bf990(number8);
    reinterpret_cast<CUnk0x00530f70*>(p_object)->Unk0x00530f70(number8);
    m_archive->Unk0x004bf990(numberc);
    reinterpret_cast<CUnkFormSetting*>(p_object)->Unk0x00531740(&numberc);
    m_archive->Unk0x004bf990(number8);
    reinterpret_cast<CUnk0x00530f90*>(p_object)->Unk0x00530f90(number8);
    m_archive->Unk0x004bf990(numberc);
    reinterpret_cast<CUnk0x00530950*>(p_object)->Unk0x00530950(numberc);
    m_archive->Unk0x004bf990(number8);
    reinterpret_cast<CUnk0x00530fb0*>(p_object)->Unk0x00530fb0(number8);
    m_archive->Unk0x004bf990(numberc);
    reinterpret_cast<CUnk0x00530970*>(p_object)->Unk0x00530970(numberc);
    m_archive->Unk0x004bf990(number8);
    reinterpret_cast<CUnk0x00530fd0*>(p_object)->Unk0x00530fd0(number8);
    m_archive->Unk0x004bf990(numberc);
    reinterpret_cast<CUnk0x005309b0*>(p_object)->Unk0x005309b0(numberc);
    m_archive->Unk0x004bf990(number8);
    reinterpret_cast<CUnk0x00530ff0*>(p_object)->Unk0x00530ff0(number8);
    m_archive->Unk0x004bf990(numberc);
    reinterpret_cast<CUnk0x005309f0*>(p_object)->Unk0x005309f0(numberc);
    m_archive->Unk0x004bf990(number8);
    reinterpret_cast<CUnk0x00531010*>(p_object)->Unk0x00531010(number8);
    m_archive->Unk0x004bf990(numberc);
    reinterpret_cast<CUnk0x00531030*>(p_object)->Unk0x00531030(numberc);
    m_archive->Unk0x004bf990(number8);
    reinterpret_cast<CUnk0x00531050*>(p_object)->Unk0x00531050(number8);
    m_archive->Unk0x004bf990(numberc);
    reinterpret_cast<CUnk0x00531070*>(p_object)->Unk0x00531070(numberc);
    m_archive->Unk0x004bf990(number8);
    reinterpret_cast<CUnk0x00531090*>(p_object)->Unk0x00531090(number8);
    m_archive->Unk0x004bf990(numberc);
    reinterpret_cast<CUnk0x005310b0*>(p_object)->Unk0x005310b0(numberc);
    m_archive->Unk0x004bf990(number8);
    reinterpret_cast<CUnk0x005310d0*>(p_object)->Unk0x005310d0(number8);
    m_archive->Unk0x004bf990(numberc);
    reinterpret_cast<CUnk0x005310f0*>(p_object)->Unk0x005310f0(numberc);
    m_archive->Unk0x004bf990(number8);
    reinterpret_cast<CUnk0x00531110*>(p_object)->Unk0x00531110(number8);
    m_archive->Unk0x004bf990(numberc);
    reinterpret_cast<CUnk0x00531130*>(p_object)->Unk0x00531130(numberc);
    m_archive->Unk0x004bf990(number8);
    reinterpret_cast<CUnk0x00531150*>(p_object)->Unk0x00531150(number8);
    m_archive->Unk0x004bf990(numberc);
    reinterpret_cast<CUnk0x00531170*>(p_object)->Unk0x00531170(numberc);
    m_archive->Unk0x004bf990(number8);
    reinterpret_cast<CUnk0x00531190*>(p_object)->Unk0x00531190(number8);
    m_archive->Unk0x004bf990(numberc);
    reinterpret_cast<CUnk0x005311b0*>(p_object)->Unk0x005311b0(numberc);
    m_archive->Unk0x004bf990(number8);
    reinterpret_cast<CUnk0x005311d0*>(p_object)->Unk0x005311d0(number8);
    m_archive->Unk0x004bf990(numberc);
    reinterpret_cast<CUnk0x005311f0*>(p_object)->Unk0x005311f0(numberc);
    m_archive->Unk0x004bf990(number8);
    reinterpret_cast<CUnk0x00531210*>(p_object)->Unk0x00531210(number8);
    m_archive->Unk0x004bf990(numberc);
    reinterpret_cast<CUnk0x00531230*>(p_object)->Unk0x00531230(numberc);
    m_archive->Unk0x004bf990(number8);
    reinterpret_cast<CUnk0x00531250*>(p_object)->Unk0x00531250(number8);
    m_archive->Unk0x004bf990(numberc);
    reinterpret_cast<CUnk0x00531270*>(p_object)->Unk0x00531270(numberc);
    m_archive->Unk0x004bf990(number8);
    reinterpret_cast<CUnk0x00531290*>(p_object)->Unk0x00531290(number8);
    m_archive->Unk0x004bf990(numberc);
    reinterpret_cast<CUnk0x005312b0*>(p_object)->Unk0x005312b0(numberc);
    return true;
}

// FUNCTION: KNIGHTRIDER 0x00530420
bool CSaveVisitor::Unk0x00530420(CUnkPairRecord* p_object)
{
    m_archive->Unk0x004bf930(p_object->m_unk0x08);
    m_archive->Unk0x004bf930(p_object->m_unk0x0c);
    m_archive->Unk0x004bf930(p_object->m_unk0x10);
    m_archive->Unk0x004bf930(p_object->m_unk0x14);
    m_archive->Unk0x004bf930(p_object->m_unk0x18);
    m_archive->Unk0x004bf930(p_object->m_unk0x1c);
    m_archive->Unk0x004bf930(p_object->m_unk0x20);
    m_archive->Unk0x004bf930(p_object->m_unk0x24);
    m_archive->Unk0x004bf930(p_object->m_unk0x28);
    m_archive->Unk0x004bf930(p_object->m_unk0x2c);
    m_archive->Unk0x004bf930(p_object->m_unk0x30);
    m_archive->Unk0x004bf930(p_object->m_unk0x34);
    m_archive->Unk0x004bf930(p_object->m_unk0x38);
    m_archive->Unk0x004bf930(p_object->m_unk0x3c);
    m_archive->Unk0x004bf930(p_object->m_unk0x40);
    m_archive->Unk0x004bf930(p_object->m_unk0x44);
    m_archive->Unk0x004bf930(p_object->m_unk0x48);
    m_archive->Unk0x004bf930(p_object->m_unk0x4c);
    m_archive->Unk0x004bf930(p_object->m_unk0x50);
    m_archive->Unk0x004bf930(p_object->m_unk0x54);
    m_archive->Unk0x004bf930(p_object->m_unk0x58);
    m_archive->Unk0x004bf930(p_object->m_unk0x5c);
    m_archive->Unk0x004bf930(p_object->m_unk0x60);
    m_archive->Unk0x004bf930(p_object->m_unk0x64);
    m_archive->Unk0x004bf930(p_object->m_unk0x68);
    m_archive->Unk0x004bf930(p_object->m_unk0x6c);
    m_archive->Unk0x004bf930(p_object->m_unk0x70);
    m_archive->Unk0x004bf930(p_object->m_unk0x74);
    m_archive->Unk0x004bf930(p_object->m_unk0x78);
    m_archive->Unk0x004bf930(p_object->m_unk0x7c);
    m_archive->Unk0x004bf930(p_object->m_unk0x80);
    m_archive->Unk0x004bf930(p_object->m_unk0x84);
    return true;
}

// FUNCTION: KNIGHTRIDER 0x005305f0
bool CSizeOfVisitor::Unk0x005305f0(CUnkPairRecord* p_object)
{
    m_size += m_sizer->Unk0x004bfa10(*reinterpret_cast<const DaviString*>(&p_object->m_unk0x08));
    m_size += m_sizer->Unk0x004bfa00(p_object->m_unk0x0c);
    m_size += m_sizer->Unk0x004bfa10(*reinterpret_cast<const DaviString*>(&p_object->m_unk0x10));
    m_size += m_sizer->Unk0x004bfa00(p_object->m_unk0x14);
    m_size += m_sizer->Unk0x004bfa10(*reinterpret_cast<const DaviString*>(&p_object->m_unk0x18));
    m_size += m_sizer->Unk0x004bfa00(p_object->m_unk0x1c);
    m_size += m_sizer->Unk0x004bfa10(*reinterpret_cast<const DaviString*>(&p_object->m_unk0x20));
    m_size += m_sizer->Unk0x004bfa00(p_object->m_unk0x24);
    m_size += m_sizer->Unk0x004bfa10(*reinterpret_cast<const DaviString*>(&p_object->m_unk0x28));
    m_size += m_sizer->Unk0x004bfa00(p_object->m_unk0x2c);
    m_size += m_sizer->Unk0x004bfa10(*reinterpret_cast<const DaviString*>(&p_object->m_unk0x30));
    m_size += m_sizer->Unk0x004bfa00(p_object->m_unk0x34);
    m_size += m_sizer->Unk0x004bfa10(*reinterpret_cast<const DaviString*>(&p_object->m_unk0x38));
    m_size += m_sizer->Unk0x004bfa00(p_object->m_unk0x3c);
    m_size += m_sizer->Unk0x004bfa10(*reinterpret_cast<const DaviString*>(&p_object->m_unk0x40));
    m_size += m_sizer->Unk0x004bfa00(p_object->m_unk0x44);
    m_size += m_sizer->Unk0x004bfa10(*reinterpret_cast<const DaviString*>(&p_object->m_unk0x48));
    m_size += m_sizer->Unk0x004bfa00(p_object->m_unk0x4c);
    m_size += m_sizer->Unk0x004bfa10(*reinterpret_cast<const DaviString*>(&p_object->m_unk0x50));
    m_size += m_sizer->Unk0x004bfa00(p_object->m_unk0x54);
    m_size += m_sizer->Unk0x004bfa10(*reinterpret_cast<const DaviString*>(&p_object->m_unk0x58));
    m_size += m_sizer->Unk0x004bfa00(p_object->m_unk0x5c);
    m_size += m_sizer->Unk0x004bfa10(*reinterpret_cast<const DaviString*>(&p_object->m_unk0x60));
    m_size += m_sizer->Unk0x004bfa00(p_object->m_unk0x64);
    m_size += m_sizer->Unk0x004bfa10(*reinterpret_cast<const DaviString*>(&p_object->m_unk0x68));
    m_size += m_sizer->Unk0x004bfa00(p_object->m_unk0x6c);
    m_size += m_sizer->Unk0x004bfa10(*reinterpret_cast<const DaviString*>(&p_object->m_unk0x70));
    m_size += m_sizer->Unk0x004bfa00(p_object->m_unk0x74);
    m_size += m_sizer->Unk0x004bfa10(*reinterpret_cast<const DaviString*>(&p_object->m_unk0x78));
    m_size += m_sizer->Unk0x004bfa00(p_object->m_unk0x7c);
    m_size += m_sizer->Unk0x004bfa10(*reinterpret_cast<const DaviString*>(&p_object->m_unk0x80));
    m_size += m_sizer->Unk0x004bfa00(p_object->m_unk0x84);
    return true;
}

// FUNCTION: KNIGHTRIDER 0x0052f440
bool CLoadVisitor::Unk0x0052f440(CUnkProgress* p_object)
{
    DaviString text;
    int number8;
    m_archive->Unk0x004bf990(number8);
    reinterpret_cast<CUnk0x005314f0*>(p_object)->Unk0x005314f0(number8);
    m_archive->Unk0x004bf990(number8);
    reinterpret_cast<CUnk0x00531510*>(p_object)->Unk0x00531510(number8);
    m_archive->Unk0x004bf990(number8);
    {
        int copy = number8;
        reinterpret_cast<CUnk0x005314b0*>(p_object)->Unk0x005314b0(copy);
    }
    m_archive->Unk0x004bf990(number8);
    {
        int copy = number8;
        reinterpret_cast<CUnk0x00531490*>(p_object)->Unk0x00531490(copy);
    }
    m_archive->Unk0x004bf990(number8);
    reinterpret_cast<CUnk0x005314d0*>(p_object)->Unk0x005314d0(number8);
    m_archive->Unk0x004bf990(number8);
    {
        int copy = number8;
        reinterpret_cast<CUnk0x00531530*>(p_object)->Unk0x00531530(copy);
    }
    m_archive->Unk0x004bf990(number8);
    {
        int copy = number8;
        reinterpret_cast<CUnk0x00531550*>(p_object)->Unk0x00531550(copy);
    }
    m_archive->Unk0x004bf990(number8);
    {
        int copy = number8;
        reinterpret_cast<CUnk0x00531570*>(p_object)->Unk0x00531570(copy);
    }
    m_archive->Unk0x004bf990(number8);
    {
        int copy = number8;
        reinterpret_cast<CUnk0x00531590*>(p_object)->Unk0x00531590(copy);
    }
    m_archive->Unk0x004bf990(number8);
    {
        int copy = number8;
        reinterpret_cast<CUnk0x005315b0*>(p_object)->Unk0x005315b0(copy);
    }
    m_archive->Unk0x004bf9a0(text);
    reinterpret_cast<CUnk0x005315d0*>(p_object)->Unk0x005315d0(DaviString(text));
    m_archive->Unk0x004bf990(number8);
    reinterpret_cast<CUnk0x00531600*>(p_object)->Unk0x00531600(number8);
    return true;
}

// FUNCTION: KNIGHTRIDER 0x0052f5e0
bool CSaveVisitor::Unk0x0052f5e0(CUnkProgress* p_object)
{
    m_archive->Unk0x004bf930(p_object->m_unk0xa8);
    m_archive->Unk0x004bf930(p_object->m_unk0xac);
    m_archive->Unk0x004bf930(p_object->m_unk0xa0);
    m_archive->Unk0x004bf930(p_object->m_unk0x9c);
    m_archive->Unk0x004bf930(p_object->m_unk0xa4);
    m_archive->Unk0x004bf930(p_object->m_unk0xb0);
    m_archive->Unk0x004bf930(p_object->m_unk0xb4);
    m_archive->Unk0x004bf930(p_object->m_unk0xb8);
    m_archive->Unk0x004bf930(p_object->m_unk0xbc);
    m_archive->Unk0x004bf930(p_object->m_unk0xc0);
    m_archive->Unk0x004bf940(p_object->m_unk0xc4);
    m_archive->Unk0x004bf930(p_object->m_unk0xc8);
    return true;
}

// FUNCTION: KNIGHTRIDER 0x0052f6b0
bool CSizeOfVisitor::Unk0x0052f6b0(CUnkProgress* p_object)
{
    m_size += m_sizer->Unk0x004bfa00(p_object->m_unk0xa8);
    m_size += m_sizer->Unk0x004bfa00(p_object->m_unk0xac);
    m_size += m_sizer->Unk0x004bfa00(p_object->m_unk0xa0);
    m_size += m_sizer->Unk0x004bfa00(p_object->m_unk0x9c);
    m_size += m_sizer->Unk0x004bfa00(p_object->m_unk0xa4);
    m_size += m_sizer->Unk0x004bfa00(p_object->m_unk0xb0);
    m_size += m_sizer->Unk0x004bfa00(p_object->m_unk0xb4);
    m_size += m_sizer->Unk0x004bfa00(p_object->m_unk0xb8);
    m_size += m_sizer->Unk0x004bfa00(p_object->m_unk0xbc);
    m_size += m_sizer->Unk0x004bfa00(p_object->m_unk0xc0);
    m_size += m_sizer->Unk0x004bfa10(p_object->m_unk0xc4);
    m_size += m_sizer->Unk0x004bfa00(p_object->m_unk0xc8);
    return true;
}

// FUNCTION: KNIGHTRIDER 0x0052f8c0
bool CSizeOfVisitor::Unk0x0052f8c0(CUnk0x005323b0* p_list)
{
    for (int i = 0; i < p_list->m_count; i++) {
        m_size += m_sizer->Unk0x004bfa00(p_list->Item(i)->m_unk0x00);
        CUnkFlags* flags = p_list->Item(i);
        m_size += m_sizer->Unk0x004bf9f0(flags->m_unk0x04 ? false : flags->m_unk0x05);
    }
    return true;
}

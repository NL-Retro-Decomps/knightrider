// The destructor of an object that holds sixteen rows of pointers. The names are ours.

#include "davi_array.h"

class IniEntry;

class CUnkSixteenRows {
public:
    ~CUnkSixteenRows();

    DaviArray<IniEntry*> m_rows0; // 0x00
    DaviArray<IniEntry*> m_rows1; // 0x0c
    DaviArray<IniEntry*> m_rows2; // 0x18
    DaviArray<IniEntry*> m_rows3; // 0x24
    DaviArray<IniEntry*> m_rows4; // 0x30
    DaviArray<IniEntry*> m_rows5; // 0x3c
    DaviArray<IniEntry*> m_rows6; // 0x48
    DaviArray<IniEntry*> m_rows7; // 0x54
    DaviArray<IniEntry*> m_rows8; // 0x60
    DaviArray<IniEntry*> m_rows9; // 0x6c
    DaviArray<IniEntry*> m_rows10; // 0x78
    DaviArray<IniEntry*> m_rows11; // 0x84
    DaviArray<IniEntry*> m_rows12; // 0x90
    DaviArray<IniEntry*> m_rows13; // 0x9c
    DaviArray<IniEntry*> m_rows14; // 0xa8
    DaviArray<IniEntry*> m_rows15; // 0xb4
};

// FUNCTION: KNIGHTRIDER 0x004d58c0
CUnkSixteenRows::~CUnkSixteenRows() {}

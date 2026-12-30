// Taking the entered name over. CFormEnterName is the game's name (from its RTTI); the rest is ours.

#include "davi_string.h"

struct RaceMenuResult {
    int m_unk0x00;
    char m_unk0x04[8];
    int m_unk0x0c;
    int m_unk0x10;
};

class CUnk0x00547230 {
public:
    void Unk0x0053e670(RaceMenuResult* p_result); // small_families.cpp
};

class CUnk0x00532070 {
public:
    int Unk0x00532070(); // form_button_texts.cpp
};

class CUnk0x00531f80 {
public:
    bool Unk0x00531f80(int p_key, int p_time, int p_found); // handlers_and_factories.cpp
};

struct CUnkNameEntry {
    char m_unk0x00[0x80];
    int m_state; // 0x80
    char m_unk0x84[0x9c - 0x84];
    int m_found; // 0x9c
    char m_unk0xa0[0xbc - 0xa0];
    DaviString m_name; // 0xbc
};

class CFormEnterName {
public:
    void Unk0x005431f0(RaceMenuResult* p_result);

    char m_unk0x00[0x28c];
    int m_unk0x28c;
    char m_unk0x290[0x2c4 - 0x290];
    CUnkNameEntry* m_entry; // 0x2c4
};

// FUNCTION: KNIGHTRIDER 0x005431f0
void CFormEnterName::Unk0x005431f0(RaceMenuResult* p_result)
{
    DaviString name;
    switch (m_unk0x28c) {
    default:
        reinterpret_cast<CUnk0x00547230*>(this)->Unk0x0053e670(p_result);
        break;
    case 1: {
        int found = m_entry->m_found;
        int time = reinterpret_cast<CUnk0x00532070*>(reinterpret_cast<char*>(m_entry) + 0xa8)->Unk0x00532070();
        name = m_entry->m_name;
        reinterpret_cast<CUnk0x00531f80*>(reinterpret_cast<char*>(m_entry) + 0x1c8)
            ->Unk0x00531f80(time, reinterpret_cast<int>(&name), found);
        m_entry->m_state = 3;
        p_result->m_unk0x0c = 9;
        p_result->m_unk0x10 = -1;
        p_result->m_unk0x00 = 0;
        break;
    }
    }
}

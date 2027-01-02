// Small lookups and sound methods. The class names are not known; they and the member names are ours.

#include "checked_list.h"
#include "davi_string.h"

class CLeaf0x004cc090 {
public:
    int Unk0x004cc090();
};

class CLeaf0x004cc0a0 {
public:
    int Unk0x004cc0a0();
};

class CLeaf0x00422820 {
public:
    int Unk0x00422820(void* p_unk);
};

class CUnk0x00422840 : public CLeaf0x00422820 {
public:
    int Unk0x00422840(void* p_item, int p_current);
};

// The first of the item's two numbers, or the second when the first is the current one.
// FUNCTION: KNIGHTRIDER 0x00422840
int CUnk0x00422840::Unk0x00422840(void* p_item, int p_current)
{
    int first = Unk0x00422820(reinterpret_cast<void*>(static_cast<CLeaf0x004cc090*>(p_item)->Unk0x004cc090()));
    int second = Unk0x00422820(reinterpret_cast<void*>(static_cast<CLeaf0x004cc0a0*>(p_item)->Unk0x004cc0a0()));
    if (p_current == first) {
        return second;
    }
    return first;
}

class CUnkTextList {
public:
    int Unk0x00421dc0(const DaviString& p_text);

    char m_unk0x00[0x10];
    DaviString* m_items; // 0x10
    int m_count;         // 0x14
};

// FUNCTION: KNIGHTRIDER 0x00421dc0
int CUnkTextList::Unk0x00421dc0(const DaviString& p_text)
{
    for (int i = 0; i < m_count; i++) {
        if (m_items[i] == p_text) {
            return i;
        }
    }
    return -1;
}

class CUnkKeyed0x00532370 {
public:
    int m_key;
};

class CUnk0x00532370 {
public:
    CUnkKeyed0x00532370* Unk0x00532370(int p_key);

    char m_unk0x00[8];
    CUnkKeyed0x00532370** m_items; // 0x08
    int m_count;                   // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x00532370
CUnkKeyed0x00532370* CUnk0x00532370::Unk0x00532370(int p_key)
{
    for (int i = 0; i < m_count; i++) {
        if (m_items[i]->m_key == p_key) {
            return m_items[i];
        }
    }
    return m_items[0];
}

class CUnk0x00530cd0 {
public:
    int Unk0x00530cd0();
};

struct CUnkEntry0x0043fc20 {
    int m_unk0x00[2];
    CUnk0x00530cd0* m_object; // 0x08
};

class CUnk0x0043fc20 {
public:
    int Unk0x0043fc20(int p_number);

    char m_unk0x00[0xc];
    CUnkEntry0x0043fc20** m_items; // 0x0c
    int m_count;                   // 0x10
};

// FUNCTION: KNIGHTRIDER 0x0043fc20
int CUnk0x0043fc20::Unk0x0043fc20(int p_number)
{
    for (int i = 0; i < m_count; i++) {
        if (m_items[i]->m_object->Unk0x00530cd0() == p_number) {
            return i;
        }
    }
    return 0;
}

class CUnkFormSound {
public:
    void Unk0x004d3680(bool p_unk);
    void Unk0x004d36b0(); // window_button_handlers.cpp
};

class CUnkBankUser {
public:
    bool Unk0x004d3700();
};

struct CUnkSoundBank0x00430000 {
    char m_unk0x00[0x1c];
    CheckedList<CUnkFormSound*> m_sounds; // 0x1c
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4;

#define SOUND(index) reinterpret_cast<CUnkSoundBank0x00430000*>(g_unk0x0065b5f4)->m_sounds[index]

class CUnk0x004308f0 {
public:
    void Unk0x004308f0(int p_value);

    char m_unk0x000[0x424];
    int m_sound; // 0x424
    char m_unk0x428[0x144];
    int m_value; // 0x56c
};

// FUNCTION: KNIGHTRIDER 0x004308f0
void CUnk0x004308f0::Unk0x004308f0(int p_value)
{
    if (m_value != p_value && p_value) {
        SOUND(m_sound)->Unk0x004d3680(0);
    }
    m_value = p_value;
}

class CUnk0x004307e0 {
public:
    void Unk0x004307e0(int p_unused);

    char m_unk0x000[0x3ec];
    int m_sound; // 0x3ec
    char m_unk0x3f0[0x1c];
    bool m_on; // 0x40c
};

// FUNCTION: KNIGHTRIDER 0x004307e0
void CUnk0x004307e0::Unk0x004307e0(int p_unused)
{
    if (m_on && !reinterpret_cast<CUnkBankUser*>(SOUND(m_sound))->Unk0x004d3700()) {
        m_sound = -1;
        m_on = false;
    }
}

class CAudibleVehicleHorn {
public:
    void Unk0x004feeb0(int p_unused);

    char m_unk0x00[0x14];
    int m_sound; // 0x14
    bool m_on;   // 0x18
};

// FUNCTION: KNIGHTRIDER 0x004feeb0
void CAudibleVehicleHorn::Unk0x004feeb0(int p_unused)
{
    if (m_on && reinterpret_cast<CUnkBankUser*>(SOUND(m_sound))->Unk0x004d3700()) {
        SOUND(m_sound)->Unk0x004d3680(0);
    }
}

class CUnkSoundPicker {
public:
    void Unk0x0042ebd0();

    char m_unk0x00[0x428];
    int m_first;    // 0x428
    int m_unk0x42c; // 0x42c
    int m_second;   // 0x430
    int m_third;    // 0x434
};

// FUNCTION: KNIGHTRIDER 0x0042ebd0
void CUnkSoundPicker::Unk0x0042ebd0()
{
    CUnkFormSound* sound = SOUND(m_first);
    if (reinterpret_cast<CUnkBankUser*>(sound)->Unk0x004d3700()) {
        sound->Unk0x004d36b0();
    }
    else {
        SOUND(m_third)->Unk0x004d3680(0);
    }
    SOUND(m_second)->Unk0x004d36b0();
}

struct CUnkBriefingSubject {
    char m_unk0x00[0xc];
    int m_busy; // 0x0c
};

struct CUnkBriefingEvent {
    CUnkBriefingSubject* m_subject; // 0x00
};

class CUnkBriefing {
public:
    bool Unk0x0040d640(CUnkBriefingEvent* p_event, int p_unused);

    char m_unk0x00[0x30];
    int m_voice; // 0x30
    char m_unk0x34[0x8c - 0x34];
    bool m_done; // 0x8c
};

// Stops the briefing's voice, if it has one that plays.
// FUNCTION: KNIGHTRIDER 0x0040d640
bool CUnkBriefing::Unk0x0040d640(CUnkBriefingEvent* p_event, int p_unused)
{
    if (p_event->m_subject->m_busy) {
        return false;
    }
    if (m_voice != -1) {
        CUnkFormSound* sound = SOUND(m_voice);
        if (reinterpret_cast<CUnkBankUser*>(sound)->Unk0x004d3700()) {
            sound->Unk0x004d36b0();
        }
    }
    return m_done = true;
}

// The two volumes of the menus, a few searches and short methods around them. The names are ours.

#include <string.h>

#include "davi_array.h"
#include "davi_string.h"
#include "ini_raw_text.h"

#pragma auto_inline(off)

extern const float g_unk0x0060e420; // 1.0

class CUnkNamedValues {
public:
    void Unk0x004d3400(const char* p_name, int p_value); // sound_sources_and_lookups.cpp

    char m_unk0x00[0x0c];
};

class CUnkPair0x004d35a0 {
public:
    void Unk0x004d35a0(); // tiny_calls2.cpp
};

class CUnk0x004d2870 {
public:
    void Unk0x004d29f0(const char* p_name, int p_value);

    char m_unk0x00[0x10];
    CUnkNamedValues m_values;     // 0x10
    CUnkPair0x004d35a0** m_sounds; // 0x1c
    int m_count;                  // 0x20
    char m_unk0x24[0x38 - 0x24];
    bool m_on; // 0x38
};

extern CUnk0x004d2870* g_unk0x0065b5f4;

class CUnkProviderUser {
public:
    bool Unk0x004e85a0(int* p_provider); // leaf_methods_three.cpp
};

class CUnkVolumes {
public:
    void Unk0x004e87d0(float p_volume);
    void Unk0x004e8820(float p_volume);
    void Unk0x004e8870(bool p_on);
    void Unk0x004e88c0(bool p_on);
    void Unk0x004e8910(float p_time);
    bool Unk0x004e86c0(int* p_voice); // effect_and_level_forwards.cpp
    void Unk0x004e8710(int* p_first, int* p_second, int p_firstVolume, int p_secondVolume);

    char m_unk0x00[0x38];
    float m_first;  // 0x38
    float m_second; // 0x3c
    bool m_firstOn;  // 0x40
    bool m_secondOn; // 0x41
    char m_unk0x42[2];
    float m_firstSet;  // 0x44
    float m_secondSet; // 0x48
};

// FUNCTION: KNIGHTRIDER 0x004e87d0
void CUnkVolumes::Unk0x004e87d0(float p_volume)
{
    float volume = p_volume * 0.01f;
    m_second = volume;
    m_secondSet = volume;
    g_unk0x0065b5f4->Unk0x004d29f0("SFX", m_secondOn ? static_cast<int>(volume * 100.0f) : 0);
}

// FUNCTION: KNIGHTRIDER 0x004e8820
void CUnkVolumes::Unk0x004e8820(float p_volume)
{
    float volume = p_volume * 0.01f;
    m_first = volume;
    m_firstSet = volume;
    g_unk0x0065b5f4->Unk0x004d29f0("MUSIC", m_firstOn ? static_cast<int>(volume * 100.0f) : 0);
}

// FUNCTION: KNIGHTRIDER 0x004e8870
void CUnkVolumes::Unk0x004e8870(bool p_on)
{
    m_secondOn = p_on;
    g_unk0x0065b5f4->Unk0x004d29f0("SFX", p_on ? static_cast<int>(m_second * 100.0f) : 0);
}

// FUNCTION: KNIGHTRIDER 0x004e88c0
void CUnkVolumes::Unk0x004e88c0(bool p_on)
{
    m_firstOn = p_on;
    g_unk0x0065b5f4->Unk0x004d29f0("MUSIC", p_on ? static_cast<int>(m_first * 100.0f) : 0);
}

class CUnkFraction {
public:
    void Unk0x004e7b30(float p_value);

    float m_value;
};

// FUNCTION: KNIGHTRIDER 0x004e7b30
void CUnkFraction::Unk0x004e7b30(float p_value)
{
    if (p_value < 0.0f) {
        m_value = 0.0f;
    }
    else if (p_value > g_unk0x0060e420) {
        m_value = 1.0f;
    }
    else {
        m_value = p_value;
    }
}

class CUnkPathed {
public:
    const DaviString& Unk0x004e8a50();
};

struct CUnkNamedRecord {
    DaviString m_unk0x00[8];
};

class CUnkNamedRecords {
public:
    CUnkNamedRecord* Unk0x004d4480(const DaviString& p_name) const; // leaf_methods_three.cpp
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4; // leaf_methods_five.cpp

// FUNCTION: KNIGHTRIDER 0x004e8a50
const DaviString& CUnkPathed::Unk0x004e8a50()
{
    return reinterpret_cast<CUnkNamedRecords*>(reinterpret_cast<char*>(g_unk0x0065b5f4) + 4)
        ->Unk0x004d4480(*reinterpret_cast<const DaviString*>(this))
        ->m_unk0x00[7];
}

int ComparePath(const char* p_a, const char* p_b);

// FUNCTION: KNIGHTRIDER 0x004e83b0
int Unk0x004e83b0(CUnkPathed* p_path, const DaviString& p_name)
{
    return ComparePath(p_path->Unk0x004e8a50().Text(), p_name.Text());
}

struct CUnkHoldsName {
    char m_unk0x00[8];
    DaviString m_name; // 0x08
};

class CUnkNamedList {
public:
    int Unk0x004efb60(const DaviString& p_name);

    char m_unk0x00[8];
    CUnkHoldsName** m_items; // 0x08
    int m_count;             // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x004efb60
int CUnkNamedList::Unk0x004efb60(const DaviString& p_name)
{
    for (int i = 0; i < m_count; i++) {
        if (!_strcmpi(m_items[i]->m_name.Text(), p_name.Text())) {
            return i;
        }
    }
    return -1;
}

void Unk0x004de660(void* p_block);

// GLOBAL: KNIGHTRIDER 0x0065bbe0
int g_unk0x0065bbe0;

// What a PackedText holds. It gives its memory back when it goes.
struct CUnkPackedParts {
    void* m_block; // 0x00
    int m_size;    // 0x04
    int m_unk0x08;
    bool m_owns; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x004e17a0
PackedText::~PackedText()
{
    CUnkPackedParts* parts = reinterpret_cast<CUnkPackedParts*>(this);
    void* block = parts->m_block;
    if (block && parts->m_owns) {
        g_unk0x0065bbe0 += parts->m_size;
        Unk0x004de660(block);
    }
}

class CUnkTextPair {
public:
    CUnkTextPair(DaviString p_text, int p_first, int p_second);

    DaviString m_text; // 0x00
    int m_first;       // 0x04
    int m_second;      // 0x08
};

// FUNCTION: KNIGHTRIDER 0x004e82b0
CUnkTextPair::CUnkTextPair(DaviString p_text, int p_first, int p_second)
    : m_text(p_text), m_first(p_first), m_second(p_second)
{
}

class CUnkOpenedText {
public:
    CUnkOpenedText(const char* p_path);
    bool Unk0x004dffe0(const char* p_path);
    bool Opened() const { return m_unk0x04 != 0; }

    DaviString m_text; // 0x00
    int m_unk0x04;
    bool m_unk0x08;
};

// FUNCTION: KNIGHTRIDER 0x004dffe0
bool CUnkOpenedText::Unk0x004dffe0(const char* p_path)
{
    m_text = *reinterpret_cast<const DaviString*>(p_path);
    m_text.TrimLeft();
    m_text.TrimRight();
    const char* text = m_text.Text();
    if (strcmp(text, "") == 0) {
        m_unk0x04 = 0;
    }
    else if (strcmp(text, "*") == 0) {
        m_unk0x04 = 1;
    }
    else if (text[0] == '*') {
        m_unk0x04 = 3;
        m_text.Remove(0, 1);
    }
    else if (m_text.Text()[m_text.Length() - 1] == '*') {
        m_unk0x04 = 2;
        m_text.Remove(m_text.Length() - 1, 1);
    }
    else if (!strchr(text, '*')) {
        m_unk0x04 = 4;
    }
    else {
        m_unk0x04 = 0;
    }
    return Opened();
}

// FUNCTION: KNIGHTRIDER 0x004dffb0
CUnkOpenedText::CUnkOpenedText(const char* p_path)
{
    m_unk0x04 = 0;
    m_unk0x08 = false;
    Unk0x004dffe0(p_path);
}

class CUnkListedEntry {
public:
    void Unk0x004e8a70();
};

// STUB: KNIGHTRIDER 0x004e8a70
void CUnkListedEntry::Unk0x004e8a70()
{
}

class CUnkBatch {
public:
    void Unk0x004e8a10();

    char m_unk0x00[0x1c];
    DaviArray<CUnkListedEntry*> m_entries; // 0x1c
    char m_unk0x28[0x34 - 0x28];
    int m_depth; // 0x34
};

// FUNCTION: KNIGHTRIDER 0x004e8a10
void CUnkBatch::Unk0x004e8a10()
{
    if (--m_depth == 0) {
        for (int i = 0; i < m_entries.Count(); i++) {
            m_entries[i]->Unk0x004e8a70();
        }
        m_entries.Clear(false);
    }
}

// FUNCTION: KNIGHTRIDER 0x004d29f0
void CUnk0x004d2870::Unk0x004d29f0(const char* p_name, int p_value)
{
    m_values.Unk0x004d3400(p_name, p_value);
    int count = m_count;
    for (int i = 0; i < count; i++) {
        m_sounds[i]->Unk0x004d35a0();
    }
}

// Moves both volumes towards the set ones, half of the range per second.
// FUNCTION: KNIGHTRIDER 0x004e8910
void CUnkVolumes::Unk0x004e8910(float p_time)
{
    bool changed = false;
    if (m_firstOn || m_secondOn) {
        if (m_first != m_firstSet) {
            if (m_first < m_firstSet) {
                m_first += p_time * 0.5f;
                if (m_first > m_firstSet) {
                    m_first = m_firstSet;
                }
            }
            else {
                m_first -= p_time * 0.5f;
                if (m_first < m_firstSet) {
                    m_first = m_firstSet;
                }
            }
            changed = true;
        }
        if (m_second != m_secondSet) {
            if (m_second < m_secondSet) {
                m_second += p_time * 0.5f;
                if (m_second > m_secondSet) {
                    m_second = m_secondSet;
                }
            }
            else {
                m_second -= p_time * 0.5f;
                if (m_second < m_secondSet) {
                    m_second = m_secondSet;
                }
            }
            changed = true;
        }
        if (changed) {
            Unk0x004e8820(m_first * 100.0f);
            Unk0x004e87d0(m_second * 100.0f);
        }
    }
}

// GLOBAL: KNIGHTRIDER 0x00613d48
int g_unk0x00613d48[3] = {0, 1, 2};

// GLOBAL: KNIGHTRIDER 0x00613d54
int g_unk0x00613d54[3] = {3, 0, 2};

// Starts the voices of two chosen kinds, gives the kinds that play, and sets both volumes.
// Does not match yet: only the end of the second table has another name.
// FUNCTION: KNIGHTRIDER 0x004e8710
void CUnkVolumes::Unk0x004e8710(int* p_first, int* p_second, int p_firstVolume, int p_secondVolume)
{
    if (!g_unk0x0065b5f4->m_on) {
        return;
    }
    int kind = *p_first;
    int voice = g_unk0x00613d48[kind];
    reinterpret_cast<CUnkProviderUser*>(this)->Unk0x004e85a0(&voice);
    int i = 0;
    for (int* iat = g_unk0x00613d48; iat < g_unk0x00613d48 + 3; iat++, i++) {
        if (voice == *iat) {
            kind = i;
            break;
        }
    }
    *p_first = kind;

    kind = *p_second;
    int other = g_unk0x00613d54[kind];
    Unk0x004e86c0(&other);
    int j = 0;
    for (int* jat = g_unk0x00613d54; jat < g_unk0x00613d54 + 3; jat++, j++) {
        if (other == *jat) {
            kind = j;
            break;
        }
    }
    *p_second = kind;

    Unk0x004e8820(static_cast<float>(p_firstVolume));
    Unk0x004e87d0(static_cast<float>(p_secondVolume));
}

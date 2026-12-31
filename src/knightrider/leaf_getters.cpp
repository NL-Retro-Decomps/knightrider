// Class names NiProperty, CForceSystem, CAICheapTrafficVehicleArgs and
// CAIGoalBash come from the program (data/classes.tsv). The other class
// names, all function names and all members are ours, marked guessed.

// GLOBAL: KNIGHTRIDER 0x0065cc70
int g_unk0x0065cc70;

extern const float g_unk0x0060e420;

class NiProperty {
public:
    void* Unk0x00403e00();
};

// FUNCTION: KNIGHTRIDER 0x00403e00
void* NiProperty::Unk0x00403e00()
{
    return &g_unk0x0065cc70;
}

#include "ni_texturing_property.h"

// FUNCTION: KNIGHTRIDER 0x00403e10
NiTexturingProperty::NiTexturingProperty()
    : m_unk0x04(0)
{
    m_unk0x04 = 0;
    m_unk0x08 = 3;
    m_unk0x0c = 0;
    m_unk0x10 = 0;
    m_unk0x14 = 0;
    m_unk0x16 = -75;
}

class CUnk0x00486300 { // name guessed
public:
    float Unk0x00486300();

    float m_unk0x00; // name guessed
    char m_unk0x04[0x04];
    float m_unk0x08; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00486300
float CUnk0x00486300::Unk0x00486300()
{
    return m_unk0x08 - m_unk0x00;
}

class CUnk0x004862f0 { // name guessed
public:
    float Unk0x004862f0();

    char m_unk0x00[0x04];
    float m_unk0x04; // name guessed
    char m_unk0x08[0x04];
    float m_unk0x0c; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004862f0
float CUnk0x004862f0::Unk0x004862f0()
{
    return m_unk0x0c - m_unk0x04;
}

class CForceSystem {
public:
    int Unk0x004cab40(int p_unk); // name guessed

    char m_unk0x00[0x08];
    int m_unk0x08; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004cab40
int CForceSystem::Unk0x004cab40(int p_unk)
{
    return m_unk0x08;
}

class CAICheapTrafficVehicleArgs {
public:
    int Unk0x00520900(int p_unk1, int p_unk2); // name guessed

    char m_unk0x00[0x5c];
    int m_unk0x5c; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00520900
int CAICheapTrafficVehicleArgs::Unk0x00520900(int p_unk1, int p_unk2)
{
    return m_unk0x5c;
}

class CAIGoalBash {
public:
    int Unk0x00523a50();
};

// FUNCTION: KNIGHTRIDER 0x00523a50
int CAIGoalBash::Unk0x00523a50()
{
    return 0x7fffffff;
}

class CUnk0x0052ee70 { // name guessed
public:
    int Unk0x0052ee70();

    class CUnk0x0052ee70Target { // name guessed
    public:
        char m_unk0x00[0x08];
        int m_unk0x08; // name guessed
    };

    CUnk0x0052ee70Target* m_unk0x00; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x0052ee70
int CUnk0x0052ee70::Unk0x0052ee70()
{
    return m_unk0x00->m_unk0x08;
}

class CSkiModeController {
public:
    float Unk0x00428880();
};

// FUNCTION: KNIGHTRIDER 0x00428880
float CSkiModeController::Unk0x00428880()
{
    return g_unk0x0060e420;
}

class CUnk0x004ca620 { // name guessed
public:
    void Unk0x004ca620();

    char m_unk0x00[0x08];
    int m_unk0x08; // name guessed
    char m_unk0x0c[0x0c];
    int m_unk0x18; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004ca620
void CUnk0x004ca620::Unk0x004ca620()
{
    m_unk0x08 = m_unk0x18;
}

class CUnk0x004ba780 { // name guessed
public:
    bool Unk0x004ba780();

    char m_unk0x00[0x1c];
    int m_unk0x1c; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004ba780
bool CUnk0x004ba780::Unk0x004ba780()
{
    return m_unk0x1c != 1 ? true : false;
}

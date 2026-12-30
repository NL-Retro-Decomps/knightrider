// The destructor of the sound engine. The class name is the game's (from its RTTI); the member and helper names
// are ours.

#include "davi_array.h"
#include "davi_string.h"

#pragma auto_inline(off)

class CLeaf0x004d4460 {
public:
    void Unk0x004d4460();
};

struct CUnkEngineEntry {
    ~CUnkEngineEntry() { reinterpret_cast<CLeaf0x004d4460*>(this)->Unk0x004d4460(); }

    char m_unk0x00[0x30];
};

struct CUnkEngineName {
    DaviString m_name;
    int m_unk0x04;
};

class CUnkVoiceFactory {
public:
    void Unk0x004d7630(); // leaf_methods_three.cpp
};

class CUnkRows0x004d88e0 {
public:
    void Unk0x004d88e0(); // row_clearers.cpp
};

class CUnk0x004d6c80 {
public:
    ~CUnk0x004d6c80(); // leaf_constructors_two.cpp
};

extern void(__stdcall* g_unk0x006adec0)(void*);
struct CUnkSoundBank;
extern CUnkSoundBank* g_unk0x0065b5fc; // voice_factory.cpp

struct CUnkSoundBank {
    void Unk0x004d6e00();

    char m_unk0x00[0x1c];
    void* m_unk0x1c;
    char m_unk0x20[0x220 - 0x20];
    void* m_unk0x220;
    char m_unk0x224[0x230 - 0x224];
    void* m_unk0x230;
    char m_unk0x234[0x268 - 0x234];
    char m_unk0x268[0x294 - 0x268];
    char m_unk0x294[4];
};

CUnkSoundBank* Unk0x004d6cc0();

class CSndEngine {
public:
    virtual ~CSndEngine();

    void Unk0x004d2f20();
    void Unk0x004d2ec0(); // leaf_methods_three.cpp

    DaviArray<CUnkEngineEntry> m_unk0x04;
    DaviArray<CUnkEngineName> m_unk0x10;
    DaviArray<int> m_unk0x1c;
    DaviArray<int> m_unk0x28;
    char m_unk0x34[0x18];
    bool m_unk0x4c;
};

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x004d2f20
void CSndEngine::Unk0x004d2f20()
{
    Unk0x004d2ec0();
    m_unk0x04.Clear(true);
    m_unk0x10.Clear(true);
}

// FUNCTION: KNIGHTRIDER 0x004d6e00
void CUnkSoundBank::Unk0x004d6e00()
{
    reinterpret_cast<CUnkVoiceFactory*>(m_unk0x268)->Unk0x004d7630();
    reinterpret_cast<CUnkRows0x004d88e0*>(m_unk0x294)->Unk0x004d88e0();
    if (m_unk0x220) {
        g_unk0x006adec0(m_unk0x220);
        m_unk0x220 = 0;
    }
    if (m_unk0x230) {
        g_unk0x006adec0(m_unk0x230);
        m_unk0x230 = 0;
    }
    if (m_unk0x1c) {
        g_unk0x006adec0(m_unk0x1c);
        m_unk0x1c = 0;
    }
    reinterpret_cast<void(__stdcall*)()>(g_unk0x006adec0)();
    if (g_unk0x0065b5fc) {
        delete reinterpret_cast<CUnk0x004d6c80*>(g_unk0x0065b5fc);
        g_unk0x0065b5fc = 0;
    }
}

// FUNCTION: KNIGHTRIDER 0x004d2780
CSndEngine::~CSndEngine()
{
    Unk0x004d2f20();
    Unk0x004d6cc0()->Unk0x004d6e00();
    m_unk0x4c = false;
}

// SYNTHETIC: KNIGHTRIDER 0x004d2760
// CSndEngine::`scalar deleting destructor'

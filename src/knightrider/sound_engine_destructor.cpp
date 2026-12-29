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

struct CUnkSoundBank {
    void Unk0x004d6e00();
};

CUnkSoundBank* Unk0x004d6cc0();

class CSndEngine {
public:
    virtual ~CSndEngine();

    void Unk0x004d2f20();

    DaviArray<CUnkEngineEntry> m_unk0x04;
    DaviArray<CUnkEngineName> m_unk0x10;
    DaviArray<int> m_unk0x1c;
    DaviArray<int> m_unk0x28;
    char m_unk0x34[0x18];
    bool m_unk0x4c;
};

#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x004d2f20
void CSndEngine::Unk0x004d2f20()
{
}

// STUB: KNIGHTRIDER 0x004d6e00
void CUnkSoundBank::Unk0x004d6e00()
{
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

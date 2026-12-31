// Emptying the physical environment of a level. All the names here are ours.

#include "davi_array.h"

class CUnkNamedBlock {
public:
    void Unk0x004cb060(); // leaf_methods_three.cpp; LIKELY the destructor

    ~CUnkNamedBlock() { Unk0x004cb060(); }
};

class CUnkEnvironment {
public:
    ~CUnkEnvironment();
};

class CUnkSecond {
public:
    virtual void V00();
    virtual ~CUnkSecond(); // vtable+0x04
};

class CUnkFifth {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual ~CUnkFifth(); // vtable+0x14
};

struct IniEntry;

class CUnkPhysicsRoom {
public:
    void Unk0x004d0870();

    char m_unk0x00[0x14];
    CUnkEnvironment* m_environment; // 0x14
    DaviArray<CUnkSecond*> m_second; // 0x18
    char m_unk0x24[0x48 - 0x24];
    DaviArray<CUnkNamedBlock*> m_blocks; // 0x48
    char m_unk0x54[0x60 - 0x54];
    DaviArray<CUnkFifth*> m_fifth; // 0x60
    char m_unk0x6c[0x8d - 0x6c];
    bool m_clearing; // 0x8d
};

// FUNCTION: KNIGHTRIDER 0x004d0870
void CUnkPhysicsRoom::Unk0x004d0870()
{
    m_clearing = true;
    delete m_environment;
    for (int i = 0; i < m_blocks.Count(); i++) {
        delete m_blocks[i];
    }
    // The linker kept one copy of Clear for all rows of pointers (0x004b3c10, ini_file.cpp). Through a pointer
    // it stays a call.
    void (DaviArray<IniEntry*>::*clear)(bool) = &DaviArray<IniEntry*>::Clear;
    (reinterpret_cast<DaviArray<IniEntry*>*>(&m_blocks)->*clear)(false);
    for (int j = 0; j < m_fifth.Count(); j++) {
        delete m_fifth[j];
    }
    m_fifth.Clear(false);
    for (int k = 0; k < m_second.Count(); k++) {
        delete m_second[k];
    }
    m_second.Clear(false);
    m_clearing = false;
}

// How a force system is made. CForceSystem is the game's name (from its RTTI); the other names and the parameter
// types are ours.

#include "davi_string.h"

class CUnkForceState {
public:
    CUnkForceState(); // at 0x004ca9c0

    char m_unk0x00[0xa8];
    bool m_unk0xa8;
    char m_unk0xa9[3];
};

#pragma auto_inline(off)
class CUnkTrail {
public:
    void Unk0x004ca9e0(); // small_fills.cpp
};

// FUNCTION: KNIGHTRIDER 0x004ca9c0
CUnkForceState::CUnkForceState()
{
    m_unk0xa8 = false;
    reinterpret_cast<CUnkTrail*>(this)->Unk0x004ca9e0();
}
#pragma auto_inline(on)

class CForceSystemType {
public:
    char m_unk0x00[0x08];
    int m_systems; // 0x08
};

class CForceSystem {
public:
    CForceSystem(int p_unk, const DaviString& p_name, CForceSystemType* p_owner);
    virtual ~CForceSystem();

    int m_unk0x04;
    CUnkForceState* m_state; // 0x08
    int m_unk0x0c;
    DaviString m_name; // 0x10
    bool m_unk0x14;
    CForceSystemType* m_owner; // 0x18
};

// FUNCTION: KNIGHTRIDER 0x004caad0
CForceSystem::CForceSystem(int p_unk, const DaviString& p_name, CForceSystemType* p_owner)
    : m_unk0x0c(0), m_name(p_name), m_unk0x14(false), m_owner(p_owner)
{
    m_unk0x04 = p_unk;
    m_state = new CUnkForceState;
    m_owner->m_systems++;
}

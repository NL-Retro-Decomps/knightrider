// The state of the memory card. CMemoryCardGameState is the game's name (from its RTTI), the others are ours. A file
// of its own: here the original calls CDaviRC::DeleteThis.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CUnk0x005519d0 {
public:
    void* Unk0x005519d0(); // trivial_methods.cpp
};

class CUnk0x005339d0 {
public:
    void Unk0x005339d0(DaviString p_value); // leaf_methods_requesters.cpp
};

class CUnk0x004a6b10 {
public:
    int Unk0x004a6b10(); // trivial_methods.cpp

    int m_unk0x00;
};

class CUnkHeld : public CDaviRC {};

class CUnkCallee0x004be8a0 {
public:
    void Unk0x004be8a0(int p_unk, CDaviRCPtr<CUnkHeld> p_held); // small_methods2.cpp
};

class CUnkCardData : public CDaviRC {
public:
    virtual void V04();
    virtual unsigned int Size();                      // vtable+0x08
    virtual void Write(void* p_buffer, int* p_check); // vtable+0x0c
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual bool V38();
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004bfea0
CUnkCardData* Unk0x004bfea0(int p_unk)
{
    return 0;
}
#pragma auto_inline(on)

class CUnkCardSource {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void Write(void* p_buffer); // vtable+0x0c
};

class CMemoryCardGameState {
public:
    void Unk0x00533920();
    CUnk0x005519d0* Unk0x00590a30() const; // the engine's: gives the member at 0x30

    char m_unk0x00[0x30];
    CUnkCardSource* m_source;          // 0x30
    CUnk0x004a6b10 m_menu;             // 0x34
    CDaviRCPtr<CUnkCardData> m_card;   // 0x38
    char m_unk0x3c[0x40 - 0x3c];
    int m_check;    // 0x40
    bool m_unk0x44; // 0x44
};

struct CUnkCardMenu {
    char m_unk0x00[0x64];
    int m_check; // 0x64
};

// The engine's own.
#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x00590a30
// CMemoryCardGameState::Unk0x00590a30

CUnk0x005519d0* CMemoryCardGameState::Unk0x00590a30() const
{
    return 0;
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x00533920
void CMemoryCardGameState::Unk0x00533920()
{
    m_card = Unk0x004bfea0(0);
    m_unk0x44 = m_card->V38();
    void* buffer = reinterpret_cast<void*>(m_card->Size());
    m_source->Write(buffer);
    m_card->Write(buffer, &m_check);
    operator delete(buffer);
    reinterpret_cast<CUnk0x005339d0*>(m_menu.Unk0x004a6b10())
        ->Unk0x005339d0(*static_cast<DaviString*>(Unk0x00590a30()->Unk0x005519d0()));
    reinterpret_cast<CUnkCardMenu*>(m_menu.m_unk0x00)->m_check = m_check;
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(0, static_cast<CUnkHeld*>(0));
}

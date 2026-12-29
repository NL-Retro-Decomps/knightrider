// The class definition is in race_menu_state_window_loader.h, shared with race_menu_state.cpp.

#include "race_menu_state_window_loader.h"

// Matched in small_methods2.cpp.
class CUnk0x0051da00 {
public:
    void Unk0x0051da00();
};

class CUnkCallee0x004be8a0 {
public:
    void Unk0x004be8a0(int p_unk, CDaviRCPtr<CUnkHeld> p_held); // matched in small_methods2.cpp
};

class CUnkTagged {
public:
    char m_unk0x00[0x44];
    int m_unk0x44;
};

class CUnkTaggedList {
public:
    CUnkTagged* Unk0x0051c6c0(int p_tag); // leaf_methods_four.cpp
};

struct CUnkWindowRequest {
    int m_unk0x00[3];
    int m_tag; // 0x0c
    int m_unk0x10[3];
};

// The part of the race menu's state that the loader reads.
struct CUnkWindowSource {
    char m_unk0x00[0x28];
    CUnkTaggedList* m_windows;  // 0x28
    char m_unk0x2c[4];
    CUnkWindowRequest m_request; // 0x30
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0051d930
CRaceMenuStateWindowLoader::CRaceMenuStateWindowLoader(CRaceMenuState* p_state)
    : CRaceMenuStateBase(0, CDaviRCPtr<CUnkHeld>()), m_unk0x28(p_state), m_unk0x2c(-1), m_unk0x30(0)
{
    CUnkWindowSource* source = reinterpret_cast<CUnkWindowSource*>(p_state);
    CUnkWindowRequest request = source->m_request;
    int tag = request.m_tag;
    CUnkTaggedList* windows = source->m_windows;
    m_unk0x2c = tag;
    CUnkTagged* found = windows->Unk0x0051c6c0(tag);
    m_unk0x30 = found;
    if (found->m_unk0x44) {
        reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(3, CDaviRCPtr<CUnkHeld>());
        m_unk0x14 = true;
    }
    else {
        reinterpret_cast<CUnk0x0051da00*>(this)->Unk0x0051da00();
    }
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0051da20
void CRaceMenuStateWindowLoader::Unk0x0051da20(void* p_unk)
{
    switch (m_unk0x10) {
    case 1:
        V40(p_unk);
        break;
    case 2:
        V44(p_unk);
        break;
    }
}

// Deleting destructors. A destructor marked STUB is not matched yet.
#pragma auto_inline(off)

// SYNTHETIC: KNIGHTRIDER 0x0051d9c0
// CRaceMenuStateWindowLoader::`scalar deleting destructor'

#pragma auto_inline(on)

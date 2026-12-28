// The class definition is in race_menu_state_window_loader.h, shared with race_menu_state.cpp.

#include "race_menu_state_window_loader.h"

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0051d930
CRaceMenuStateWindowLoader::CRaceMenuStateWindowLoader(CRaceMenuState* p_state)
{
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

// STUB: KNIGHTRIDER 0x0051d9e0
CRaceMenuStateWindowLoader::~CRaceMenuStateWindowLoader()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0051d9c0
// CRaceMenuStateWindowLoader::`scalar deleting destructor'

#pragma auto_inline(on)

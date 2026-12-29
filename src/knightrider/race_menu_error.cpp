// The error state of the race menu. CRaceMenuState is the game's name (from its RTTI and its messages); the
// other names are ours.

#include "davi_string.h"

class CLeaf0x0040ddb0 {
public:
    void Unk0x004be9c0(int p_unk1, void* p_unk2, int p_unk3);
};

class CRaceMenuState {
public:
    void SetStateError(const DaviString& p_reason);
};

// The two messages are built and then dropped; LIKELY a debug build showed them.
// FUNCTION: KNIGHTRIDER 0x0051ca80
void CRaceMenuState::SetStateError(const DaviString& p_reason)
{
    reinterpret_cast<CLeaf0x0040ddb0*>(this)->Unk0x004be9c0(6, const_cast<DaviString*>(&p_reason), 1);
    DaviString messages[2];
    messages[0] = DaviString::Format("CRaceMenuState::SetStateError(): %s", p_reason.Text());
    messages[1] = "CRaceMenuState::SetStateError(): Can't continue running normally.";
}

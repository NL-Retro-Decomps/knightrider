#include "form_texts.h"

// Whether a list of the current mission has entries. All names are ours.

struct CUnkMissionLists {
    char m_unk0x00[0x28];
    CFixedPropIntList* m_first;  // 0x28
    CFixedPropIntList* m_second; // 0x2c
};

struct CUnkMissionOwner {
    char m_unk0x00[0x18];
    CUnk0x0043fc80* m_missions; // 0x18
    CUnkMissionData* Mission(int p_id)
    {
        CUnk0x0043fc80* list = m_missions;
        return list->Unk0x0043fc80(p_id).Get();
    }
};

class CUnkSlotLists {
public:
    bool Unk0x00530b60();
    bool Unk0x00530bc0();

    int Id() { return reinterpret_cast<CUnkPlayerSlot*>(this)->Unk0x00530a30(); }

    char m_unk0x00[0x08];
    CUnkMissionOwner* m_owner; // 0x08
};

class CUnkPlayingLists : public CUnk0x00532070 {
public:
    bool Unk0x005320c0();

    char m_unk0x00[0x08];
    CUnkMissionOwner* m_owner; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x00530b60
bool CUnkSlotLists::Unk0x00530b60()
{
    CUnkMissionData* mission = m_owner->Mission(Id());
    return static_cast<int>(reinterpret_cast<CUnkMissionLists*>(mission)->m_first->Unk0x00556ea0()) > 0;
}

// FUNCTION: KNIGHTRIDER 0x00530bc0
bool CUnkSlotLists::Unk0x00530bc0()
{
    CUnkMissionData* mission = m_owner->Mission(Id());
    return static_cast<int>(reinterpret_cast<CUnkMissionLists*>(mission)->m_second->Unk0x00556ea0()) > 0;
}

// FUNCTION: KNIGHTRIDER 0x005320c0
bool CUnkPlayingLists::Unk0x005320c0()
{
    CUnkMissionData* mission = m_owner->Mission(Unk0x00532070());
    return static_cast<int>(reinterpret_cast<CUnkMissionLists*>(mission)->m_second->Unk0x00556ea0()) > 0;
}

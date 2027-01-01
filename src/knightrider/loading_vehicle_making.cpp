// Making a vehicle while a mission is loaded; 0x0040f920 calls it for that of the player and for the others. Which
// names are the game's is in loading_state.h.

#define DAVI_RC_CALLS_DELETE_THIS

#include "loading_state.h"

// By the detail that is chosen in the settings (0x188): the detail of the parts, and two numbers of which the meaning is not
// known.
// GLOBAL: KNIGHTRIDER 0x0060ff14
extern const int g_unk0x0060ff14[4] = {0, 1, 2, 2};

// GLOBAL: KNIGHTRIDER 0x0060ff24
extern const int g_unk0x0060ff24[4] = {1, 1, 1, 1};

// GLOBAL: KNIGHTRIDER 0x0060ff34
extern const int g_unk0x0060ff34[4] = {0, 1, 1, 1};

// Fills in the description of the vehicle, with the place and the name that the caller gives, and has the type make it.
// FUNCTION: KNIGHTRIDER 0x0040f740
CPlayerVehicle* CAppGameStateLoading::Unk0x0040f740(CVehicleType::CCreateArgs* p_args, CUnkPlayStep* p_step,
    CUnkNamedRecord p_place, const DaviString& p_name, CVehicleType* p_type)
{
    int detail = Setup(p_step)->m_detail;
    p_args->m_unk0x60 = CUnk0x004cbf90(0).m_unk0x00;
    p_args->m_level = g_unk0x0060ff14[detail];
    p_args->m_number = 0;
    p_args->m_unk0x5c = 0;
    p_args->m_unk0x58 = g_unk0x0060ff34[detail];
    // The last Get() is needed only for the match: without it 0x0040f740 differs.
    p_args->m_scene = static_cast<CDaviNiScene*>(Level(GameByCall())->m_scene.Get())->m_scene.Get();
    p_args->m_position = p_place.m_node->m_place;
    p_args->m_turn = p_place.m_node->m_turn;
    p_args->m_name = p_name;
    p_args->m_unk0x04 = g_unk0x0060ff24[detail];
    p_args->m_unk0x08 = 0;
    CUnkLoadingStart start(*p_step, Level(Game()), this);
    return dynamic_cast<CPlayerVehicle*>(p_type->Unk0x0050eed0(p_args, reinterpret_cast<CUnkRaceContext*>(&start)));
}

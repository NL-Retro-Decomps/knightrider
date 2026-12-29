// Showing a mission's details. It is a file of its own: here CDaviRC::Release is put in place and
// DeleteThis stays a call, as in the original.
#define DAVI_RC_CALLS_DELETE_THIS
#include "form_texts.h"

// FUNCTION: KNIGHTRIDER 0x005468f0
void CFormMissionInfo::Unk0x005468f0()
{
    DaviString name;
    DaviString value;
    CUnkPlayerForm* form = reinterpret_cast<CUnkPlayerForm*>(this);
    int index = CastMissionControl(*reinterpret_cast<CDaviGameObject**>(reinterpret_cast<char*>(this) + 0x43c))->m_index;
    int id;
    switch (form->m_unk0x28c) {
    case 0:
    case 1:
        id = form->m_unk0x2c4->Current()->Unk0x00530a30();
        break;
    case 2:
    case 3:
        id = form->m_unk0x2c4->Playing();
        break;
    }
    CUnkMissionData* mission = form->m_unk0x2c4->Mission(id);
    int text;
    switch (form->m_unk0x28c) {
    case 0:
    case 2:
        text = mission->m_unk0x40->Unk0x0043f280(index);
        break;
    case 1:
    case 3:
        text = mission->m_unk0x44->Unk0x0043f280(index);
        break;
    }
    name = TextTable()->Unk0x004de250(mission->Name()->Unk0x00530cd0());
    value = TextTable()->Unk0x004de250(text);
    Unk0x0053ebe0(reinterpret_cast<CUnk0x00549470*>(this)->Unk0x00549470(), name);
    Unk0x0053ebe0(reinterpret_cast<CUnk0x00549430*>(this)->Unk0x00549430(), value);
}

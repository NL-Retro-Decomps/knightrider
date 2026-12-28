#include "form_texts.h"

// Methods that show a mission. They are a file of their own because of the pragma below.

// The depth holds for the whole file. With it the last CDaviRC::Release of 0x544f30 stays a call, as in the
// original; that it matches is CONFIRMED, that Davilex set it is not.
#pragma inline_depth(2)
// FUNCTION: KNIGHTRIDER 0x00544f30
void CFormMissionCompleted::Unk0x00544f30()
{
    CUnkMissionData* mission = 0;
    DaviString name;
    DaviString second;
    DaviString third;
    DaviString score;
    CUnkPlayerForm* form = reinterpret_cast<CUnkPlayerForm*>(this);
    switch (form->m_unk0x28c) {
    case 1:
        mission = form->m_unk0x2c4->Mission(form->m_unk0x2c4->Playing());
        break;
    case 0:
        mission = form->m_unk0x2c4->Mission(form->m_unk0x2c4->Current()->Unk0x00530a30());
        break;
    }
    name = TextTable()->Unk0x004de250(mission->Name()->Unk0x00530cd0());
    second = TextTable()->Unk0x004de250(mission->Second()->Unk0x00530cd0());
    third = TextTable()->Unk0x004de250(0xdf);
    score = DaviString::Format("%d", form->m_unk0x2c4->Total() + form->m_unk0x2c4->Current()->m_unk0x14);
    Unk0x0053ebe0(reinterpret_cast<CUnk0x00549470*>(this)->Unk0x00549470(), third);
    Unk0x0053ebe0(reinterpret_cast<CUnk0x005494b0*>(this)->Unk0x005494b0(), score);
    Unk0x0053ebe0(reinterpret_cast<CUnk0x00549430*>(this)->Unk0x00549430(), name);
    Unk0x0053ebe0(reinterpret_cast<CUnk0x00545180*>(this)->Unk0x00545180(), second);
}

static inline CDaviGameObject* CastMissionControl(CDaviGameObject* p_object)
{
    return p_object ? (p_object->IsKindOf(&g_unk0x0065aa20) ? p_object : 0) : 0;
}

// Does not match yet (92%): the original puts CDaviRC::Release in place here and calls DeleteThis; ours calls
// Release.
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

// FUNCTION: KNIGHTRIDER 0x00541790
void CFormDebriefMission::Unk0x00541790()
{
    DaviString name;
    DaviString second;
    CUnkPlayerSlot* slot = m_unk0x2c4->Current();
    DaviString title(TextTable()->Unk0x004de250(0xdf));
    DaviString score("0");
    CUnkMissionData* mission;
    switch (m_unk0x28c) {
    case 1:
        mission = m_unk0x2c4->Mission(m_unk0x2c4->Playing());
        name = TextTable()->Unk0x004de250(mission->Name()->Unk0x00530cd0());
        switch (m_unk0x2c4->m_unk0xa0) {
        case 1:
            second = TextTable()->Unk0x004de250(0xd6);
            break;
        case 0:
            second = TextTable()->Unk0x004de250(0xd7);
            score = DaviString::Format("%d", m_unk0x2c4->Total());
            break;
        }
        break;
    case 0:
        mission = m_unk0x2c4->Mission(slot->Unk0x00530a30());
        name = TextTable()->Unk0x004de250(mission->Name()->Unk0x00530cd0());
        switch (m_unk0x2c4->m_unk0xa0) {
        case 1:
            second = TextTable()->Unk0x004de250(0xd6);
            break;
        }
        break;
    }
    Unk0x0053ebe0(reinterpret_cast<CUnk0x00549470*>(this)->Unk0x00549470(), title);
    Unk0x0053ebe0(reinterpret_cast<CUnk0x005494b0*>(this)->Unk0x005494b0(), score);
    Unk0x0053ebe0(reinterpret_cast<CUnk0x00549430*>(this)->Unk0x00549430(), name);
    Unk0x0053ebe0(reinterpret_cast<CUnk0x00545180*>(this)->Unk0x00545180(), second);
}

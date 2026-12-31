#include "davi_list.h"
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

struct CUnkMissionRow {
    int m_unk0x00;
    bool m_locked; // 0x04
    bool m_done;   // 0x05
};

struct CUnkRowSettings {
    char m_unk0x00[0x198];
    int m_rows[4]; // 0x198
};

class CUnkRowControl {
public:
    virtual void V00(), V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28(), V2c();
    virtual void V30(), V34(), V38(), V3c(), V40(), V44(), V48(), V4c(), V50(), V54(), V58(), V5c();
    virtual void V60(), V64(), V68(), V6c(), V70(), V74(), V78(), V7c(), V80(), V84(), V88();
    virtual void V8c(bool p_on);
};

// Switches the control of every mission on or off by its row.
// FUNCTION: KNIGHTRIDER 0x00547c40
void CFormSelectMission::Unk0x00547c40()
{
    CUnkRowSettings*& settings = *reinterpret_cast<CUnkRowSettings**>(reinterpret_cast<char*>(this) + 0x2c4);
    int* rows = settings->m_rows;
    for (int i = 0; i < rows[3]; i++) {
        CUnkRowSettings* now = settings;
        CUnkMissionRow* row =
            static_cast<CUnkMissionRow*>(reinterpret_cast<CUnk0x00439c70*>(&now->m_rows)->Unk0x00439c70(i));
        bool off = row->m_locked ? false : row->m_done;
        CUnkRowControl* control = reinterpret_cast<CUnkRowControl*>(Unk0x00547830(i));
        control->V8c(!off);
    }
}

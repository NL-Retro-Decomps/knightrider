#include "form_texts.h"

// The methods that give the buttons of the forms their text and state.

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0053e920
void CUnkButtonForm::Unk0x0053e920(int p_button, const DaviString& p_text)
{
    CUnkButtonFormMembers* form = static_cast<CUnkButtonFormMembers*>(this);
    switch (p_button) {
    case 0:
        Unk0x0053ebe0(static_cast<CUnk0x00545180*>(form->m_unk0x2ac)->Unk0x00545180(), p_text);
        break;
    case 1:
        Unk0x0053ebe0(static_cast<CUnk0x0053e9e0*>(form->m_unk0x2ac)->Unk0x0053e9e0(), p_text);
        break;
    case 2:
        Unk0x0053ebe0(static_cast<CUnk0x0053e9a0*>(form->m_unk0x2ac)->Unk0x0053e9a0(), p_text);
        break;
    }
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x005461a0
void CFormMissionInfo::Unk0x005461a0()
{
    Unk0x0053e920(0, TextTable()->Unk0x004de250(0x67));
    Unk0x0053e920(2, TextTable()->Unk0x004de250(0xe1));
    Unk0x0053e730(0, 1);
    Unk0x0053e730(1, 0);
    Unk0x0053e730(2, 1);
}

// FUNCTION: KNIGHTRIDER 0x00547150
void CFormOptions::Unk0x00547150()
{
    Unk0x0053e920(0, TextTable()->Unk0x004de250(0x6b));
    Unk0x0053e920(1, TextTable()->Unk0x004de250(0x68));
    Unk0x0053e730(0, 1);
    Unk0x0053e730(1, 1);
    Unk0x0053e730(2, 0);
}

// FUNCTION: KNIGHTRIDER 0x00548680
void CFormSelectMission::Unk0x00548680()
{
    Unk0x0053e920(0, TextTable()->Unk0x004de250(0x6b));
    Unk0x0053e920(1, TextTable()->Unk0x004de250(0x6e));
    Unk0x0053e730(0, 1);
    Unk0x0053e730(1, 1);
    Unk0x0053e730(2, 0);
}

// FUNCTION: KNIGHTRIDER 0x00549570
void CFormSelectPlayer::Unk0x00549570()
{
    Unk0x0053e920(0, TextTable()->Unk0x004de250(0x6b));
    Unk0x0053e920(1, TextTable()->Unk0x004de250(0x68));
    Unk0x0053e920(2, TextTable()->Unk0x004de250(0x6c));
    Unk0x0053e730(0, 1);
    Unk0x0053e730(1, 1);
    Unk0x0053e730(2, 1);
}

// FUNCTION: KNIGHTRIDER 0x0054bc80
void CFormOptionsSound::Unk0x0054bc80()
{
    Unk0x0053e920(0, TextTable()->Unk0x004de250(0x68));
    Unk0x0053e920(2, TextTable()->Unk0x004de250(0x1674));
    Unk0x0053e730(0, 1);
    Unk0x0053e730(1, 0);
    Unk0x0053e730(2, 1);
}

// FUNCTION: KNIGHTRIDER 0x00552200
void CFormOptionsControls::Unk0x00552200()
{
    Unk0x0053e920(0, TextTable()->Unk0x004de250(0x6b));
    Unk0x0053e920(1, TextTable()->Unk0x004de250(0x68));
    Unk0x0053e920(2, TextTable()->Unk0x004de250(0x1674));
    Unk0x0053e730(0, 1);
    Unk0x0053e730(1, 1);
    Unk0x0053e730(2, 1);
}

// FUNCTION: KNIGHTRIDER 0x00544010
void CFormHighScore::Unk0x00544010()
{
    Unk0x0053e920(0, TextTable()->Unk0x004de250(0x68));
    Unk0x0053e920(1, TextTable()->Unk0x004de250(0x68));
    Unk0x0053e730(0, 0);
    Unk0x0053e730(1, 1);
    Unk0x0053e730(2, 0);
}

// FUNCTION: KNIGHTRIDER 0x0054a1f0
void CFormSplash::Unk0x0054a1f0()
{
    Unk0x0053e920(0, TextTable()->Unk0x004de250(0x6b));
    Unk0x0053e920(1, TextTable()->Unk0x004de250(0x68));
    Unk0x0053e730(1, 1);
    Unk0x0053e730(0, 1);
    Unk0x0053e730(2, 0);
}

// FUNCTION: KNIGHTRIDER 0x00544d60
void CFormMissionCompleted::Unk0x00544d60()
{
    Unk0x0053e920(0, TextTable()->Unk0x004de250(0x67));
    Unk0x0053e730(0, 1);
    Unk0x0053e730(1, 0);
    Unk0x0053e730(2, 0);
}

// FUNCTION: KNIGHTRIDER 0x00542f80
void CFormEnterName::Unk0x00542f80()
{
    Unk0x0053e920(0, TextTable()->Unk0x004de250(0x6b));
    Unk0x0053e920(1, TextTable()->Unk0x004de250(0x68));
    Unk0x0053e920(2, TextTable()->Unk0x004de250(0x6f));
    switch (m_unk0x28c) {
    case 1:
        Unk0x0053e730(1, 0);
        break;
    case 0:
    case 2:
        Unk0x0053e730(1, 1);
        break;
    }
    Unk0x0053e730(0, 1);
    Unk0x0053e730(2, 1);
}

// FUNCTION: KNIGHTRIDER 0x00542af0
void CFormEnterName::Unk0x00542af0(int p_unk)
{
    DaviString text("Test");
    switch (m_unk0x28c) {
    case 1:
        text = TextTable()->Unk0x004de250(0x74);
        break;
    case 0:
    case 2:
        text = TextTable()->Unk0x004de250(0x7c);
        break;
    }
    Unk0x0053ebe0(reinterpret_cast<CUnk0x00545180*>(this)->Unk0x00545180(), text);
    reinterpret_cast<CUnkViewAt0xac*>(this)->Unk0xac();
    if (Unk0x0053e660()) {
        CUnkButtonForm* first = Unk0x0053e660();
        first->Unk0x00540820(2);
        CUnkButtonForm* second = Unk0x0053e660();
        second->Unk0x00540820(1);
    }
}

// Not reconstructed yet; the stubs give these their names.
#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0053e390
CUnkMessage CUnkButtonForm::Unk0x0053e390()
{
    return CUnkMessage();
}

// STUB: KNIGHTRIDER 0x0053e420
void CUnkButtonForm::Unk0x0053e420(CUnkMessage p_message)
{
}

// STUB: KNIGHTRIDER 0x0053e820
bool CUnkButtonForm::Unk0x0053e820(int p_unk)
{
    return false;
}
#pragma auto_inline(on)

// STUB: KNIGHTRIDER 0x00530ce0
#pragma auto_inline(off)
CUnkPlayerSlot* CUnk0x00530ce0::Unk0x00530ce0()
{
    return 0;
}
#pragma auto_inline(on)

// STUB: KNIGHTRIDER 0x00530a30
#pragma auto_inline(off)
int CUnkPlayerSlot::Unk0x00530a30()
{
    return 0;
}

// STUB: KNIGHTRIDER 0x0043fc80
CUnkMissionRef CUnk0x0043fc80::Unk0x0043fc80(int p_id)
{
    return CUnkMissionRef();
}

// STUB: KNIGHTRIDER 0x00532070
int CUnk0x00532070::Unk0x00532070()
{
    return 0;
}
#pragma auto_inline(on)

// STUB: KNIGHTRIDER 0x00439c70
#pragma auto_inline(off)
CUnkChapter* CUnk0x00439c70::Unk0x00439c70(int p_chapter)
{
    return 0;
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x00549650
bool CFormSelectPlayerMessage::Unk0x00549650()
{
    m_unk0x284 = 0xb;
    CUnkPlayerSlot* slot = m_unk0x2c4->Current();
    reinterpret_cast<CUnkViewAt0xf4*>(this)->Unk0xf4(0);
    if (!slot->m_unk0x0c) {
        CUnkMessage message = Unk0x0053e390();
        DaviString name(slot->m_name);
        message.m_id = 0x385;
        message.m_text = DaviString::Format(TextTable()->Unk0x004de250(0x385).Text(), name);
        Unk0x0053e420(message);
    }
    return true;
}

// FUNCTION: KNIGHTRIDER 0x00541cf0
bool CFormDebriefMission::Unk0x00541cf0()
{
    CUnkMessage message = Unk0x0053e390();
    bool shown = false;
    if (Unk0x0053e820(2) && m_unk0x28c == 0) {
        reinterpret_cast<CUnkViewAt0xf4*>(this)->Unk0xf4(0);
        m_unk0x284 = 0x12;
        message.m_id = 0x388;
        message.m_text = DaviString::Format(TextTable()->Unk0x004de250(0x385).Text(), "Test-Dummy");
        message.m_unk0x00 = 0xd5;
        Unk0x0053e420(message);
        shown = true;
    }
    return shown;
}

// FUNCTION: KNIGHTRIDER 0x00541ab0
void CFormDebriefMission::Unk0x00541ab0()
{
    CUnkPlayerSlot* slot = m_unk0x2c4->Current();
    switch (m_unk0x28c) {
    case 1:
        switch (m_unk0x2c4->m_unk0xa0) {
        case 1:
            Unk0x0053e920(0, TextTable()->Unk0x004de250(0x6d));
            break;
        case 0:
            Unk0x0053e920(0, TextTable()->Unk0x004de250(0x67));
            break;
        }
        Unk0x0053e730(0, true);
        Unk0x0053e730(1, false);
        Unk0x0053e730(2, false);
        break;
    case 0: {
        Unk0x0053e920(0, TextTable()->Unk0x004de250(0x6d));
        Unk0x0053e920(1, TextTable()->Unk0x004de250(0x6e));
        Unk0x0053e920(2, TextTable()->Unk0x004de250(0xd5));
        Unk0x0053e730(0, true);
        Unk0x0053e730(1, true);
        CUnkPlayerList* list = m_unk0x2c4;
        bool enabled = list->m_unk0xcc.Unk0x00531650(slot->m_unk0x28, slot->m_unk0x30);
        Unk0x0053e730(2, enabled);
        break;
    }
    }
}

// FUNCTION: KNIGHTRIDER 0x00547d60
void CFormSelectMission::Unk0x00547d60()
{
    DaviString name;
    DaviString second;
    DaviString third;
    CUnkPlayerList* game = reinterpret_cast<CUnkPlayerForm*>(this)->m_unk0x2c4;
    int chapter = game->m_unk0xb8;
    int id = game->m_unk0xa8.Unk0x00532070();
    CUnkChapter* state = game->m_unk0x198.Unk0x00439c70(chapter);
    if (!state->m_unk0x04 && state->m_unk0x05) {
        second = TextTable()->Unk0x004de250(0x81);
        name = TextTable()->Unk0x004de250(0x80);
        third = TextTable()->Unk0x004de250(0x81);
    }
    else {
        CUnkMissionData* mission =
            reinterpret_cast<CUnkPlayerForm*>(this)->m_unk0x2c4->Mission(id);
        name = TextTable()->Unk0x004de250(mission->Name()->Unk0x00530cd0());
        second = TextTable()->Unk0x004de250(mission->Third()->Unk0x00530cd0());
        third = TextTable()->Unk0x004de250(mission->Fourth()->Unk0x00530cd0());
    }
    Unk0x0053ebe0(reinterpret_cast<CUnk0x00548060*>(this)->Unk0x00548060(), name);
    Unk0x0053ebe0(reinterpret_cast<CUnk0x005480e0*>(this)->Unk0x005480e0(), name);
    Unk0x0053ebe0(reinterpret_cast<CUnk0x00548020*>(this)->Unk0x00548020(), second);
    Unk0x0053ebe0(reinterpret_cast<CUnk0x005480a0*>(this)->Unk0x005480a0(), third);
}

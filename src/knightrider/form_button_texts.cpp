#include "davi_language.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#include <stddef.h>

// The methods that give the buttons of six forms their text and state. The form names are the game's (from its
// RTTI); the other classes, the functions and the arguments are ours. The text table is made on first use.

extern CUnk0x004ddfc0* g_unk0x0065b624;

static inline CUnk0x004ddfc0* TextTable()
{
    if (!g_unk0x0065b624) {
        g_unk0x0065b624 = new CUnk0x004ddfc0;
    }
    return g_unk0x0065b624;
}

class CUnkControl;

// As in control_casts.cpp: the three readers of a control of the object the form points to.
class CUnk0x0053e9a0 {
public:
    CUnkControl* Unk0x0053e9a0() const;
};

class CUnk0x0053e9e0 {
public:
    CUnkControl* Unk0x0053e9e0() const;
};

class CUnk0x00545180 {
public:
    CUnkControl* Unk0x00545180() const;
};

// What a form hands to the game to show a message.
class CUnkMessage {
public:
    int m_unk0x00;     // 0x00
    int m_unk0x04;
    int m_id;          // 0x08
    DaviString m_unk0x0c;
    DaviString m_text; // 0x10
    int m_unk0x14;
};

class CUnkButtonForm {
public:
    void Unk0x0053e730(int p_unk1, bool p_unk2);
    void Unk0x0053e920(int p_button, const DaviString& p_text);
    void Unk0x0053ebe0(CUnkControl* p_control, DaviString p_text);
    CUnkButtonForm* Unk0x0053e660();
    void Unk0x00540820(int p_unk);
    CUnkMessage Unk0x0053e390();
    void Unk0x0053e420(CUnkMessage p_message);
    bool Unk0x0053e820(int p_unk);
};

class CUnkViewAt0xf4 {
public:
    virtual void Unk0x00(int p_unk);
    virtual void Unk0x04(int p_unk);
    virtual void Unk0x08(int p_unk);
    virtual void Unk0x0c(int p_unk);
    virtual void Unk0x10(int p_unk);
    virtual void Unk0x14(int p_unk);
    virtual void Unk0x18(int p_unk);
    virtual void Unk0x1c(int p_unk);
    virtual void Unk0x20(int p_unk);
    virtual void Unk0x24(int p_unk);
    virtual void Unk0x28(int p_unk);
    virtual void Unk0x2c(int p_unk);
    virtual void Unk0x30(int p_unk);
    virtual void Unk0x34(int p_unk);
    virtual void Unk0x38(int p_unk);
    virtual void Unk0x3c(int p_unk);
    virtual void Unk0x40(int p_unk);
    virtual void Unk0x44(int p_unk);
    virtual void Unk0x48(int p_unk);
    virtual void Unk0x4c(int p_unk);
    virtual void Unk0x50(int p_unk);
    virtual void Unk0x54(int p_unk);
    virtual void Unk0x58(int p_unk);
    virtual void Unk0x5c(int p_unk);
    virtual void Unk0x60(int p_unk);
    virtual void Unk0x64(int p_unk);
    virtual void Unk0x68(int p_unk);
    virtual void Unk0x6c(int p_unk);
    virtual void Unk0x70(int p_unk);
    virtual void Unk0x74(int p_unk);
    virtual void Unk0x78(int p_unk);
    virtual void Unk0x7c(int p_unk);
    virtual void Unk0x80(int p_unk);
    virtual void Unk0x84(int p_unk);
    virtual void Unk0x88(int p_unk);
    virtual void Unk0x8c(int p_unk);
    virtual void Unk0x90(int p_unk);
    virtual void Unk0x94(int p_unk);
    virtual void Unk0x98(int p_unk);
    virtual void Unk0x9c(int p_unk);
    virtual void Unk0xa0(int p_unk);
    virtual void Unk0xa4(int p_unk);
    virtual void Unk0xa8(int p_unk);
    virtual void Unk0xac(int p_unk);
    virtual void Unk0xb0(int p_unk);
    virtual void Unk0xb4(int p_unk);
    virtual void Unk0xb8(int p_unk);
    virtual void Unk0xbc(int p_unk);
    virtual void Unk0xc0(int p_unk);
    virtual void Unk0xc4(int p_unk);
    virtual void Unk0xc8(int p_unk);
    virtual void Unk0xcc(int p_unk);
    virtual void Unk0xd0(int p_unk);
    virtual void Unk0xd4(int p_unk);
    virtual void Unk0xd8(int p_unk);
    virtual void Unk0xdc(int p_unk);
    virtual void Unk0xe0(int p_unk);
    virtual void Unk0xe4(int p_unk);
    virtual void Unk0xe8(int p_unk);
    virtual void Unk0xec(int p_unk);
    virtual void Unk0xf0(int p_unk);
    virtual void Unk0xf4(int p_unk);
};

// Only for one virtual call of a form.
class CUnkViewAt0xac {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58();
    virtual void Unk0x5c();
    virtual void Unk0x60();
    virtual void Unk0x64();
    virtual void Unk0x68();
    virtual void Unk0x6c();
    virtual void Unk0x70();
    virtual void Unk0x74();
    virtual void Unk0x78();
    virtual void Unk0x7c();
    virtual void Unk0x80();
    virtual void Unk0x84();
    virtual void Unk0x88();
    virtual void Unk0x8c();
    virtual void Unk0x90();
    virtual void Unk0x94();
    virtual void Unk0x98();
    virtual void Unk0x9c();
    virtual void Unk0xa0();
    virtual void Unk0xa4();
    virtual void Unk0xa8();
    virtual void Unk0xac();
};

class CUnkButtonFormMembers : public CUnkButtonForm {
public:
    char m_unk0x00[0x2ac];
    void* m_unk0x2ac; // 0x2ac
};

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

class CFormMissionInfo : public CUnkButtonForm {
public:
    void Unk0x005468f0();
    void Unk0x005461a0();
};

// FUNCTION: KNIGHTRIDER 0x005461a0
void CFormMissionInfo::Unk0x005461a0()
{
    Unk0x0053e920(0, TextTable()->Unk0x004de250(0x67));
    Unk0x0053e920(2, TextTable()->Unk0x004de250(0xe1));
    Unk0x0053e730(0, 1);
    Unk0x0053e730(1, 0);
    Unk0x0053e730(2, 1);
}

class CFormOptions : public CUnkButtonForm {
public:
    void Unk0x00547150();
};

// FUNCTION: KNIGHTRIDER 0x00547150
void CFormOptions::Unk0x00547150()
{
    Unk0x0053e920(0, TextTable()->Unk0x004de250(0x6b));
    Unk0x0053e920(1, TextTable()->Unk0x004de250(0x68));
    Unk0x0053e730(0, 1);
    Unk0x0053e730(1, 1);
    Unk0x0053e730(2, 0);
}

class CFormSelectMission : public CUnkButtonForm {
public:
    void Unk0x00548680();
};

// FUNCTION: KNIGHTRIDER 0x00548680
void CFormSelectMission::Unk0x00548680()
{
    Unk0x0053e920(0, TextTable()->Unk0x004de250(0x6b));
    Unk0x0053e920(1, TextTable()->Unk0x004de250(0x6e));
    Unk0x0053e730(0, 1);
    Unk0x0053e730(1, 1);
    Unk0x0053e730(2, 0);
}

class CFormSelectPlayer : public CUnkButtonForm {
public:
    void Unk0x00549570();
};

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

class CFormOptionsSound : public CUnkButtonForm {
public:
    void Unk0x0054bc80();
};

// FUNCTION: KNIGHTRIDER 0x0054bc80
void CFormOptionsSound::Unk0x0054bc80()
{
    Unk0x0053e920(0, TextTable()->Unk0x004de250(0x68));
    Unk0x0053e920(2, TextTable()->Unk0x004de250(0x1674));
    Unk0x0053e730(0, 1);
    Unk0x0053e730(1, 0);
    Unk0x0053e730(2, 1);
}

class CFormOptionsControls : public CUnkButtonForm {
public:
    void Unk0x00552200();
};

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

class CFormHighScore : public CUnkButtonForm {
public:
    void Unk0x00544010();
};

// FUNCTION: KNIGHTRIDER 0x00544010
void CFormHighScore::Unk0x00544010()
{
    Unk0x0053e920(0, TextTable()->Unk0x004de250(0x68));
    Unk0x0053e920(1, TextTable()->Unk0x004de250(0x68));
    Unk0x0053e730(0, 0);
    Unk0x0053e730(1, 1);
    Unk0x0053e730(2, 0);
}

class CFormSplash : public CUnkButtonForm {
public:
    void Unk0x0054a1f0();
};

// FUNCTION: KNIGHTRIDER 0x0054a1f0
void CFormSplash::Unk0x0054a1f0()
{
    Unk0x0053e920(0, TextTable()->Unk0x004de250(0x6b));
    Unk0x0053e920(1, TextTable()->Unk0x004de250(0x68));
    Unk0x0053e730(1, 1);
    Unk0x0053e730(0, 1);
    Unk0x0053e730(2, 0);
}

class CFormMissionCompleted : public CUnkButtonForm {
public:
    void Unk0x00544d60();
    void Unk0x00544f30();
};

// FUNCTION: KNIGHTRIDER 0x00544d60
void CFormMissionCompleted::Unk0x00544d60()
{
    Unk0x0053e920(0, TextTable()->Unk0x004de250(0x67));
    Unk0x0053e730(0, 1);
    Unk0x0053e730(1, 0);
    Unk0x0053e730(2, 0);
}

class CFormEnterName : public CUnkButtonForm {
public:
    void Unk0x00542f80();
    void Unk0x00542af0(int p_unk);

    char m_unk0x00[0x28c];
    int m_unk0x28c; // 0x28c
};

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

// An entry of the list of players.
class CUnkPlayerSlot {
public:
    int Unk0x00530a30();

    char m_unk0x00[0x0c];
    bool m_unk0x0c;    // 0x0c
    DaviString m_name; // 0x10
    int m_unk0x14;     // 0x14
    char m_unk0x18[0x28 - 0x18];
    int m_unk0x28;     // 0x28
    int m_unk0x2c;
    int m_unk0x30;     // 0x30
};

class CUnk0x00530ce0 {
public:
    CUnkPlayerSlot* Unk0x00530ce0();
};

// STUB: KNIGHTRIDER 0x00530ce0
#pragma auto_inline(off)
CUnkPlayerSlot* CUnk0x00530ce0::Unk0x00530ce0()
{
    return 0;
}
#pragma auto_inline(on)

class CFixedPropIntList {
public:
    int Unk0x0043f280(int p_index);
};

class CUnk0x00530cd0 {
public:
    int Unk0x00530cd0();
};

// What the game keeps about one mission.
class CUnkMissionData : public CDaviRC {
public:
    char m_unk0x08[0x40 - 0x08];
    CFixedPropIntList* m_unk0x40; // 0x40
    CFixedPropIntList* m_unk0x44; // 0x44
    CUnk0x00530cd0* m_unk0x48;    // 0x48: its name
    int m_unk0x4c;
    CUnk0x00530cd0* m_unk0x50;    // 0x50
    CUnk0x00530cd0* Name() const { return m_unk0x48; }
    CUnk0x00530cd0* Second() const { return m_unk0x50; }
};

class CUnk0x0043fc80 {
public:
    CDaviRCPtr<CUnkMissionData> Unk0x0043fc80(int p_id);
};

class CUnk0x00532070 {
public:
    int Unk0x00532070();
};

// STUB: KNIGHTRIDER 0x00530a30
#pragma auto_inline(off)
int CUnkPlayerSlot::Unk0x00530a30()
{
    return 0;
}

// STUB: KNIGHTRIDER 0x0043fc80
CDaviRCPtr<CUnkMissionData> CUnk0x0043fc80::Unk0x0043fc80(int p_id)
{
    return CDaviRCPtr<CUnkMissionData>();
}

// STUB: KNIGHTRIDER 0x00532070
int CUnk0x00532070::Unk0x00532070()
{
    return 0;
}
#pragma auto_inline(on)

class CUnk0x00531650 {
public:
    bool Unk0x00531650(int p_unk1, int p_unk2);
};

class CUnkPlayerList {
public:
    char m_unk0x00[0x20];
    CUnk0x0043fc80* m_unk0x20; // 0x20
    char m_unk0x24[0x9c - 0x24];
    int m_unk0x9c; // 0x9c
    int m_unk0xa0; // 0xa0
    char m_unk0xa4[0xa8 - 0xa4];
    CUnk0x00532070 m_unk0xa8; // 0xa8
    char m_unk0xa9[0xcc - 0xa9];
    CUnk0x00531650 m_unk0xcc; // 0xcc
    char m_unk0xcd[0x1b0 - 0xcd];
    CUnk0x00530ce0 m_slots; // 0x1b0
    CUnkPlayerSlot* Current() { return m_slots.Unk0x00530ce0(); }
    int Score() { return m_unk0x9c + Current()->m_unk0x14; }
    CUnkMissionData* Mission(int p_id)
    {
        CUnk0x0043fc80* list = m_unk0x20;
        return list->Unk0x0043fc80(p_id).Get();
    }
    int Playing() { return m_unk0xa8.Unk0x00532070(); }
    int Total() const { return m_unk0x9c; }
    bool IsOpen(int p_unk1, int p_unk2) { return m_unk0xcc.Unk0x00531650(p_unk1, p_unk2); }
};

class CUnkPlayerForm : public CUnkButtonForm {
public:
    char m_unk0x00[0x284];
    int m_unk0x284; // 0x284
    char m_unk0x288[0x28c - 0x288];
    int m_unk0x28c; // 0x28c
    char m_unk0x290[0x2c4 - 0x290];
    CUnkPlayerList* m_unk0x2c4; // 0x2c4
};

class CFormSelectPlayerMessage : public CUnkPlayerForm {
public:
    bool Unk0x00549650();
};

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

class CFormDebriefMission : public CUnkPlayerForm {
public:
    bool Unk0x00541cf0();
    void Unk0x00541ab0();
};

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

class CUnk0x0051e0a0;
extern CUnk0x0051e0a0 g_unk0x0065aa20;

class CUnk0x00549470 {
public:
    CUnkControl* Unk0x00549470() const;
};

class CUnk0x005494b0 {
public:
    CUnkControl* Unk0x005494b0() const;
};

class CUnk0x00549430 {
public:
    CUnkControl* Unk0x00549430() const;
};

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

// The control that shows one of the missions.
class CDaviGameObject {
public:
    bool IsKindOf(const CUnk0x0051e0a0* p_type) const;

    char m_unk0x00[0x43c];
    int m_index; // 0x43c
};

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

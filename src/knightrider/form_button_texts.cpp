#include "davi_rc.h"
#include "davi_rc_ptr.h"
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

// Keep Unk0x0054a2f0 out of line: 0x0054a3d0 calls it.
#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0054a2f0
void CFormSplash::Unk0x0054a2f0()
{
    m_unk0x284 = 0;
    CUnkMessage message = Unk0x0053e390();
    message.m_id = 0x384;
    message.m_unk0x14 = 2;
    Unk0x0053e420(message);
    m_unk0x305 = true;
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0054a3d0
bool CFormSplash::Unk0x0054a3d0()
{
    if (m_unk0x304) {
        reinterpret_cast<CUnkViewAt0xf4*>(this)->Unk0xec(0);
        Unk0x0054a2f0();
    }
    return false;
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

// The type record that NetImmerse keeps for a class, as in button_form.h.
struct CUnkTypeRecord {
    const char* m_name;           // 0x00
    const CUnkTypeRecord* m_base; // 0x04
};

// A control that is checked or not.
class CUnkCheck {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V0a();
    virtual void V0b();
    virtual void V0c();
    virtual void V0d();
    virtual void V0e();
    virtual const CUnkTypeRecord* GetType() const; // vtable+0x3c

    bool IsKindOf(const CUnkTypeRecord* p_type) const
    {
        const CUnkTypeRecord* type = GetType();
        while (type) {
            if (type == p_type) {
                return true;
            }
            type = type->m_base;
        }
        return false;
    }

    char m_unk0x04[0x176 - 0x04];
    bool m_checked; // 0x176
};

inline CUnkCheck* CastCheck(const CUnkTypeRecord* p_type, CUnkCheck* p_control)
{
    return p_control ? (p_control->IsKindOf(p_type) ? p_control : 0) : 0;
}

extern CUnk0x0051e0a0 g_unk0x0065a9e0;

// Not reconstructed yet; the stubs give these their names.
#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0053e390
CUnkMessage CUnkButtonForm::Unk0x0053e390()
{
    CUnkMessage message;
    message.m_unk0x00 = 0x69;
    message.m_unk0x04 = 0x6a;
    message.m_id = 0x65;
    message.m_unk0x0c = "";
    return message;
}

// FUNCTION: KNIGHTRIDER 0x0053e420
void CUnkButtonForm::Unk0x0053e420(CUnkMessage p_message)
{
    *reinterpret_cast<CUnkMessage*>(reinterpret_cast<char*>(this) + 0x294) = p_message;
    *reinterpret_cast<int*>(*reinterpret_cast<char**>(reinterpret_cast<char*>(this) + 0x288) + 0x30) = 0;
}

// FUNCTION: KNIGHTRIDER 0x0053e490
void CUnkButtonForm::Unk0x0053e490(CUnkMessage p_message)
{
    *reinterpret_cast<CUnkMessage*>(reinterpret_cast<char*>(this) + 0x294) = p_message;
    *reinterpret_cast<int*>(*reinterpret_cast<char**>(reinterpret_cast<char*>(this) + 0x288) + 0x30) = 1;
}

// FUNCTION: KNIGHTRIDER 0x0053e820
bool CUnkButtonForm::Unk0x0053e820(int p_unk)
{
    bool checked = false;
    switch (p_unk) {
    case 2:
        checked = CastCheck(
                   reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0),
                   *reinterpret_cast<CUnkCheck**>(*reinterpret_cast<char**>(reinterpret_cast<char*>(this) + 0x2ac) + 0x2ac))
            ->m_checked;
        break;
    case 1:
        checked = CastCheck(
                   reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0),
                   *reinterpret_cast<CUnkCheck**>(*reinterpret_cast<char**>(reinterpret_cast<char*>(this) + 0x2ac) + 0x2c0))
            ->m_checked;
        break;
    case 0:
        checked = CastCheck(
                   reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0),
                   *reinterpret_cast<CUnkCheck**>(*reinterpret_cast<char**>(reinterpret_cast<char*>(this) + 0x2ac) + 0x2d4))
            ->m_checked;
        break;
    }
    return checked;
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x00530ce0
#pragma auto_inline(off)
CUnkPlayerSlot* CUnk0x00530ce0::Unk0x00530ce0()
{
    return static_cast<CUnkPlayerSlot*>(Unk0x00439c70(m_unk0x14));
}
#pragma auto_inline(on)

// Matched in fixed_property.cpp.
class CFixedPropFKList {
public:
    int Unk0x0043f7e0(int p_index);
};

// The tree of properties that a slot is looked up in.
class CUnkSlotProperty : public CDaviRC {
public:
    char m_unk0x08[0x18 - 0x08];
    CFixedPropFKList* m_list; // 0x18

    CUnkSlotProperty* Child(int p_index) const
    {
        return reinterpret_cast<CUnkSlotProperty*>(m_list->Unk0x0043f7e0(p_index));
    }
};

class CUnkPropertyRef1 : public CDaviRCPtr<CUnkSlotProperty> {
public:
    CUnkSlotProperty* Property() const { return Get(); }
};

class CUnk0x0043fc60 {
public:
    CUnkPropertyRef1 Unk0x0043fc60(int p_index);
};

struct CUnkSlotStore {
    char m_unk0x00[0x10];
    CUnk0x0043fc60* m_tree; // 0x10
};

// FUNCTION: KNIGHTRIDER 0x00530a30
#pragma auto_inline(off)
int CUnkPlayerSlot::Unk0x00530a30()
{
    CUnk0x0043fc60* tree = (*reinterpret_cast<CUnkSlotStore**>(m_unk0x00 + 8))->m_tree;
    CUnkSlotProperty* root = tree->Unk0x0043fc60(0).Property();
    CUnkSlotProperty* row = root->Child(*reinterpret_cast<int*>(m_unk0x18 + 8));
    int second = *reinterpret_cast<int*>(m_unk0x18 + 12);
    CFixedPropFKList* rows = row->m_list;
    CUnkSlotProperty* slot = reinterpret_cast<CUnkSlotProperty*>(rows->Unk0x0043f7e0(second));
    return reinterpret_cast<CUnk0x00530cd0*>(*reinterpret_cast<void**>(slot->m_unk0x08))->Unk0x00530cd0();
}

class CUnk0x0043fc20 {
public:
    int Unk0x0043fc20(int p_number); // leaf_methods_lookups.cpp
};

struct CUnkMissionRows {
    char m_unk0x00[0x0c];
    CUnkMissionRef* m_rows; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x0043fc80
CUnkMissionRef CUnk0x0043fc80::Unk0x0043fc80(int p_id)
{
    CUnkMissionRef* row = &reinterpret_cast<CUnkMissionRows*>(this)->m_rows[reinterpret_cast<CUnk0x0043fc20*>(this)->Unk0x0043fc20(p_id)];
    return *row;
}

struct CUnkCampaignStore {
    char m_unk0x00[0x34];
    CUnk0x0043fc60* m_tree; // 0x34
};

struct CUnkNumberOwner {
    char m_unk0x00[8];
    CUnkCampaignStore* m_store; // 0x08
    char m_unk0x0c[4];
    int m_index; // 0x10
};

// FUNCTION: KNIGHTRIDER 0x00532070
int CUnk0x00532070::Unk0x00532070()
{
    CUnkNumberOwner* owner = reinterpret_cast<CUnkNumberOwner*>(this);
    CUnkSlotProperty* root = owner->m_store->m_tree->Unk0x0043fc60(0).Property();
    return reinterpret_cast<CFixedPropIntList*>(root->m_list)->Unk0x0043f280(owner->m_index);
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x00439c70
#pragma auto_inline(off)
void* CUnk0x00439c70::Unk0x00439c70(int p_index)
{
    return (*(void***)((char*)this + 8))[p_index];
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

// FUNCTION: KNIGHTRIDER 0x00541c80
void CFormDebriefMission::Unk0x00541c80()
{
    CFormDebriefMission* form = this;
    reinterpret_cast<CUnkViewAt0xf4*>(form)->Unk0xcc(0);
    if (form->m_unk0x28c == 0) {
        form->m_unk0x284 = 4;
    }
    form->Unk0x0053e340();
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

// Sets the form state and closes the form when the sender asks it to. // name guessed
// FUNCTION: KNIGHTRIDER 0x00541e10
void CFormDebriefMission::On0x00541e10(void* p_sender)
{
    if (p_sender == reinterpret_cast<void*>(1)) {
        m_unk0x284 = 0x12;
        reinterpret_cast<CUnkViewAt0xf4*>(this)->Unk0x8c(0);
    }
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
    CUnkChapter* state = static_cast<CUnkChapter*>(game->m_unk0x198.Unk0x00439c70(chapter));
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

// As in menu_window_focus.cpp. Here the original puts it in place.
inline bool CDaviGameObject::IsKindOf(const CUnk0x0051e0a0* p_type) const
{
    for (const CUnk0x0051e0a0* type = GetType(); type; type = type->m_parent) {
        if (type == p_type) {
            return true;
        }
    }
    return false;
}

extern CUnk0x0051e0a0 g_unk0x0065a938;

// FUNCTION: KNIGHTRIDER 0x00542be0
void CFormEnterName::On0x00542be0(void* p_sender)
{
    CDaviGameObject* control = *reinterpret_cast<CDaviGameObject**>(reinterpret_cast<char*>(this) + 0x2e8);
    m_unk0x284 = 2;
    reinterpret_cast<CUnkViewAt0xf4*>(control ? (control->IsKindOf(&g_unk0x0065a938) ? control : 0) : 0)->Unk0x94(true);
}

// The class is the one of g_unk0x0065a938 (name_links.cpp).
class CDaviMenuControlEditGrid {
public:
    void Unk0x00499340(char p_character); // makes the cell of a character the current one
};

bool Unk0x0054d990(); // trivial_methods.cpp

// Does not match yet: the original gives the form to the last call as well.
// FUNCTION: KNIGHTRIDER 0x00543180
void CFormEnterName::Unk0x00543180()
{
    reinterpret_cast<CUnkViewAt0xf4*>(this)->Unk0xf4(0);
    CDaviGameObject* control = *reinterpret_cast<CDaviGameObject**>(reinterpret_cast<char*>(this) + 0x2e8);
    char character = *(reinterpret_cast<char*>(this) + 0x322);
    reinterpret_cast<CDaviMenuControlEditGrid*>(control ? (control->IsKindOf(&g_unk0x0065a938) ? control : 0) : 0)
        ->Unk0x00499340(character);
    Unk0x0054d990();
}

class CDaviIniFile {
public:
    int SectionCount() const;
};

// One line of a table of high scores.
class CUnkScore {
public:
    char m_unk0x00[8];
    DaviString m_name; // 0x08
    int m_score;       // 0x0c
};

// A table of high scores. It counts and reads its lines with the functions of two other classes.
class CUnkScoreTable {
public:
    char m_unk0x00[0x20];
    int m_mission; // 0x20

    int Count() { return reinterpret_cast<CUnk0x00530cd0*>(this)->Unk0x00530cd0(); }
    CUnkScore* Line(int p_index)
    {
        return reinterpret_cast<CUnkScore*>(reinterpret_cast<CUnk0x00439c70*>(this)->Unk0x00439c70(p_index));
    }
};

class CUnk0x0054b070 {
public:
    CUnkControl* Unk0x0054b070() const;
};

// FUNCTION: KNIGHTRIDER 0x00543ca0
void CFormHighScore::Unk0x00543ca0()
{
    DaviString places;
    DaviString names;
    DaviString scores;
    DaviString title;
    CUnkPlayerForm* form = reinterpret_cast<CUnkPlayerForm*>(this);
    CUnk0x00439c70* tables = &form->m_unk0x2c4->m_unk0x1c8;
    int index = CastMissionControl(*reinterpret_cast<CDaviGameObject**>(reinterpret_cast<char*>(this) + 0x4b4))->m_index;
    if (index < reinterpret_cast<CUnk0x00530cd0*>(tables)->Unk0x00530cd0()) {
        CUnkScoreTable* table = reinterpret_cast<CUnkScoreTable*>(tables->Unk0x00439c70(index));
        CUnkMissionData* mission = form->m_unk0x2c4->Mission(table->m_mission);
        title = TextTable()->Unk0x004de250(mission->Name()->Unk0x00530cd0());
        for (int i = 0; i < table->Count(); i++) {
            places += DaviString::Format("%d~", i + 1);
            names += DaviString::Format("%s~", table->Line(i)->m_name.Text());
            scores += DaviString::Format("%5d~", table->Line(i)->m_score);
        }
    }
    else {
        CUnkScoreTable* table =
            reinterpret_cast<CUnkScoreTable*>(reinterpret_cast<CDaviIniFile*>(tables)->SectionCount());
        title = TextTable()->Unk0x004de250(0x72);
        for (int i = 0; i < table->Count(); i++) {
            places += DaviString::Format("%d~", i + 1);
            names += DaviString::Format("%s~", table->Line(i)->m_name.Text());
            scores += DaviString::Format("%5d~", table->Line(i)->m_score);
        }
    }
    Unk0x0053ebe0(reinterpret_cast<CUnk0x00545180*>(this)->Unk0x00545180(), title);
    Unk0x0053ebe0(reinterpret_cast<CUnk0x00549430*>(this)->Unk0x00549430(), title);
    Unk0x0053ebe0(reinterpret_cast<CUnk0x00549470*>(this)->Unk0x00549470(), places);
    Unk0x0053ebe0(reinterpret_cast<CUnk0x005494b0*>(this)->Unk0x005494b0(), names);
    Unk0x0053ebe0(reinterpret_cast<CUnk0x0054b070*>(this)->Unk0x0054b070(), scores);
}

class CUnkMissionKeeper {
public:
    CUnkMissionData* Unk0x00417750(int p_id);

    char m_unk0x00[0x18];
    CUnk0x0043fc80* m_missions; // 0x18
};

// FUNCTION: KNIGHTRIDER 0x00417750
CUnkMissionData* CUnkMissionKeeper::Unk0x00417750(int p_id)
{
    return m_missions->Unk0x0043fc80(p_id).Get();
}

class CUnk0x0048d0d0 {
public:
    void Unk0x0048d0d0(int p_index); // form_sound_texts.cpp
};

// The parts of a mission form that the two functions below use.
struct CUnkMissionLists {
    char m_unk0x00[0x198];
    CUnk0x00439c70 m_records; // 0x198
};

class CUnkMissionForm {
public:
    virtual void V00(), V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28(), V2c(), V30(), V34(),
        V38(), V3c(), V40(), V44(), V48(), V4c(), V50(), V54(), V58(), V5c(), V60(), V64(), V68(), V6c(), V70(),
        V74(), V78(), V7c(), V80(), V84(), V88(), V8c(), V90(), V94(), V98(), V9c(), Va0(), Va4(), Va8(), Vac(),
        Vb0(), Vb4(), Vb8(), Vbc(), Vc0(), Vc4(), Vc8();
    virtual void Vcc(int p_unk);

    void Unk0x00548e10(int p_unused);
    bool Unk0x00548600();

    char m_unk0x04[0x2c4 - 4];
    CUnkMissionLists* m_lists; // 0x2c4
    char m_unk0x2c8[0x324 - 0x2c8];
    CDaviGameObject* m_control; // 0x324
    char m_unk0x328[0x4a4 - 0x328];
    CDaviGameObject* m_choice; // 0x4a4
};

// FUNCTION: KNIGHTRIDER 0x00548e10
void CUnkMissionForm::Unk0x00548e10(int p_unused)
{
    reinterpret_cast<CUnk0x0048d0d0*>(reinterpret_cast<char*>(m_lists) + 0x1b0)
        ->Unk0x0048d0d0(CastMissionControl(m_control)->m_index);
    reinterpret_cast<CUnkButtonForm*>(this)->Unk0x0053e730(0, 0);
    reinterpret_cast<CUnkButtonForm*>(this)->Unk0x0053e730(1, 0);
    reinterpret_cast<CUnkButtonForm*>(this)->Unk0x0053e730(2, 0);
}

// FUNCTION: KNIGHTRIDER 0x00548600
bool CUnkMissionForm::Unk0x00548600()
{
    int index = CastMissionControl(m_choice)->m_index;
    const char* record = static_cast<const char*>(m_lists->m_records.Unk0x00439c70(index));
    bool free = !record[4] && record[5];
    if (!free) {
        Vcc(0);
        return reinterpret_cast<CFormDebriefMission*>(this)->Unk0x0053e340();
    }
    return false;
}

class CUnk0x0043fcc0 {
public:
    void* Unk0x0043fcc0(); // list_broadcast_and_points.cpp
};

struct CUnkTextRow {
    char m_unk0x00[0x18];
    CUnk0x0043fcc0* m_value; // 0x18
};

struct CUnkMissionTexts {
    char m_unk0x00[0x28];
    CFixedPropFKList* m_first;  // 0x28
    CFixedPropFKList* m_second; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x00546740
DaviString CFormMissionInfo::Unk0x00546740(int p_index)
{
    CUnkPlayerForm* form = reinterpret_cast<CUnkPlayerForm*>(this);
    form->m_unk0x2c4->Current();
    DaviString text("");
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
    CUnkMissionTexts* mission = reinterpret_cast<CUnkMissionTexts*>(form->m_unk0x2c4->Mission(id));
    switch (form->m_unk0x28c) {
    case 0:
    case 2: {
        CFixedPropFKList* list = mission->m_first;
        CUnkTextRow* row = reinterpret_cast<CUnkTextRow*>(list->Unk0x0043f7e0(p_index));
        text = *static_cast<DaviString*>(row->m_value->Unk0x0043fcc0());
        break;
    }
    case 1:
    case 3: {
        CFixedPropFKList* list = mission->m_second;
        CUnkTextRow* row = reinterpret_cast<CUnkTextRow*>(list->Unk0x0043f7e0(p_index));
        text = *static_cast<DaviString*>(row->m_value->Unk0x0043fcc0());
        break;
    }
    }
    return text;
}

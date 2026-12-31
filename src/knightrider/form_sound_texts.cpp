#include "form_texts.h"

// What a settings form does when a choice changes: it shows the name of the new one. The form is LIKELY
// CFormOptionsSound and its neighbours; all names here are ours.

extern CUnk0x0051e0a0 g_unk0x0065aa20;

class CUnk0x0054b070 {
public:
    CUnkControl* Unk0x0054b070() const;
};

class CUnk0x0054b1a0 {
public:
    CUnkControl* Unk0x0054b1a0() const;
};

class CUnk0x0054ca30 {
public:
    CUnkControl* Unk0x0054ca30() const;
};

class CUnk0x0054cb80 {
public:
    CUnkControl* Unk0x0054cb80() const;
};

class CUnk0x0054ccb0 {
public:
    CUnkControl* Unk0x0054ccb0() const;
};

class CUnk0x0054cdd0 {
public:
    CUnkControl* Unk0x0054cdd0() const;
};

class CUnk0x0053bba0 {
public:
    void Unk0x0053bba0();
};

class CUnkNamedEntry {
public:
    char m_unk0x00[8];
    DaviString m_name; // 0x08
};

class CUnk0x0054cc90 {
public:
    const DaviString& Unk0x0054cc90(int p_index) const;

    char m_unk0x00[0x380];
    CUnkNamedEntry** m_entries; // 0x380
};

// trivial_methods.cpp has it as returning a number.
int Unk0x00484500();

class CUnk0x0048d0d0 {
public:
    void Unk0x0048d0d0(int p_unk);
};

class CUnkSoundView {
public:
    char m_unk0x00[0x8c];
    bool m_unk0x8c; // 0x8c
};

class CUnkSoundSettings {
public:
    char m_unk0x00[0x1b0];
    CUnk0x0048d0d0 m_unk0x1b0; // 0x1b0
};

class CUnkSoundForm : public CUnkButtonForm {
public:

    char m_unk0x00[0x34];
    CUnkSoundView* m_view;         // 0x34
    char m_unk0x38[0x176 - 0x38];
    bool m_ready;                  // 0x176
    char m_unk0x177[0x2c4 - 0x177];
    CUnkSoundSettings* m_settings; // 0x2c4
    CUnk0x0053bba0* m_unk0x2c8;    // 0x2c8
    char m_unk0x2cc[0x2fc - 0x2cc];
    CDaviGameObject* m_unk0x2fc; // 0x2fc
    char m_unk0x300[0x310 - 0x300];
    CDaviGameObject* m_unk0x310; // 0x310
    char m_unk0x314[0x324 - 0x314];
    CDaviGameObject* m_unk0x324; // 0x324
    char m_unk0x328[0x338 - 0x328];
    CDaviGameObject* m_unk0x338; // 0x338
    char m_unk0x33c[0x34c - 0x33c];
    CDaviGameObject* m_unk0x34c; // 0x34c
    char m_unk0x350[0x360 - 0x350];
    CDaviGameObject* m_unk0x360; // 0x360
};

static inline bool IsChoice(const CDaviGameObject* p_object)
{
    for (const CUnk0x0051e0a0* type = p_object->GetType(); type; type = type->m_parent) {
        if (type == &g_unk0x0065aa20) {
            return true;
        }
    }
    return false;
}

static inline CDaviGameObject* CastChoice(CDaviGameObject* p_object)
{
    return p_object ? (IsChoice(p_object) ? p_object : 0) : 0;
}

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0054cc90
const DaviString& CUnk0x0054cc90::Unk0x0054cc90(int p_index) const
{
    return m_entries[p_index]->m_name;
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0054af80
void CUnkButtonForm::On0x0054af80(void* p_sender)
{
    CUnkSoundForm* form = static_cast<CUnkSoundForm*>(this);
    if (form->m_ready) {
        if (CastChoice(form->m_unk0x2fc)) {
            switch (CastChoice(form->m_unk0x2fc)->m_index) {
            case 0:
                Unk0x0053ebe0(reinterpret_cast<CUnk0x0054b070*>(this)->Unk0x0054b070(), Unk0x0053e620()->Unk0x004de250(0x1669));
                break;
            case 1:
                Unk0x0053ebe0(reinterpret_cast<CUnk0x0054b070*>(this)->Unk0x0054b070(), Unk0x0053e620()->Unk0x004de250(0x166a));
                break;
            case 2:
                Unk0x0053ebe0(reinterpret_cast<CUnk0x0054b070*>(this)->Unk0x0054b070(), Unk0x0053e620()->Unk0x004de250(0x166b));
                break;
            }
            form->m_unk0x2c8->Unk0x0053bba0();
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x0054b0b0
void CUnkButtonForm::On0x0054b0b0(void* p_sender)
{
    CUnkSoundForm* form = static_cast<CUnkSoundForm*>(this);
    if (form->m_ready) {
        if (CastChoice(form->m_unk0x310)) {
            switch (CastChoice(form->m_unk0x310)->m_index) {
            case 0:
                Unk0x0053ebe0(reinterpret_cast<CUnk0x0054b1a0*>(this)->Unk0x0054b1a0(), Unk0x0053e620()->Unk0x004de250(0x166d));
                break;
            case 1:
                Unk0x0053ebe0(reinterpret_cast<CUnk0x0054b1a0*>(this)->Unk0x0054b1a0(), Unk0x0053e620()->Unk0x004de250(0x166e));
                break;
            case 2:
                Unk0x0053ebe0(reinterpret_cast<CUnk0x0054b1a0*>(this)->Unk0x0054b1a0(), Unk0x0053e620()->Unk0x004de250(0x166c));
                break;
            }
            form->m_unk0x2c8->Unk0x0053bba0();
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x0054c930
void CUnkButtonForm::On0x0054c930(void* p_sender)
{
    CUnkSoundForm* form = static_cast<CUnkSoundForm*>(this);
    if (form->m_ready) {
        if (CastChoice(form->m_unk0x324)) {
            switch (CastChoice(form->m_unk0x324)->m_index) {
            case 0:
                Unk0x0053ebe0(reinterpret_cast<CUnk0x0054ca30*>(this)->Unk0x0054ca30(), Unk0x0053e620()->Unk0x004de250(0x1659));
                break;
            case 1:
                Unk0x0053ebe0(reinterpret_cast<CUnk0x0054ca30*>(this)->Unk0x0054ca30(), Unk0x0053e620()->Unk0x004de250(0x165a));
                break;
            case 2:
                Unk0x0053ebe0(reinterpret_cast<CUnk0x0054ca30*>(this)->Unk0x0054ca30(), Unk0x0053e620()->Unk0x004de250(0x165b));
                break;
            case 3:
                Unk0x0053ebe0(reinterpret_cast<CUnk0x0054ca30*>(this)->Unk0x0054ca30(), Unk0x0053e620()->Unk0x004de250(0x165c));
                break;
            }
            form->m_unk0x2c8->Unk0x0053bba0();
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x0054ca70
void CUnkButtonForm::On0x0054ca70(void* p_sender)
{
    CUnkSoundForm* form = static_cast<CUnkSoundForm*>(this);
    if (form->m_ready) {
        if (CastChoice(form->m_unk0x338)) {
            switch (CastChoice(form->m_unk0x338)->m_index) {
            case 0:
                Unk0x0053ebe0(reinterpret_cast<CUnk0x0054cb80*>(this)->Unk0x0054cb80(), "640x480");
                break;
            case 1:
                Unk0x0053ebe0(reinterpret_cast<CUnk0x0054cb80*>(this)->Unk0x0054cb80(), "800x600");
                break;
            case 2:
                Unk0x0053ebe0(reinterpret_cast<CUnk0x0054cb80*>(this)->Unk0x0054cb80(), "1024x768");
                break;
            case 3:
                Unk0x0053ebe0(reinterpret_cast<CUnk0x0054cb80*>(this)->Unk0x0054cb80(), "1280x1024");
                break;
            case 4:
                Unk0x0053ebe0(reinterpret_cast<CUnk0x0054cb80*>(this)->Unk0x0054cb80(), "1600x1200");
                break;
            }
            form->m_unk0x2c8->Unk0x0053bba0();
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x0054cbc0
void CUnkButtonForm::On0x0054cbc0(void* p_sender)
{
    CUnkSoundForm* form = static_cast<CUnkSoundForm*>(this);
    if (form->m_ready) {
        if (CastChoice(form->m_unk0x34c)) {
            CDaviGameObject* choice = CastChoice(form->m_unk0x34c);
            Unk0x0053ebe0(reinterpret_cast<CUnk0x0054ccb0*>(this)->Unk0x0054ccb0(), reinterpret_cast<CUnk0x0054cc90*>(Unk0x00484500())->Unk0x0054cc90(choice->m_index));
            form->m_unk0x2c8->Unk0x0053bba0();
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x0054ccf0
void CUnkButtonForm::On0x0054ccf0(void* p_sender)
{
    CUnkSoundForm* form = static_cast<CUnkSoundForm*>(this);
    if (form->m_ready) {
        if (CastChoice(form->m_unk0x360)) {
            switch (CastChoice(form->m_unk0x360)->m_index) {
            case 0:
                Unk0x0053ebe0(reinterpret_cast<CUnk0x0054cdd0*>(this)->Unk0x0054cdd0(), Unk0x0053e620()->Unk0x004de250(0x165d));
                break;
            case 1:
                Unk0x0053ebe0(reinterpret_cast<CUnk0x0054cdd0*>(this)->Unk0x0054cdd0(), Unk0x0053e620()->Unk0x004de250(0x165e));
                break;
            }
            form->m_unk0x2c8->Unk0x0053bba0();
        }
    }
}

class CCampaign {
public:
    void Unk0x00530ac0(); // counted_deleting_destructors.cpp
};

struct CUnkPlayerSettingsPart {
    char m_unk0x00[0x80];
    int m_state; // 0x80
};

class CUnkPickingForm {
public:
    void Unk0x00549520();
    void Unk0x00548d90(void* p_sender);
    void Unk0x005494f0(int p_unk);
};

static inline CUnk0x00530ce0* Unk0x00549520Slots(CUnkSoundSettings* p_settings)
{
    return reinterpret_cast<CUnk0x00530ce0*>(&p_settings->m_unk0x1b0);
}

// FUNCTION: KNIGHTRIDER 0x005494f0
void CUnkPickingForm::Unk0x005494f0(int p_unk)
{
    int& state = reinterpret_cast<int*>(this)[0x284 / 4];
    if (state == 11) {
        state = 4;
        if (p_unk == 1) {
            Unk0x00549520();
        }
    }
}

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x00549520
void CUnkPickingForm::Unk0x00549520()
{
    CUnkSoundForm* form = reinterpret_cast<CUnkSoundForm*>(this);
    form->m_view->m_unk0x8c = true;
    CUnkSoundSettings* settings = form->m_settings;
    reinterpret_cast<CCampaign*>(Unk0x00549520Slots(settings)->Unk0x00530ce0())->Unk0x00530ac0();
    reinterpret_cast<CUnkPlayerForm*>(this)->Unk0x00548f10();
    form->m_view->m_unk0x8c = false;
    reinterpret_cast<CUnkPlayerSettingsPart*>(form->m_settings)->m_state = 3;
}
#pragma auto_inline(on)

// The choice control, seen through the virtual that sets whether it is shown.
class CUnkChoiceSwitch {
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
    virtual void Unk0x94(bool p_on);
};

// FUNCTION: KNIGHTRIDER 0x00548d90
void CUnkPickingForm::Unk0x00548d90(void* p_sender)
{
    CUnkSoundForm* form = reinterpret_cast<CUnkSoundForm*>(this);
    form->m_view->m_unk0x8c = true;
    reinterpret_cast<CUnkChoiceSwitch*>(CastChoice(form->m_unk0x324))->Unk0x94(true);
    reinterpret_cast<CUnkPlayerForm*>(this)->Unk0x00548f10();
    reinterpret_cast<CUnkButtonForm*>(this)->Unk0x0053e5c0(1);
    form->m_view->m_unk0x8c = false;
}

// FUNCTION: KNIGHTRIDER 0x00548e90
void CUnkButtonForm::On0x00548e90(void* p_sender)
{
    CUnkSoundForm* form = static_cast<CUnkSoundForm*>(this);
    form->m_view->m_unk0x8c = true;
    form->m_settings->m_unk0x1b0.Unk0x0048d0d0(CastChoice(form->m_unk0x324)->m_index);
    static_cast<CUnkPlayerForm*>(this)->Unk0x00548f10();
    form->m_view->m_unk0x8c = false;
    form->m_unk0x2c8->Unk0x0053bba0();
}

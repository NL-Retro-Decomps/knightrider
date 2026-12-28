#include "davi_language.h"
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

class CUnkButtonForm {
public:
    void Unk0x0053e730(int p_unk1, int p_unk2);
    void Unk0x0053e920(int p_button, const DaviString& p_text);
    void Unk0x0053ebe0(CUnkControl* p_control, DaviString p_text);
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

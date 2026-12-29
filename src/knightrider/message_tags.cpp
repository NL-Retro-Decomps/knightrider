// The memory card messages: the three states of the box, and the text with its tags filled in. CAppGameStateMCMessage
// and the tags are the game's; the names of the other classes, the functions and the members are ours.

#include "davi_language.h"
#include "davi_string.h"
#include "form_texts.h"

#include <string.h>

// GLOBAL: KNIGHTRIDER 0x00643a98
const char* g_unk0x00643a98 = "#NAME_OF_GAME#";
// GLOBAL: KNIGHTRIDER 0x00643a9c
const char* g_unk0x00643a9c = "#SIZE_OF_SAVEGAME#";
// GLOBAL: KNIGHTRIDER 0x00643aa0
const char* g_unk0x00643aa0 = "#NUMBER_OF_SLOT#";

extern CUnk0x0051e0a0 g_unk0x0065a9e0;

class CUnkStringValue {
public:
    void Unk0x0043b5f0(DaviString p_value);
};

class CUnkControl {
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
    virtual const CUnk0x0051e0a0* GetType() const; // vtable+0x3c
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V1a();
    virtual void V1b();
    virtual void V1c();
    virtual void V1d();
    virtual void V1e();
    virtual void V1f();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void Unk0x8c(bool p_shown);

    void Unk0x0049b0e0();
    void SetText(const DaviString& p_text) { m_text.Unk0x0043b5f0(p_text); }

    __forceinline bool IsKindOf(const CUnk0x0051e0a0* p_type) const
    {
        const CUnk0x0051e0a0* type = GetType();
        while (type) {
            if (type == p_type) {
                return true;
            }
            type = type->m_parent;
        }
        return false;
    }

    char m_unk0x04[0x628 - 0x04];
    CUnkStringValue m_text; // 0x628
};

static __forceinline CUnk0x004ddfc0* Texts()
{
    if (!g_unk0x0065b624) {
        g_unk0x0065b624 = new CUnk0x004ddfc0;
    }
    return g_unk0x0065b624;
}

static __forceinline CUnkControl* Label(CUnkControl* p_control)
{
    return p_control ? (p_control->IsKindOf(&g_unk0x0065a9e0) ? p_control : 0) : 0;
}

struct CUnkMessageText {
    char m_unk0x00[0x2a0];
    CUnkControl* m_body; // 0x2a0
};

struct CUnkMessageBox {
    char m_unk0x00[0x2ac];
    CUnkControl* m_third; // 0x2ac
    char m_unk0x2b0[0x2c0 - 0x2b0];
    CUnkControl* m_second; // 0x2c0
    char m_unk0x2c4[0x2d4 - 0x2c4];
    CUnkControl* m_first; // 0x2d4
};

class CAppGameStateMCMessage {
public:
    DaviString Unk0x00532860(int p_id);
    void Unk0x0053f5f0(int p_id);
    void Unk0x0053f870(int p_id);
    void Unk0x0053fbc0(int p_id);

    char m_unk0x00[0x30];
    DaviString m_nameOfGame; // 0x30
    char m_unk0x34[0x48 - 0x34];
    CUnk0x004ddfc0 m_language; // 0x48
    int m_sizeOfSavegame; // 0x64: in bytes
    char m_unk0x68[0x6c - 0x68];
    CUnkMessageText* m_text; // 0x6c
    CUnkMessageBox* m_box;   // 0x70
};

// FUNCTION: KNIGHTRIDER 0x00532860
DaviString CAppGameStateMCMessage::Unk0x00532860(int p_id)
{
    DaviString text;
    text = m_language.Unk0x004de250(p_id);
    int pos = text.FindNoCase(g_unk0x00643a98, 0);
    while (pos >= 0) {
        text = text.Mid(0, pos) + m_nameOfGame + text.Mid(pos + strlen(g_unk0x00643a98), -1);
        pos = text.FindNoCase(g_unk0x00643a98, 0);
    }
    pos = text.FindNoCase(g_unk0x00643a9c, 0);
    while (pos >= 0) {
        text = text.Mid(0, pos) + DaviString::Format("%d", m_sizeOfSavegame / 1024 + 1)
             + text.Mid(pos + strlen(g_unk0x00643a9c), -1);
        pos = text.FindNoCase(g_unk0x00643a9c, 0);
    }
    pos = text.FindNoCase(g_unk0x00643aa0, 0);
    while (pos >= 0) {
        text = text.Mid(0, pos) + DaviString::Format("%d", 1) + text.Mid(pos + strlen(g_unk0x00643aa0), -1);
        pos = text.FindNoCase(g_unk0x00643aa0, 0);
    }
    return text;
}

// FUNCTION: KNIGHTRIDER 0x0053f5f0
void CAppGameStateMCMessage::Unk0x0053f5f0(int p_id)
{
    Label(m_box->m_first)->SetText(Texts()->Unk0x004de250(101));
    Label(m_box->m_first)->Unk0x0049b0e0();
    Label(m_box->m_first)->Unk0x8c(true);
    Label(m_box->m_second)->Unk0x8c(false);
    Label(m_box->m_third)->Unk0x8c(false);
    Label(m_text->m_body)->SetText(Unk0x00532860(p_id));
    Label(m_text->m_body)->Unk0x0049b0e0();
}

// FUNCTION: KNIGHTRIDER 0x0053f870
void CAppGameStateMCMessage::Unk0x0053f870(int p_id)
{
    Label(m_box->m_first)->SetText(Texts()->Unk0x004de250(105));
    Label(m_box->m_first)->Unk0x0049b0e0();
    Label(m_box->m_second)->SetText(Texts()->Unk0x004de250(106));
    Label(m_box->m_second)->Unk0x0049b0e0();
    Label(m_box->m_first)->Unk0x8c(true);
    Label(m_box->m_second)->Unk0x8c(true);
    Label(m_box->m_third)->Unk0x8c(false);
    Label(m_text->m_body)->SetText(Unk0x00532860(p_id));
    Label(m_text->m_body)->Unk0x0049b0e0();
}

// FUNCTION: KNIGHTRIDER 0x0053fbc0
void CAppGameStateMCMessage::Unk0x0053fbc0(int p_id)
{
    Label(m_box->m_first)->Unk0x8c(false);
    Label(m_box->m_second)->Unk0x8c(false);
    Label(m_box->m_third)->Unk0x8c(false);
    Label(m_text->m_body)->SetText(Unk0x00532860(p_id));
    Label(m_text->m_body)->Unk0x0049b0e0();
}

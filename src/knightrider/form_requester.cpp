#include "form_texts.h"

// What a form that asks something is given, and how it shows it. CFormBaseRequester and CFormButtonRequester
// are the game's names (from its RTTI); the other names are ours.

// The type record of the control that shows the text.
extern CUnk0x0051e0a0 g_unk0x0065a9e0;

class CUnk0x0053ee60 {
public:
    CUnkControl* Unk0x0053ee60() const;
};

class CUnkRequest {
public:
    int m_unk0x00;      // 0x00
    int m_unk0x04;      // 0x04
    int m_textId;       // 0x08
    DaviString m_title; // 0x0c
    DaviString m_text;  // 0x10
    int m_unk0x14;      // 0x14
};

class CFormBaseRequester : public CUnkButtonForm {
public:
    void Unk0x0053eb50(CUnkRequest p_request);

    char m_unk0x00[0x28c];
    CUnkRequest m_request; // 0x28c
};

class CFormButtonRequester : public CFormBaseRequester {
public:
    void Unk0x0053ed80(CUnkRequest p_request);

    char m_unk0x2a4[0x2cc - 0x2a4];
    CDaviGameObject* m_label; // 0x2cc
};

static inline bool IsLabel(const CDaviGameObject* p_object)
{
    for (const CUnk0x0051e0a0* type = p_object->GetType(); type; type = type->m_parent) {
        if (type == &g_unk0x0065a9e0) {
            return true;
        }
    }
    return false;
}

static inline CUnkControl* CastLabel(CDaviGameObject* p_object)
{
    return reinterpret_cast<CUnkControl*>(p_object ? (IsLabel(p_object) ? p_object : 0) : 0);
}

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0053eb50
void CFormBaseRequester::Unk0x0053eb50(CUnkRequest p_request)
{
    m_request = p_request;
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0053ed80
void CFormButtonRequester::Unk0x0053ed80(CUnkRequest p_request)
{
    Unk0x0053eb50(p_request);
    if (p_request.m_text.Length() == 0) {
        Unk0x0053e5f0(CastLabel(m_label), p_request.m_textId);
    }
    else {
        Unk0x0053ebe0(reinterpret_cast<CUnk0x0053ee60*>(this)->Unk0x0053ee60(), p_request.m_text);
    }
}

class CFormTwoButtonRequester : public CFormBaseRequester {
public:
    void Unk0x0053f390(CUnkRequest p_request);

    char m_unk0x2a4[0x2cc - 0x2a4];
    CDaviGameObject* m_label; // 0x2cc
};

// The game's name of the class is from its RTTI.
// FUNCTION: KNIGHTRIDER 0x0053f390
void CFormTwoButtonRequester::Unk0x0053f390(CUnkRequest p_request)
{
    Unk0x0053eb50(p_request);
    Unk0x0053e5f0(CastLabel(m_label), p_request.m_textId);
}

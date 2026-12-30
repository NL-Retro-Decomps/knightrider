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

class CUnkSwitched {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5c();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6c();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7c();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void Unk0x8c(bool p_on);
};

class CDaviMenuControlField;

class CDaviMenuWindow {
public:
    void Unk0x004a5bf0(CDaviMenuControlField* p_field); // round_robin_rows.cpp
};

struct CUnkShownField {
    char m_unk0x00[0x10];
    DaviString m_name;         // 0x10
    char m_unk0x14[8];
    CDaviGameObject* m_label;  // 0x1c
};

class CFormNavigation : public CUnkSwitched {
public:
    void Unk0x0053f160();

    char m_unk0x04[0x290 - 4];
    CUnkShownField m_info;     // 0x290
    char m_unk0x2b0[0x10];
    CDaviGameObject* m_second; // 0x2c0
    char m_unk0x2c4[0x10];
    CDaviGameObject* m_third;  // 0x2d4
};

// The game's name of the class is from its RTTI.
// FUNCTION: KNIGHTRIDER 0x0053f160
void CFormNavigation::Unk0x0053f160()
{
    m_info.m_name = "LblInfo";
    reinterpret_cast<CDaviMenuWindow*>(this)->Unk0x004a5bf0(reinterpret_cast<CDaviMenuControlField*>(&m_info));
    reinterpret_cast<CUnkSwitched*>(CastLabel(m_info.m_label))->Unk0x8c(false);
    reinterpret_cast<CUnkSwitched*>(CastLabel(m_second))->Unk0x8c(false);
    reinterpret_cast<CUnkSwitched*>(CastLabel(m_third))->Unk0x8c(false);
    Unk0x8c(false);
}

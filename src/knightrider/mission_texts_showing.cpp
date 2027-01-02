// The form that shows a mission: its texts and the logo of the language. The names are ours.

#include "button_form.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_array.h"
#include "davi_language.h"
#include "davi_string.h"

class CUnk0x0051e0a0;
extern CUnk0x0051e0a0 g_unk0x0065a9a0;
extern CUnk0x0051e0a0 g_unk0x0065a9e0;

class CUnkStringValue {
public:
    void Unk0x0043b5f0(DaviString p_value); // form_controls_texts.cpp
};
// The table of a control, as far as the slot that is called here.
struct CUnkToggled {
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
    virtual void V0f();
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
    virtual void Unk0x88(bool p_value);
    virtual void Unk0x8c(bool p_value);
    virtual void V24();
    virtual void Unk0x94(bool p_value);
};

extern CUnk0x004ddfc0* g_unk0x0065b624; // small_calls.cpp: the text table

static __forceinline CUnk0x004ddfc0* LanguageTexts()
{
    if (!g_unk0x0065b624) {
        g_unk0x0065b624 = new CUnk0x004ddfc0;
    }
    return g_unk0x0065b624;
}

// GLOBAL: KNIGHTRIDER 0x00631d74
const char* g_unk0x00631d74 = "Logo.nif";

// GLOBAL: KNIGHTRIDER 0x00631d78
const char* g_unk0x00631d78 = "FRLogo.nif";

// The counted pointer whose destructor the linker folded with others (0x0043b940, ini_file_system.cpp).
class CFixedProperty;
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr(); // 0x0043b940

    CDaviRC* Get() const { return m_object; }

    CDaviRC* m_object; // 0x00
};

class CUnkMissionData : public CDaviRC {};
class CUnkMissionRef : public CDaviRCPtr<CUnkMissionData> {};

class CUnk0x0043fc80 {
public:
    CUnkMissionRef Unk0x0043fc80(int p_id); // form_button_texts.cpp: the row of that number

    // The row, with the pointer to it released through 0x0043b940.
    void* Row(int p_id)
    {
        typedef CDaviRCPtr<CFixedProperty> (CUnk0x0043fc80::*Finder)(int);
        Finder find = reinterpret_cast<Finder>(&CUnk0x0043fc80::Unk0x0043fc80);
        return (this->*find)(p_id).Get();
    }
};

class CUnk0x00530cd0 {
public:
    int Unk0x00530cd0(); // trivial_methods.cpp: the number of a property
};

static __forceinline const DaviString& TextOf(CUnk0x00530cd0* p_number)
{
    return LanguageTexts()->Unk0x004de250(p_number->Unk0x00530cd0());
}

// What the briefing form shows of one mission.
struct CUnkShownMissionRow {
    char m_unk0x00[0x48];
    CUnk0x00530cd0* m_unk0x48; // 0x48
    CUnk0x00530cd0* m_unk0x4c; // 0x4c
    char m_unk0x50[0x54 - 0x50];
    CUnk0x00530cd0* m_unk0x54; // 0x54
};

struct CUnkShownSetup {
    char m_unk0x00[0x20];
    CUnk0x0043fc80* m_missions; // 0x20
    char m_unk0x24[0x8c - 0x24];
    int m_mission; // 0x8c
    char m_unk0x90[0xc8 - 0x90];
    int m_language; // 0xc8: LIKELY, case 2 takes the French logo
};

struct CUnkTextHolder {
    char m_unk0x00[0x628];
    CUnkStringValue m_text; // 0x628
};

class CDaviGameObject {
public:
    bool IsKindOf(const CUnk0x0051e0a0* p_type) const; // 0x0041bda0, form_controls_texts.cpp
};

// The same cast as CastControl, with the question for the type as a call.
static __forceinline CUnkControl* CastLabel(CUnkControl* p_control)
{
    return p_control
        ? (reinterpret_cast<CDaviGameObject*>(p_control)->IsKindOf(&g_unk0x0065a9e0) ? p_control : 0)
        : 0;
}

static __forceinline CUnkControl* CastState(CUnkControl* p_control)
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9a0), p_control);
}

// FUNCTION: KNIGHTRIDER 0x0041b9c0
void CUnkButtonForm::On0x0041b9c0(void* p_sender)
{
    CUnkShownSetup* setup = reinterpret_cast<CUnkShownSetup*>(Pointer(0x360));
    CUnkShownMissionRow* row = static_cast<CUnkShownMissionRow*>(setup->m_missions->Row(setup->m_mission));
    DaviString heading("Zwei bier");
    DaviString name(TextOf(row->m_unk0x48));
    DaviString third(TextOf(row->m_unk0x54));
    DaviString second(TextOf(row->m_unk0x4c));
    CUnkTextHolder* label = reinterpret_cast<CUnkTextHolder*>(CastLabel(Control(0x2b4)));
    label->m_text.Unk0x0043b5f0(name);
    label = reinterpret_cast<CUnkTextHolder*>(CastLabel(Control(0x2c8)));
    label->m_text.Unk0x0043b5f0(third);
    label = reinterpret_cast<CUnkTextHolder*>(CastLabel(Control(0x2dc)));
    label->m_text.Unk0x0043b5f0(second);
    CastLabel(Control(0x2b4))->Unk0x0049b0e0();
    CastLabel(Control(0x2c8))->Unk0x0049b0e0();
    CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), Control(0x2dc))->Unk0x0049b0e0();
    switch (reinterpret_cast<CUnkShownSetup*>(Pointer(0x360))->m_language) {
    case 0:
    case 1:
    case 3: {
        Unk0x00540610(CastState(Control(0x28c)), g_unk0x00631d74);
        break;
    }
    case 2: {
        Unk0x00540610(CastState(Control(0x28c)), g_unk0x00631d78);
        break;
    }
    }
    if (CastState(Control(0x28c))) {
        reinterpret_cast<CUnkToggled*>(CastState(Control(0x28c)))->Unk0x8c(true);
    }
}

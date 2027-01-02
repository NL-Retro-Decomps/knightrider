// The handlers of the buttons of menu forms. The names are ours. A STUB is not written yet.

#include "button_form.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_array.h"
#include "davi_language.h"
#include "int_property.h"
#include "davi_string.h"

#pragma auto_inline(off)

class CUnk0x0051e0a0;
extern CUnk0x0051e0a0 g_unk0x0065a898;
extern CUnk0x0051e0a0 g_unk0x0065a8a0;
extern CUnk0x0051e0a0 g_unk0x0065a9a0;
extern CUnk0x0051e0a0 g_unk0x0065a9e0;
extern CUnk0x0051e0a0 g_unk0x0065aa20;

class CUnk0x0051e0a0;
extern CUnk0x0051e0a0 g_unk0x0065aa78;

// A control that may hold a picked number.
struct CUnkPicker {
    char m_unk0x00[0x94];
    bool m_picked; // 0x94
    int m_value;   // 0x98
};

class CUnkHeldList;

bool Unk0x0051dc10(CUnkHeldList* p_list); // leaf_methods_three.cpp

// An object with controls of its own.
struct CUnkControlHolder {
    CUnkControl* Control(int p_offset) { return *reinterpret_cast<CUnkControl**>(reinterpret_cast<char*>(this) + p_offset); }
};

// A list with the chosen row and the number of rows.
struct CUnkListControl {
    char m_unk0x00[0x408];
    CUnkIntProperty m_position; // 0x408
    char m_unk0x440[0x478 - 0x440];
    CUnkIntProperty m_count; // 0x478
};

inline void Select(CUnkListControl* p_list, int p_row)
{
    if (p_row >= 0 && p_row < p_list->m_count.m_shown) {
        p_list->m_position.Set(p_row);
    }
}

int Unk0x00484500();

extern const float g_unk0x00613b5c;

class CUnkStringValue {
public:
    void Unk0x0043b5f0(DaviString p_value); // form_controls_texts.cpp
};

// A value on its way, with its start.
struct CUnkFade {
    void Set(float p_value)
    {
        m_value = p_value;
        m_from = g_unk0x00613b5c;
        m_speed = 1.0f;
        m_running = true;
    }

    float m_value;
    float m_from;
    float m_speed;
    bool m_running;
};

// The table of the form, as far as the slots that are called here and have no name in its class.
struct CUnkHandlerSlots {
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
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void Unk0xa8();
    virtual void V2b();
    virtual void V2c();
    virtual void V2d();
    virtual void V2e();
    virtual void V2f();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V3a();
    virtual void V3b();
    virtual void V3c();
    virtual void V3d();
    virtual void V3e();
    virtual void V3f();
    virtual void Unk0x100();
    virtual void Unk0x104();
    virtual void Unk0x108();
    virtual float Unk0x10c();
    virtual int Unk0x110();
    virtual DaviString Unk0x114(int p_index);
};

struct CUnkRangeOwner {
    char m_unk0x00[0x174];
    int m_low;  // 0x174
    int m_high; // 0x178
};

// A control with a number between nought and a largest one.
struct CUnkRange {
    char m_unk0x00[0x404];
    int m_max; // 0x404
    char m_unk0x408[0x43c - 0x408];
    int m_value; // 0x43c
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

// FUNCTION: KNIGHTRIDER 0x0041b390
void CUnkButtonForm::On0x0041b390(void* p_sender)
{
    reinterpret_cast<CUnkToggled*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a898), Control(0x2a0)))->Unk0x8c(true);
    reinterpret_cast<CUnkToggled*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a898), Control(0x2b4)))->Unk0x8c(true);
    reinterpret_cast<CUnkToggled*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), Control(0x2c8)))->Unk0x8c(true);
    reinterpret_cast<CUnkToggled*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a898), Control(0x2a0)))->Unk0x94(true);
    Int(0x300) = 0;
    Int(0x2fc) = 0;
}

// FUNCTION: KNIGHTRIDER 0x0041b4d0
void CUnkButtonForm::On0x0041b4d0(void* p_sender)
{
    if (Pointer(0x308)) {
        reinterpret_cast<CUnkFormSound*>(Pointer(0x308))->Unk0x004d36b0();
        reinterpret_cast<CUnkFormSound*>(Pointer(0x308))->Unk0x004d3680(0);
    }
}

// FUNCTION: KNIGHTRIDER 0x0041b500
void CUnkButtonForm::On0x0041b500(void* p_sender)
{
    CUnkFormSound* sound = reinterpret_cast<CUnkFormSound*>(Pointer(0x304));
    if (sound) {
        sound->Unk0x004d3680(0);
    }
    Int(0x300) = 1;
    Unk0x8c(0);
}

// FUNCTION: KNIGHTRIDER 0x0041b530
void CUnkButtonForm::On0x0041b530(void* p_sender)
{
    CUnkFormSound* sound = reinterpret_cast<CUnkFormSound*>(Pointer(0x304));
    if (sound) {
        sound->Unk0x004d3680(0);
    }
    Int(0x300) = 2;
    Unk0x8c(0);
}

// FUNCTION: KNIGHTRIDER 0x0041b560
void CUnkButtonForm::On0x0041b560(void* p_sender)
{
    Int(0x2fc) = Int(0x300);
}

extern CUnk0x004ddfc0* g_unk0x0065b624; // small_calls.cpp: the text table

static inline CUnk0x004ddfc0* LanguageTexts()
{
    if (!g_unk0x0065b624) {
        g_unk0x0065b624 = new CUnk0x004ddfc0;
    }
    return g_unk0x0065b624;
}

extern const char* g_unk0x00631d74; // "Logo.nif"
extern const char* g_unk0x00631d78; // "FRLogo.nif"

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

static inline const DaviString& TextOf(CUnk0x00530cd0* p_number)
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

// Does not match yet: the original inlines the control casts and calls IsKindOf in the first six.
// FUNCTION: KNIGHTRIDER 0x0041b9c0
void CUnkButtonForm::On0x0041b9c0(void* p_sender)
{
    CUnkShownSetup* setup = reinterpret_cast<CUnkShownSetup*>(Pointer(0x360));
    CUnkShownMissionRow* row =
        static_cast<CUnkShownMissionRow*>(setup->m_missions->Row(setup->m_mission));
    DaviString heading("Zwei bier");
    CUnk0x00530cd0* nameNumber = row->m_unk0x48;
    DaviString name(LanguageTexts()->Unk0x004de250(nameNumber->Unk0x00530cd0()));
    CUnk0x00530cd0* thirdNumber = row->m_unk0x54;
    DaviString third(LanguageTexts()->Unk0x004de250(thirdNumber->Unk0x00530cd0()));
    CUnk0x00530cd0* secondNumber = row->m_unk0x4c;
    DaviString second(LanguageTexts()->Unk0x004de250(secondNumber->Unk0x00530cd0()));
    reinterpret_cast<CUnkTextHolder*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), Control(0x2b4)))->m_text.Unk0x0043b5f0(name);
    reinterpret_cast<CUnkTextHolder*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), Control(0x2c8)))->m_text.Unk0x0043b5f0(third);
    reinterpret_cast<CUnkTextHolder*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), Control(0x2dc)))->m_text.Unk0x0043b5f0(second);
    CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), Control(0x2b4))->Unk0x0049b0e0();
    CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), Control(0x2c8))->Unk0x0049b0e0();
    CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), Control(0x2dc))->Unk0x0049b0e0();
    switch (reinterpret_cast<CUnkShownSetup*>(Pointer(0x360))->m_language) {
    case 0:
    case 1:
    case 3:
        Unk0x00540610(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9a0), Control(0x28c)), DaviString(g_unk0x00631d74));
        break;
    case 2:
        Unk0x00540610(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9a0), Control(0x28c)), DaviString(g_unk0x00631d78));
        break;
    }
    if (CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9a0), Control(0x28c))) {
        reinterpret_cast<CUnkToggled*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9a0), Control(0x28c)))->Unk0x8c(true);
    }
}

// FUNCTION: KNIGHTRIDER 0x0041bdd0
void CUnkButtonForm::On0x0041bdd0(void* p_sender)
{
    reinterpret_cast<CUnkToggled*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), Control(0x2c8)))->Unk0x8c(true);
    reinterpret_cast<CUnkToggled*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), Control(0x2b4)))->Unk0x8c(true);
    reinterpret_cast<CUnkToggled*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), Control(0x2dc)))->Unk0x8c(true);
    reinterpret_cast<CUnkToggled*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa78), Control(0x318)))->Unk0x8c(true);
}

// FUNCTION: KNIGHTRIDER 0x0041bf00
void CUnkButtonForm::On0x0041bf00(void* p_sender)
{
    if (CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9a0), Control(0x28c))) {
        CUnkPicker* picker = reinterpret_cast<CUnkPicker*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9a0), Control(0x28c)));
        Unk0x0051dc10(reinterpret_cast<CUnkHeldList*>(picker->m_picked ? picker->m_value : 0));
    }
}

// GLOBAL: KNIGHTRIDER 0x006453e8
const char* g_unk0x006453e8 = "Logo.nif";

// GLOBAL: KNIGHTRIDER 0x006453ec
const char* g_unk0x006453ec = "FRLogo.nif";

// FUNCTION: KNIGHTRIDER 0x00540660
void CUnkButtonForm::On0x00540660(void* p_sender)
{
    switch (*reinterpret_cast<int*>(Pointer(0x2cc) + 0xc8)) {
    case 0:
    case 1:
    case 3: {
        Unk0x00540610(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9a0), Control(0x298)), g_unk0x006453e8);
        break;
    }
    case 2: {
        Unk0x00540610(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9a0), Control(0x298)), g_unk0x006453ec);
        break;
    }
    }
    Unk0x00540980(2);
    Unk0x00540980(1);
}

// FUNCTION: KNIGHTRIDER 0x00540770
void CUnkButtonForm::On0x00540770(void* p_sender)
{
    if (CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9a0), Control(0x298))) {
        CUnkPicker* picker = reinterpret_cast<CUnkPicker*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9a0), Control(0x298)));
        Unk0x0051dc10(reinterpret_cast<CUnkHeldList*>(picker->m_picked ? picker->m_value : 0));
    }
}

// A counted pointer to one row of a list of properties.
class CUnkRowProperty : public CDaviRC {
public:
    CUnk0x00530cd0* m_number; // 0x08
};

class CUnkPropertyRef1 : public CDaviRCPtr<CUnkRowProperty> {
public:
    CUnkRowProperty* Property() const { return Get(); }
};

class CUnk0x0043fc60 {
public:
    CUnkPropertyRef1 Unk0x0043fc60(int p_index); // form_player_list.cpp
};

class CUnk0x0043fcc0 {
public:
    void* Unk0x0043fcc0(); // trivial_methods.cpp
};

class CUnkPlayerSlot {
public:
    int Unk0x00530a30(); // form_button_texts.cpp
};

class CUnk0x00530ce0 {
public:
    CUnkPlayerSlot* Unk0x00530ce0(); // form_button_texts.cpp
};

class CDaviGameObject;

class CFormDebriefMission {
public:
    CDaviGameObject* Unk0x005410b0(int p_row); // form_row_controls.cpp
    bool Unk0x0053e340();                  // form_windows.cpp
};

#define MISSION_LIST \
    reinterpret_cast<CUnkListControl*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa20), Control(0x4a0)))

// Select, with the position set by a call.
static inline void SelectDirect(CUnkListControl* p_list, int p_row)
{
    if (p_row >= 0 && p_row < p_list->m_count.m_shown) {
        p_list->m_position.Unk0x004a6ff0(p_row);
    }
}

// FUNCTION: KNIGHTRIDER 0x00541570
void CUnkButtonForm::On0x00541570(void* p_sender)
{
    Pointer(0x34)[0x8c] = 1;
    int selected;
    switch (*reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0x28c)) {
    case 0: {
        int wanted = reinterpret_cast<CUnk0x00530ce0*>(Pointer(0x2c4) + 0x1b0)->Unk0x00530ce0()->Unk0x00530a30();
        selected = -1;
        for (unsigned int i = 0;
             i < static_cast<unsigned int*>(
                     (*reinterpret_cast<CUnk0x0043fcc0**>(Pointer(0x2c4) + 0x20))->Unk0x0043fcc0())[1];
             i++) {
            CUnkRowProperty* row =
                (*reinterpret_cast<CUnk0x0043fc60**>(Pointer(0x2c4) + 0x20))->Unk0x0043fc60(i).Property();
            if (wanted == row->m_number->Unk0x00530cd0()) {
                selected = i;
            }
        }
        break;
    }
    case 1:
        selected = *reinterpret_cast<int*>(Pointer(0x2c4) + 0xb8);
        break;
    }
    for (int row = 0; row < MISSION_LIST->m_count.m_shown; row++) {
        reinterpret_cast<CUnkToggled*>(reinterpret_cast<CFormDebriefMission*>(this)->Unk0x005410b0(row))
            ->Unk0x8c(row <= selected);
    }
    SelectDirect(MISSION_LIST, selected);
    reinterpret_cast<CUnkToggled*>(MISSION_LIST)->Unk0x94(true);
    Unk0xfc();
    Pointer(0x34)[0x8c] = 0;
    if (!reinterpret_cast<CUnkFormSlider*>(Pointer(0x2c8))->Unk0x0053ba40(13)) {
        reinterpret_cast<CUnkFormSlider*>(Pointer(0x2c8))->Unk0x0053b9e0();
        reinterpret_cast<CUnkFormSlider*>(Pointer(0x2c8))->Unk0x0053ba00(13);
    }
    if (Unk0x0053e660()) {
        CUnkButtonForm* page = Unk0x0053e660();
        page->Unk0x00540820(2);
    }
}

// FUNCTION: KNIGHTRIDER 0x00541780
void CUnkButtonForm::On0x00541780(void* p_sender)
{
    Int(0x284) = 2;
}

// FUNCTION: KNIGHTRIDER 0x00542360
void CUnkButtonForm::On0x00542360(void* p_sender)
{
    Unk0xac();
    Int(0x284) = 3;
    if (Unk0x0053e660()) {
        CUnkButtonForm* next = Unk0x0053e660();
        next->Unk0x00540820(1);
    }
}

// FUNCTION: KNIGHTRIDER 0x005423a0
void CUnkButtonForm::On0x005423a0(void* p_sender)
{
    if (Unk0x0053e660()) {
        CUnkButtonForm* next = Unk0x0053e660();
        next->Unk0x00540980(1);
    }
    Unk0x0053e730(0, 0);
    Unk0x0053e730(1, 0);
    Unk0x0053e730(2, 0);
}

// FUNCTION: KNIGHTRIDER 0x005423f0
void CUnkButtonForm::On0x005423f0(void* p_sender)
{
    int value = 0;
    reinterpret_cast<CUnkFormSetting*>(Pointer(0x2c4) + 0xa8)->Unk0x00531740(&value);
    Unk0xb8();
}

// FUNCTION: KNIGHTRIDER 0x00542430
void CUnkButtonForm::On0x00542430(void* p_sender)
{
    int value = 1;
    reinterpret_cast<CUnkFormSetting*>(Pointer(0x2c4) + 0xa8)->Unk0x00531740(&value);
    Unk0xb8();
}

// FUNCTION: KNIGHTRIDER 0x00542470
void CUnkButtonForm::On0x00542470(void* p_sender)
{
    int value = 2;
    reinterpret_cast<CUnkFormSetting*>(Pointer(0x2c4) + 0xa8)->Unk0x00531740(&value);
    Unk0xb8();
}

// FUNCTION: KNIGHTRIDER 0x00544740
void CUnkButtonForm::On0x00544740(void* p_sender)
{
    Unk0xac();
    if (!reinterpret_cast<CUnkFormSlider*>(Pointer(0x2c8))->Unk0x0053ba40(13)) {
        reinterpret_cast<CUnkFormSlider*>(Pointer(0x2c8))->Unk0x0053b9e0();
        reinterpret_cast<CUnkFormSlider*>(Pointer(0x2c8))->Unk0x0053ba00(13);
    }
    if (Unk0x0053e660()) {
        CUnkButtonForm* page0 = Unk0x0053e660();
        page0->Unk0x00540820(2);
        CUnkButtonForm* page1 = Unk0x0053e660();
        page1->Unk0x00540820(1);
    }
    CUnkRangeOwner* range = reinterpret_cast<CUnkRangeOwner*>(Pointer(0x2c4));
    int high = range->m_high;
    reinterpret_cast<CUnkFormSlider*>(Pointer(0x2c8))->Unk0x0053baa0(static_cast<float>(range->m_low));
    reinterpret_cast<CUnkFormSlider*>(Pointer(0x2c8))->Unk0x0053baf0(static_cast<float>(high));
}

// FUNCTION: KNIGHTRIDER 0x005447e0
void CUnkButtonForm::On0x005447e0(void* p_sender)
{
    Int(0x284) = 0;
    Unk0x0053e5c0(1);
}

// FUNCTION: KNIGHTRIDER 0x00544800
void CUnkButtonForm::On0x00544800(void* p_sender)
{
    int value = 0;
    reinterpret_cast<CUnkFormSetting*>(Pointer(0x2c4) + 0xa8)->Unk0x00532050(&value);
    Int(0x284) = 5;
    Unk0x8c(0);
}

// FUNCTION: KNIGHTRIDER 0x00544840
void CUnkButtonForm::On0x00544840(void* p_sender)
{
    int value = 1;
    reinterpret_cast<CUnkFormSetting*>(Pointer(0x2c4) + 0xa8)->Unk0x00532050(&value);
    Int(0x284) = 6;
    Unk0x8c(0);
}

// FUNCTION: KNIGHTRIDER 0x00544880
void CUnkButtonForm::On0x00544880(void* p_sender)
{
    int value = 2;
    reinterpret_cast<CUnkFormSetting*>(Pointer(0x2c4) + 0xa8)->Unk0x00532050(&value);
    Int(0x284) = 8;
    Unk0x8c(0);
}

// FUNCTION: KNIGHTRIDER 0x005448c0
void CUnkButtonForm::On0x005448c0(void* p_sender)
{
    int value = 3;
    reinterpret_cast<CUnkFormSetting*>(Pointer(0x2c4) + 0xa8)->Unk0x00532050(&value);
    Int(0x284) = 7;
    Unk0x8c(0);
}

// FUNCTION: KNIGHTRIDER 0x00544ce0
void CUnkButtonForm::On0x00544ce0(void* p_sender)
{
    Unk0x100();
    Unk0xfc();
    if (Unk0x0053e660()) {
        CUnkButtonForm* next = Unk0x0053e660();
        next->Unk0x00540820(2);
    }
}

// FUNCTION: KNIGHTRIDER 0x00544d20
void CUnkButtonForm::On0x00544d20(void* p_sender)
{
    Int(0x284) = 4;
}

// FUNCTION: KNIGHTRIDER 0x00544d30
void CUnkButtonForm::On0x00544d30(void* p_sender)
{
    Unk0x0053e730(0, 0);
    Unk0x0053e730(1, 0);
    Unk0x0053e730(2, 0);
}

// FUNCTION: KNIGHTRIDER 0x00545910
void CUnkButtonForm::On0x00545910(void* p_sender)
{
    CUnkListControl* list = reinterpret_cast<CUnkListControl*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa20), Control(0x43c)));
    if (list->m_count.m_shown > 0) {
        list->m_position.Unk0x004a6ff0(0);
    }
    CUnkHandlerSlots* slots = reinterpret_cast<CUnkHandlerSlots*>(this);
    Unk0x0053e570(Unk0x00545da0(0), slots->Unk0x114(0));
    slots->Unk0x104();
    Unk0xfc();
    slots->Unk0x108();
    CUnkFade* fade = reinterpret_cast<CUnkFade*>(reinterpret_cast<char*>(this) + 0x45c);
    if (slots->Unk0x10c() < 0.0f) {
        fade->Set(g_unk0x00613b5c);
    }
    else {
        fade->Set(slots->Unk0x10c());
    }
    Pointer(0x34)[0x8c] = 0;
    reinterpret_cast<CUnkToggled*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa20), Control(0x43c)))->Unk0x88(false);
    if (Unk0x0053e660()) {
        CUnkButtonForm* page = Unk0x0053e660();
        page->Unk0x00540820(2);
    }
}

// FUNCTION: KNIGHTRIDER 0x00545a80
void CUnkButtonForm::On0x00545a80(void* p_sender)
{
    Int(0x284) = 4;
    CUnkToggled* list = reinterpret_cast<CUnkToggled*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa20), Control(0x43c)));
    list->Unk0x8c(reinterpret_cast<CUnkHandlerSlots*>(this)->Unk0x110() > 0);
}

// FUNCTION: KNIGHTRIDER 0x00545af0
void CUnkButtonForm::On0x00545af0(void* p_sender)
{
    reinterpret_cast<CUnkHandlerSlots*>(this)->Unk0x100();
    reinterpret_cast<CUnkToggled*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa20), Control(0x43c)))->Unk0x8c(false);
    Unk0x0053e730(0, false);
    Unk0x0053e730(1, false);
    Unk0x0053e730(2, false);
}

// FUNCTION: KNIGHTRIDER 0x00545b70
void CUnkButtonForm::On0x00545b70(void* p_sender)
{
    int current = reinterpret_cast<CUnkListControl*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa20), Control(0x43c)))->m_position.m_shown;
    Unk0x0053e570(Unk0x00545da0(current), reinterpret_cast<CUnkHandlerSlots*>(this)->Unk0x114(current));
}

// FUNCTION: KNIGHTRIDER 0x00545bf0
void CUnkButtonForm::On0x00545bf0(void* p_sender)
{
    CUnkControl* control = Control(0x43c);
    if (control) {
        control->IsKindOf(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa20)); // the answer is not used
    }
    int chosen = reinterpret_cast<CUnkListControl*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa20), Control(0x43c)))->m_position.m_previous;
    if (chosen >= 0 && chosen < reinterpret_cast<CUnkHandlerSlots*>(this)->Unk0x110()) {
        Unk0x00545da0(chosen)->Unk0x0049bdf0();
    }
}

// FUNCTION: KNIGHTRIDER 0x00546f60
void CUnkButtonForm::On0x00546f60(void* p_sender)
{
    Pointer(0x34)[0x8c] = 1;
    Unk0xac();
    Pointer(0x34)[0x8c] = 0;
    if (Unk0x0053e660()) {
        CUnkButtonForm* page = Unk0x0053e660();
        page->Unk0x00540820(1);
    }
    reinterpret_cast<CUnkToggled*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a898), Control(0x2d4)))->Unk0x94(true);
}

// FUNCTION: KNIGHTRIDER 0x00546ff0
void CUnkButtonForm::On0x00546ff0(void* p_sender)
{
    Pointer(0x34)[0x8c] = 1;
    Pointer(0x34)[0x8c] = 0;
    Int(0x284) = 0xc;
}

// FUNCTION: KNIGHTRIDER 0x00547020
void CUnkButtonForm::On0x00547020(void* p_sender)
{
    reinterpret_cast<CUnkHandlerSlots*>(this)->Unk0xa8();
    if (Unk0x0053e660()) {
        CUnkButtonForm* page0 = Unk0x0053e660();
        page0->Unk0x00540980(1);
    }
    Unk0x0053e730(0, false);
    Unk0x0053e730(1, false);
    Unk0x0053e730(2, false);
}

// FUNCTION: KNIGHTRIDER 0x00547070
void CUnkButtonForm::On0x00547070(void* p_sender)
{
    Int(0x284) = 0x13;
    Unk0x8c(0);
}

// FUNCTION: KNIGHTRIDER 0x00547090
void CUnkButtonForm::On0x00547090(void* p_sender)
{
    Int(0x284) = 0x14;
    Unk0x8c(0);
}

// FUNCTION: KNIGHTRIDER 0x005470b0
void CUnkButtonForm::On0x005470b0(void* p_sender)
{
    Int(0x284) = 0x15;
    Unk0x8c(0);
}

// FUNCTION: KNIGHTRIDER 0x00548280
void CUnkButtonForm::On0x00548280(void* p_sender)
{
    Pointer(0x34)[0x8c] = 1;
    Unk0xac();
    Select(reinterpret_cast<CUnkListControl*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa20), Control(0x4a4))), *reinterpret_cast<int*>(Pointer(0x2c4) + 0xb8));
    reinterpret_cast<CUnkToggled*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa20), Control(0x4a4)))->Unk0x94(true);
    Unk0xfc();
    Pointer(0x34)[0x8c] = 0;
    if (Unk0x0053e660()) {
        CUnkButtonForm* page = Unk0x0053e660();
        page->Unk0x00540820(2);
    }
}

class CUnk0x0053bba0 {
public:
    void Unk0x0053bba0();
};

// What a float property of a control asks before it takes a value.
struct CUnkPropertyData {
    char m_unk0x00[0x8c];
    bool m_unk0x8c; // 0x8c
};

struct CUnkPropertyOwner {
    char m_unk0x00[0x34];
    CUnkPropertyData* m_data; // 0x34
};

class CUnkHistory {
public:
    void Unk0x00549a80(float p_value); // leaf_methods_two.cpp
};

// As in form_player_buttons.cpp: CUnkIntProperty with a float.
class CUnkFloatProperty {
public:
    virtual void V00(), V04(), V08(), V0c(), V10();
    virtual bool Accepts(float p_value);
    virtual void Changed(float p_value);
    virtual void Refused(float p_value);

    void Set(float p_value)
    {
        if (p_value != m_shown) {
            if (m_locked && !m_owner->m_data->m_unk0x8c) {
                Refused(p_value);
                Changed(p_value);
            }
            else {
                reinterpret_cast<CUnkHistory*>(this)->Unk0x00549a80(p_value);
                Changed(p_value);
            }
            m_shown = p_value;
        }
    }

    char m_unk0x04[0x08 - 0x04];
    CUnkPropertyOwner* m_owner; // 0x08
    char m_unk0x0c[0x10 - 0x0c];
    bool m_locked; // 0x10
    char m_unk0x11[0x34 - 0x11];
    float m_shown; // 0x34
};

struct CUnkScrolledList {
    char m_unk0x00[0x434];
    int m_unk0x434; // 0x434
    char m_unk0x438[0x43c - 0x438];
    int m_unk0x43c; // 0x43c
    char m_unk0x440[0x510 - 0x440];
    CUnkFloatProperty m_scroll; // 0x510
};

struct CUnkLockedRow {
    char m_unk0x00[4];
    bool m_unk0x04; // 0x04
    bool m_unk0x05; // 0x05
};

class CUnk0x00439c70 {
public:
    void* Unk0x00439c70(int p_index); // davi_list.h
};

class CUnk0x00532000 {
public:
    void Unk0x00532000(const int& p_value); // small_methods.cpp
};

#define SCROLLED_LIST \
    static_cast<CUnkScrolledList*>(static_cast<void*>( \
        CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa20), Control(0x4a4))))
#define ROW_AT(index) \
    static_cast<CUnkLockedRow*>( \
        reinterpret_cast<CUnk0x00439c70*>(Pointer(0x2c4) + 0x198)->Unk0x00439c70(index))

// The test of form_controls_texts.cpp, for a cast where the original keeps it as a call.
class CDaviGameObject {
public:
    bool IsKindOf(const CUnk0x0051e0a0* p_type) const;
};

inline CUnkControl* CastByCall(const CUnk0x0051e0a0* p_type, CUnkControl* p_control)
{
    return p_control ? (reinterpret_cast<CDaviGameObject*>(p_control)->IsKindOf(p_type) ? p_control : 0) : 0;
}

// FUNCTION: KNIGHTRIDER 0x005483b0
void CUnkButtonForm::On0x005483b0(void* p_sender)
{
    if (reinterpret_cast<bool*>(this)[0x176]) {
        int value = reinterpret_cast<CUnkScrolledList*>(CastByCall(&g_unk0x0065aa20, Control(0x4a4)))->m_unk0x43c;
        int second = SCROLLED_LIST->m_unk0x434;
        CUnkLockedRow* row = ROW_AT(value);
        CUnkLockedRow* other;
        if (!row->m_unk0x04 && row->m_unk0x05 && (other = ROW_AT(second), !other->m_unk0x04)
            && other->m_unk0x05) {
            SCROLLED_LIST->m_scroll.Set(0.0f);
        }
        else {
            CUnkScrolledList* list = SCROLLED_LIST;
            list->m_scroll.Set(*reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x2cc));
        }
        reinterpret_cast<CUnk0x00532000*>(Pointer(0x2c4) + 0xa8)->Unk0x00532000(value);
        Unk0xfc();
        reinterpret_cast<CUnk0x0053bba0*>(Pointer(0x2c8))->Unk0x0053bba0();
    }
}

// FUNCTION: KNIGHTRIDER 0x00549ab0
void CUnkButtonForm::On0x00549ab0()
{
    Unk0xfc();
}

// FUNCTION: KNIGHTRIDER 0x00549ac0
void CUnkButtonForm::On0x00549ac0()
{
    Unk0xbc();
}

// FUNCTION: KNIGHTRIDER 0x00549ad0
void CUnkButtonForm::On0x00549ad0()
{
    Unk0x100();
}

// FUNCTION: KNIGHTRIDER 0x00549ae0
void CUnkButtonForm::On0x00549ae0()
{
    Unk0x104();
}

// FUNCTION: KNIGHTRIDER 0x00549af0
void CUnkButtonForm::On0x00549af0()
{
    Unk0x108();
}

// FUNCTION: KNIGHTRIDER 0x00549b00
void CUnkButtonForm::On0x00549b00()
{
    Unk0xcc();
}

// FUNCTION: KNIGHTRIDER 0x00549b10
void CUnkButtonForm::On0x00549b10()
{
    Unk0x10c();
}

// FUNCTION: KNIGHTRIDER 0x00549b20
void CUnkButtonForm::On0x00549b20()
{
    Unk0xb8();
}

// FUNCTION: KNIGHTRIDER 0x0054a020
void CUnkButtonForm::On0x0054a020(void* p_sender)
{
    if (Unk0x0053e660()) {
        CUnkButtonForm* page0 = Unk0x0053e660();
        page0->Unk0x00540980(2);
        CUnkButtonForm* page1 = Unk0x0053e660();
        page1->Unk0x00540980(1);
    }
    CUnkRangeOwner* range = reinterpret_cast<CUnkRangeOwner*>(Pointer(0x2c4));
    int high = range->m_high;
    reinterpret_cast<CUnkFormSlider*>(Pointer(0x2c8))->Unk0x0053baa0(static_cast<float>(range->m_low));
    reinterpret_cast<CUnkFormSlider*>(Pointer(0x2c8))->Unk0x0053baf0(static_cast<float>(high));
}

// FUNCTION: KNIGHTRIDER 0x0054a090
void CUnkButtonForm::On0x0054a090(void* p_sender)
{
    if (Unk0x0053e660()) {
        CUnkButtonForm* page0 = Unk0x0053e660();
        page0->Unk0x00540820(2);
    }
    Int(0x284) = 0;
    Unk0x0053e5c0(1);
    *reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x304) = true;
    Int(0x308) = 0;
}

// FUNCTION: KNIGHTRIDER 0x0054ae70
void CUnkButtonForm::On0x0054ae70(void* p_sender)
{
    Pointer(0x34)[0x8c] = 1;
    Unk0xac();
    Pointer(0x34)[0x8c] = 0;
    if (Unk0x0053e660()) {
        CUnkButtonForm* page = Unk0x0053e660();
        page->Unk0x00540820(1);
    }
    reinterpret_cast<CUnkToggled*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa78), Control(0x2d4)))->Unk0x94(true);
}

// FUNCTION: KNIGHTRIDER 0x0054af00
void CUnkButtonForm::On0x0054af00(void* p_sender)
{
    CUnkFormSlider* slider = reinterpret_cast<CUnkFormSlider*>(Pointer(0x2c8));
    slider->Unk0x0053baa0(static_cast<float>(Unk0x0054b730()));
    reinterpret_cast<CUnkFormSlider*>(Pointer(0x2c8))->Unk0x0053bbb0();
}

// FUNCTION: KNIGHTRIDER 0x0054af40
void CUnkButtonForm::On0x0054af40(void* p_sender)
{
    CUnkFormSlider* slider = reinterpret_cast<CUnkFormSlider*>(Pointer(0x2c8));
    slider->Unk0x0053baf0(static_cast<float>(Unk0x0054b8d0()));
    reinterpret_cast<CUnkFormSlider*>(Pointer(0x2c8))->Unk0x0053bbb0();
}

// FUNCTION: KNIGHTRIDER 0x0054bda0
void CUnkButtonForm::On0x0054bda0()
{
    Unk0xc8();
}

// FUNCTION: KNIGHTRIDER 0x0054c730
void CUnkButtonForm::On0x0054c730(void* p_sender)
{
    if (Unk0x0053e660()) {
        CUnkButtonForm* page = Unk0x0053e660();
        page->Unk0x00540820(1);
    }
    int count = *reinterpret_cast<int*>(Unk0x00484500() + 0x384);
    reinterpret_cast<CUnkListControl*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa20), Control(0x34c)))->m_count.Unk0x004a6ff0(count);
    CUnkListControl* list = reinterpret_cast<CUnkListControl*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa20), Control(0x34c)));
    if (list->m_count.m_shown > 0) {
        list->m_position.Set(0);
    }
    On0x0054cbc0(0);
    Pointer(0x34)[0x8c] = 1;
    Unk0xac();
    Pointer(0x34)[0x8c] = 0;
}

// FUNCTION: KNIGHTRIDER 0x0054c870
void CUnkButtonForm::On0x0054c870(void* p_sender)
{
    Int(0x284) = 0xc;
    reinterpret_cast<CUnkToggled*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa20), Control(0x324)))->Unk0x94(true);
}

// FUNCTION: KNIGHTRIDER 0x0054c8d0
void CUnkButtonForm::On0x0054c8d0(void* p_sender)
{
    reinterpret_cast<CUnkHandlerSlots*>(this)->Unk0xa8();
    *reinterpret_cast<int*>(Pointer(0x2c4) + 0x80) = 2;
    if (Unk0x0053e660()) {
        CUnkButtonForm* page0 = Unk0x0053e660();
        page0->Unk0x00540980(1);
    }
    Unk0x0053e730(0, false);
    Unk0x0053e730(1, false);
    Unk0x0053e730(2, false);
}

CDaviRCPtr<CDaviRC>* Unk0x004c9460(
    CDaviRCPtr<CDaviRC>* p_first,
    CDaviRCPtr<CDaviRC>* p_last,
    CDaviRCPtr<CDaviRC>* p_to); // leaf_methods_twelve.cpp

// The row of the calls, as DaviArray with everything put in place.
struct CUnkCallRow {
    void Add(const CDaviRCPtr<CDaviRC>& p_call)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CDaviRCPtr<CDaviRC>* items = (CDaviRCPtr<CDaviRC>*) operator new(capacity * 4);
            Unk0x004c9460(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CDaviRCPtr<CDaviRC>(p_call);
        m_count++;
    }

    CDaviRCPtr<CDaviRC>* m_items;
    int m_count;
    int m_capacity;
};

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x0049dc30
CDaviMenuEvent::CDaviMenuEvent(CUnkButtonForm* p_form, ButtonHandler p_handler)
    : m_handler(p_handler), m_form(p_form)
{
}

// FUNCTION: KNIGHTRIDER 0x0049dd20
void CUnkCallList::Add(CDaviMenuEvent* p_call)
{
    CDaviRCPtr<CDaviRC> call(reinterpret_cast<CDaviRC*>(p_call));
    reinterpret_cast<CUnkCallRow*>(this)->Add(call);
}

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4; // car_settings.cpp

class CUnkBankUser {
public:
    bool Unk0x004d3700(); // leaf_methods_lookups.cpp
};

// The sound as far as the call below shows it.
class CUnkStartedSound {
public:
    virtual void V00(), V04(), V08(), V0c(), V10(), V14();
    virtual void V18();
};

// FUNCTION: KNIGHTRIDER 0x004d36b0
void CUnkFormSound::Unk0x004d36b0()
{
    if (reinterpret_cast<bool*>(g_unk0x0065b5f4)[0x38] && reinterpret_cast<CUnkBankUser*>(this)->Unk0x004d3700()) {
        reinterpret_cast<CUnkStartedSound*>(this)->V18();
    }
}

// FUNCTION: KNIGHTRIDER 0x00531740
void CUnkFormSetting::Unk0x00531740(const int* p_value)
{
    if (*p_value != *(int*)((char*)this + 0xc)) {
        *(int*)((char*)this + 0xc) = *p_value;
    }
}

// FUNCTION: KNIGHTRIDER 0x00532050
void CUnkFormSetting::Unk0x00532050(const int* p_value)
{
    if (*p_value != *(int*)((char*)this + 0x18)) {
        *(int*)((char*)this + 0x18) = *p_value;
    }
}

class CUnkCallee0x0053b9a0 {
public:
    bool Unk0x0053b9a0(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0053bbb0
void CUnkFormSlider::Unk0x0053bbb0()
{
    reinterpret_cast<CUnkCallee0x0053b9a0*>(this)->Unk0x0053b9a0(9);
}

// FUNCTION: KNIGHTRIDER 0x0053e730
void CUnkButtonForm::Unk0x0053e730(int p_unk1, bool p_unk2)
{
    switch (p_unk1) {
    case 2:
        reinterpret_cast<CUnkToggled*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), reinterpret_cast<CUnkControlHolder*>(Pointer(0x2ac))->Control(0x2ac)))->Unk0x8c(p_unk2);
        break;
    case 1:
        reinterpret_cast<CUnkToggled*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), reinterpret_cast<CUnkControlHolder*>(Pointer(0x2ac))->Control(0x2c0)))->Unk0x8c(p_unk2);
        break;
    case 0:
        reinterpret_cast<CUnkToggled*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), reinterpret_cast<CUnkControlHolder*>(Pointer(0x2ac))->Control(0x2d4)))->Unk0x8c(p_unk2);
        break;
    }
}

// FUNCTION: KNIGHTRIDER 0x00540820
void CUnkButtonForm::Unk0x00540820(int p_unk)
{
    switch (p_unk) {
    case 2:
        if (CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9a0), Control(0x298))) {
            reinterpret_cast<CUnkToggled*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9a0), Control(0x298)))->Unk0x8c(true);
        }
        break;
    case 1:
        if (CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a8a0), Control(0x2ac))) {
            reinterpret_cast<CUnkToggled*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a8a0), Control(0x2ac)))->Unk0x8c(true);
        }
        break;
    }
}

// FUNCTION: KNIGHTRIDER 0x00540980
void CUnkButtonForm::Unk0x00540980(int p_unk)
{
    switch (p_unk) {
    case 2:
        if (CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9a0), Control(0x298))) {
            reinterpret_cast<CUnkToggled*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9a0), Control(0x298)))->Unk0x8c(false);
        }
        break;
    case 1:
        if (CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a8a0), Control(0x2ac))) {
            reinterpret_cast<CUnkToggled*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a8a0), Control(0x2ac)))->Unk0x8c(false);
        }
        break;
    }
}

// FUNCTION: KNIGHTRIDER 0x0054b730
int CUnkButtonForm::Unk0x0054b730()
{
    int value = reinterpret_cast<CUnkRange*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa78), Control(0x2d4)))->m_value;
    CUnkRange* range = reinterpret_cast<CUnkRange*>(
        CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa78), Control(0x2d4)));
    return static_cast<int>(static_cast<float>(value) / range->m_max * 100.0f);
}

// FUNCTION: KNIGHTRIDER 0x0054b8d0
int CUnkButtonForm::Unk0x0054b8d0()
{
    int value = reinterpret_cast<CUnkRange*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa78), Control(0x2e8)))->m_value;
    CUnkRange* range = reinterpret_cast<CUnkRange*>(
        CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa78), Control(0x2e8)));
    return static_cast<int>(static_cast<float>(value) / range->m_max * 100.0f);
}

// FUNCTION: KNIGHTRIDER 0x00543b40
void CUnkButtonForm::On0x00543b40(void* p_sender)
{
    Int(0x284) = 2;
    if (Unk0x0053e660()) {
        CUnkButtonForm* page0 = Unk0x0053e660();
        page0->Unk0x00540820(2);
    }
}

// FUNCTION: KNIGHTRIDER 0x00543b70
void CUnkButtonForm::On0x00543b70(void* p_sender)
{
    Pointer(0x34)[0x8c] = 1;
    reinterpret_cast<CUnkToggled*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa20), Control(0x4b4)))->Unk0x94(true);
    CUnkListControl* list = reinterpret_cast<CUnkListControl*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa20), Control(0x4b4)));
    if (list->m_count.m_shown > 18) {
        list->m_position.SetHere(18);
    }
    Unk0xfc();
    Pointer(0x34)[0x8c] = 0;
}

// FUNCTION: KNIGHTRIDER 0x00543c80
void CUnkButtonForm::On0x00543c80(void* p_unk)
{
    Unk0xfc();
    reinterpret_cast<CUnk0x0053bba0*>(*(void**)((char*)this + 0x2c8))->Unk0x0053bba0();
}

class CLeaf0x005499e0 {
public:
    void Unk0x005499e0();
};

// FUNCTION: KNIGHTRIDER 0x005499c0
void CUnkButtonForm::On0x005499c0(void* p_unk)
{
    reinterpret_cast<CLeaf0x005499e0*>(this)->Unk0x005499e0();
    *(int*)((char*)this + 0x2ac) = 1;
}

#pragma auto_inline(off)

// The object that was placed; it counts its pointers but stores no -1 before it goes.
class CDaviGameState {
public:
    virtual ~CDaviGameState();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkSceneNode : public CDaviRC {
public:
    void Unk0x0056af70(float p_time, bool p_unk); // phantom_follow.cpp
};

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b1f0(); // leaf_methods_three.cpp
    void Unk0x0056b5b0();
};

bool Unk0x0048deb0(CDaviRCPtr<CUnkSceneNode> p_scene, CDaviGameState* p_node); // start_position.cpp

class CLeaf0x00423470 {
public:
    int Unk0x00423470(); // leaf_getters_50.cpp
};

// A form item that shows a node in the scene.
struct CUnkShownItem {
    CUnkSceneNode* Shape() const { return m_hasShape ? m_shape : 0; }

    char m_unk0x00[0x94];
    bool m_hasShape;       // 0x94
    CUnkSceneNode* m_shape; // 0x98
    char m_unk0x9c[0x254 - 0x9c];
    CDaviGameState* m_placed; // 0x254
};

// FUNCTION: KNIGHTRIDER 0x0049bdf0
void CUnkFormItem::Unk0x0049bdf0()
{
    CUnkShownItem* item = reinterpret_cast<CUnkShownItem*>(this);
    if (item->m_placed) {
        Unk0x0048deb0(CDaviRCPtr<CUnkSceneNode>(reinterpret_cast<CUnkSceneNode*>(
                          reinterpret_cast<CLeaf0x00423470*>(this)->Unk0x00423470())),
                      item->m_placed);
        if (item->m_placed) {
            item->m_placed->Release();
        }
        item->m_placed = 0;
    }
    item->Shape()->Unk0x0056af70(0.0f, true);
    reinterpret_cast<CUnkSceneNodeTimer*>(item->Shape())->Unk0x0056b1f0();
    reinterpret_cast<CUnkSceneNodeTimer*>(item->Shape())->Unk0x0056b5b0();
}

class CUnkSwitchedItem {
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
    virtual void Unk0x8c(bool p_on);

    void Unk0x0049bde0();

    char m_unk0x04[0x94 - 0x04];
    bool m_named; // 0x94
    char m_unk0x95[3];
    int m_name; // 0x98
    char m_unk0x9c[0x21c - 0x9c];
    CUnkStringValue m_text; // 0x21c
};

// FUNCTION: KNIGHTRIDER 0x0053e570
void CUnkButtonForm::Unk0x0053e570(CUnkFormItem* p_item, const DaviString& p_text)
{
    CUnkSwitchedItem* item = reinterpret_cast<CUnkSwitchedItem*>(p_item);
    item->Unk0x8c(false);
    item->m_text.Unk0x0043b5f0(p_text);
    item->Unk0x0049bde0();
    item->Unk0x8c(true);
}

// FUNCTION: KNIGHTRIDER 0x004a6ff0
void CUnkIntProperty::Unk0x004a6ff0(int p_value)
{
    SetHere(p_value);
}

class CDaviIniFile {
public:
    int SectionCount() const; // ini_file.cpp
};

// Chooses the row of the list that the section count of the page gives.
// FUNCTION: KNIGHTRIDER 0x00548c90
void CUnkButtonForm::On0x00548c90(void* p_sender)
{
    Pointer(0x34)[0x8c] = 1;
    Int(0x284) = 2;
    char* page = Pointer(0x2c4);
    CUnkListControl* list = reinterpret_cast<CUnkListControl*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa20), Control(0x324)));
    int count = reinterpret_cast<CDaviIniFile*>(page + 0x1b0)->SectionCount();
    if (count >= 0 && count < list->m_count.m_shown) {
        list->m_position.SetHere(count);
    }
    Pointer(0x34)[0x8c] = 0;
    if (Unk0x0053e660()) {
        CUnkButtonForm* shown = Unk0x0053e660();
        shown->Unk0x00540820(2);
    }
}

class CUnkModelNode;
class CUnkModelLoader;
bool Unk0x0051daf0(CUnkModelNode* p_node, const DaviString& p_name, CUnkModelLoader* p_loader); // group_loads.cpp

// FUNCTION: KNIGHTRIDER 0x00540610
void CUnkButtonForm::Unk0x00540610(CUnkControl* p_control, const DaviString& p_name)
{
    CUnkSwitchedItem* item = reinterpret_cast<CUnkSwitchedItem*>(p_control);
    if (item) {
        item->Unk0x8c(false);
        Unk0x0051daf0(reinterpret_cast<CUnkModelNode*>(item->m_named ? item->m_name : 0), p_name, 0);
        item->Unk0x8c(true);
    }
}

#pragma auto_inline(on)

// Goes to the next row of the list, or on when there is none.
// FUNCTION: KNIGHTRIDER 0x005464a0
bool CUnkButtonForm::Unk0x005464a0()
{
    if (reinterpret_cast<bool*>(this)[0x176]) {
        (*reinterpret_cast<CUnkCallee0x0053b9a0**>(reinterpret_cast<char*>(this) + 0x2c8))->Unk0x0053b9a0(9);
    }
    int row = reinterpret_cast<CUnkListControl*>(
                  CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa20), Control(0x43c)))
                  ->m_position.m_shown;
    Int(0x46c) = row;
    int next = row + 1;
    if (next >= reinterpret_cast<CUnkHandlerSlots*>(this)->Unk0x110()) {
        return reinterpret_cast<CFormDebriefMission*>(this)->Unk0x0053e340();
    }
    CUnkListControl* list = reinterpret_cast<CUnkListControl*>(
        CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa20), Control(0x43c)));
    if (next >= 0 && next < list->m_count.m_shown) {
        list->m_position.SetHere(next);
    }
    reinterpret_cast<CUnkHandlerSlots*>(this)->Unk0x108();
    return false;
}

// What the options have, as far as the slider of the controls needs it.
struct CUnkSliderOptions {
    char m_unk0x00[0x194];
    int m_value; // 0x194
};

struct CUnkSliderControl {
    char m_unk0x00[0x404];
    int m_steps;                // 0x404
    CUnkIntProperty m_position; // 0x408
};

class CUnkControlsForm {
public:
    void Unk0x00551260(); // form_controls_texts.cpp
    void Unk0x00552030();

    char m_unk0x00[0x2c4];
    CUnkSliderOptions* m_options; // 0x2c4
    char m_unk0x2c8[0x2d4 - 0x2c8];
    CUnkControl* m_slider; // 0x2d4

    CUnkSliderControl* Slider() const
    {
        return reinterpret_cast<CUnkSliderControl*>(
            CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa78), m_slider));
    }
};

// Shows the options of the controls.
// FUNCTION: KNIGHTRIDER 0x00552030
void CUnkControlsForm::Unk0x00552030()
{
    Unk0x00551260();
    float part = m_options->m_value * 0.01f;
    int position = static_cast<int>(Slider()->m_steps * part + 0.5f);
    Slider()->m_position.SetHere(position);
}

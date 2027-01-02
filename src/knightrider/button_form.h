#ifndef BUTTON_FORM_H
#define BUTTON_FORM_H

// Menu forms that connect their buttons to their own methods. The names are ours.

// A pointer to a method takes two words here, as when a class can have more than one base.
#pragma pointers_to_members(full_generality, multiple_inheritance)

#include "davi_rc.h"

class CUnkButtonForm;
typedef void (CUnkButtonForm::*ButtonHandler)();

// The type record that NetImmerse keeps for a class: its name and the record of its base.
struct CUnkTypeRecord {
    const char* m_name;           // 0x00
    const CUnkTypeRecord* m_base; // 0x04
};

// A control of which a form asks the type.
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
    virtual const CUnkTypeRecord* GetType() const; // vtable+0x3c

    void Unk0x0049b0e0(); // form_controls_texts.cpp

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
};

inline CUnkControl* CastControl(const CUnkTypeRecord* p_type, CUnkControl* p_control)
{
    return p_control ? (p_control->IsKindOf(p_type) ? p_control : 0) : 0;
}

// What a control calls: a method of one object. The class name is the game's (from its RTTI).
// VTABLE: KNIGHTRIDER 0x0061225c
class CDaviMenuEvent : public CDaviRC {
public:
    CDaviMenuEvent(CUnkButtonForm* p_form, ButtonHandler p_handler);

private:
    ButtonHandler m_handler; // 0x08
    CUnkButtonForm* m_form;  // 0x10
    int m_unk0x14;
};

class CUnkCallList {
public:
    void Add(CDaviMenuEvent* p_call);
};

// Objects the handlers call.
class CUnkFormSound {
public:
    void Unk0x004d3680(bool p_unk);
    void Unk0x004d36b0();
};

class CUnkFormSetting {
public:
    void Unk0x00531740(const int* p_value);
    void Unk0x00532050(const int* p_value);
};

class CUnkFormSlider {
public:
    void Unk0x0053b9f0(float p_value);
    void Unk0x0053baa0(float p_value);
    void Unk0x0053baf0(float p_value);
    void Unk0x0053bbb0();
    bool Unk0x0053ba40(int p_unk);
    void Unk0x0053b9e0();
    bool Unk0x0053ba00(int p_unk);
};

class CUnkFormItem {
public:
    void Unk0x0049bdf0();
};

class DaviString;

class CUnkButtonForm {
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
    virtual void Unk0x8c(int p_unk); // vtable+0x8c
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V2a();
    virtual void Unk0xac();
    virtual void V2c();
    virtual void V2d();
    virtual void Unk0xb8();
    virtual void Unk0xbc();
    virtual void V30();
    virtual void V31();
    virtual void Unk0xc8();
    virtual void Unk0xcc();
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
    virtual void Unk0xfc();
    virtual void Unk0x100();
    virtual void Unk0x104();
    virtual void Unk0x108();
    virtual void Unk0x10c();

    void Unk0x0053e5c0(char p_unk);
    void Unk0x005439f0();
    void Unk0x00549980();
    void On0x00543b40(void* p_sender);
    void On0x00543b70(void* p_sender);
    void On0x00543c80(void* p_unk);;
    void On0x005499c0(void* p_unk);;
    CUnkButtonForm* Unk0x0053e660();
    void Unk0x0053e730(int p_unk1, bool p_unk2);
    void Unk0x00540820(int p_unk);
    void Unk0x00540610(CUnkControl* p_control, const DaviString& p_name);
    CUnkFormItem* Unk0x00545da0(int p_index);
    void Unk0x0053e570(CUnkFormItem* p_item, const DaviString& p_text);
    void Unk0x00540980(int p_unk);
    int Unk0x0054b730();
    int Unk0x0054b8d0();

    void On0x00548c90(void* p_sender);
    bool Unk0x005464a0();
    int& Int(int p_offset) { return *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + p_offset); }
    char* Pointer(int p_offset) { return *reinterpret_cast<char**>(reinterpret_cast<char*>(this) + p_offset); }

    CUnkCallList* CallList(int p_offset) { return reinterpret_cast<CUnkCallList*>(reinterpret_cast<char*>(this) + p_offset); }
    CUnkControl* Control(int p_offset) { return *reinterpret_cast<CUnkControl**>(reinterpret_cast<char*>(this) + p_offset); }

    void On0x0041b390(void* p_sender);
    void On0x0041b4d0(void* p_sender);
    void On0x0041b500(void* p_sender);
    void On0x0041b530(void* p_sender);
    void On0x0041b560(void* p_sender);
    void On0x0041b9c0(void* p_sender);
    void On0x0041bdd0(void* p_sender);
    void On0x0041bf00(void* p_sender);
    void On0x00540660(void* p_sender);
    void On0x00540770(void* p_sender);
    void On0x00541570(void* p_sender);
    void On0x00541780(void* p_sender);
    void On0x00542360(void* p_sender);
    void On0x005423a0(void* p_sender);
    void On0x005423f0(void* p_sender);
    void On0x00542430(void* p_sender);
    void On0x00542470(void* p_sender);
    void On0x00544740(void* p_sender);
    void On0x005447e0(void* p_sender);
    void On0x00544800(void* p_sender);
    void On0x00544840(void* p_sender);
    void On0x00544880(void* p_sender);
    void On0x005448c0(void* p_sender);
    void On0x00544ce0(void* p_sender);
    void On0x00544d20(void* p_sender);
    void On0x00544d30(void* p_sender);
    void On0x00545910(void* p_sender);
    void On0x00545a80(void* p_sender);
    void On0x00545af0(void* p_sender);
    void On0x00545b70(void* p_sender);
    void On0x00545bf0(void* p_sender);
    void On0x00546f60(void* p_sender);
    void On0x00546ff0(void* p_sender);
    void On0x00547020(void* p_sender);
    void On0x00547070(void* p_sender);
    void On0x00547090(void* p_sender);
    void On0x005470b0(void* p_sender);
    void On0x00548280(void* p_sender);
    void On0x005483b0(void* p_sender);
    void On0x00548e90(void* p_sender);
    void On0x00549ab0();
    void On0x00549ac0();
    void On0x00549ad0();
    void On0x00549ae0();
    void On0x00549af0();
    void On0x00549b00();
    void On0x00549b10();
    void On0x00549b20();
    void On0x0054a020(void* p_sender);
    void On0x0054a090(void* p_sender);
    void On0x0054ae70(void* p_sender);
    void On0x0054af00(void* p_sender);
    void On0x0054af40(void* p_sender);
    void On0x0054af80(void* p_sender);
    void On0x0054b0b0(void* p_sender);
    void On0x0054bda0();
    void On0x0054c730(void* p_sender);
    void On0x0054c870(void* p_sender);
    void On0x0054c8d0(void* p_sender);
    void On0x0054c930(void* p_sender);
    void On0x0054ca70(void* p_sender);
    void On0x0054cbc0(void* p_sender);
    void On0x0054ccf0(void* p_sender);
    void Unk0x0041b210();
    void Unk0x0041b920();
    void Unk0x0053eea0();
    void Unk0x0053f440();
    void Unk0x005405a0();
    void Unk0x005414c0();
    void Unk0x005421a0();
    void Unk0x00542970();
    void Unk0x00544340();
    void Unk0x00544c40();
    void Unk0x00545740();
    void Unk0x00546c20();
    void Unk0x00548120();
    void Unk0x00549f40();
    void Unk0x0054aad0();
    void Unk0x0054c330();
};

#endif

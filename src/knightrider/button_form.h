#ifndef BUTTON_FORM_H
#define BUTTON_FORM_H

// Menu forms that connect their buttons to their own methods. The names are ours.

// A pointer to a method takes two words here, as when a class can have more than one base.
#pragma pointers_to_members(full_generality, multiple_inheritance)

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

// What a control calls: a method of one object.
class CUnkButtonCall {
public:
    CUnkButtonCall(CUnkButtonForm* p_form, ButtonHandler p_handler);

private:
    char m_unk0x00[0x18];
};

class CUnkCallList {
public:
    void Add(CUnkButtonCall* p_call);
};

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

    void Unk0x0053e5c0(char p_unk);

    CUnkCallList* CallList(int p_offset) { return reinterpret_cast<CUnkCallList*>(reinterpret_cast<char*>(this) + p_offset); }
    CUnkControl* Control(int p_offset) { return *reinterpret_cast<CUnkControl**>(reinterpret_cast<char*>(this) + p_offset); }

    void On0x0041b390();
    void On0x0041b4d0();
    void On0x0041b500();
    void On0x0041b530();
    void On0x0041b560();
    void On0x0041b9c0();
    void On0x0041bdd0();
    void On0x0041bf00();
    void On0x004b9a60();
    void On0x00540660();
    void On0x00540770();
    void On0x00541570();
    void On0x00541780();
    void On0x00542360();
    void On0x005423a0();
    void On0x005423f0();
    void On0x00542430();
    void On0x00542470();
    void On0x00544740();
    void On0x005447e0();
    void On0x00544800();
    void On0x00544840();
    void On0x00544880();
    void On0x005448c0();
    void On0x00544ce0();
    void On0x00544d20();
    void On0x00544d30();
    void On0x00545910();
    void On0x00545a80();
    void On0x00545af0();
    void On0x00545b70();
    void On0x00545bf0();
    void On0x00546f60();
    void On0x00546ff0();
    void On0x00547020();
    void On0x00547070();
    void On0x00547090();
    void On0x005470b0();
    void On0x00548280();
    void On0x005483b0();
    void On0x00549ab0();
    void On0x00549ac0();
    void On0x00549ad0();
    void On0x00549ae0();
    void On0x00549af0();
    void On0x00549b00();
    void On0x00549b10();
    void On0x00549b20();
    void On0x0054a020();
    void On0x0054a090();
    void On0x0054ae70();
    void On0x0054af00();
    void On0x0054af40();
    void On0x0054af80();
    void On0x0054b0b0();
    void On0x0054bda0();
    void On0x0054c730();
    void On0x0054c870();
    void On0x0054c8d0();
    void On0x0054c930();
    void On0x0054ca70();
    void On0x0054cbc0();
    void On0x0054ccf0();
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
